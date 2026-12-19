/*
obs-websocket
Copyright (C) 2020-2021 Kyle Manning <tt2468@gmail.com>

This program is free software; you can redistribute it and/or modify
it under the terms of the GNU General Public License as published by
the Free Software Foundation; either version 2 of the License, or
(at your option) any later version.

This program is distributed in the hope that it will be useful,
but WITHOUT ANY WARRANTY; without even the implied warranty of
MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
GNU General Public License for more details.

You should have received a copy of the GNU General Public License along
with this program. If not, see <https://www.gnu.org/licenses/>
*/

#include <condition_variable>
#include <queue>
#include <variant>

#include <rfl/json/read.hpp>
#include <rfl/json/write.hpp>
#include <util/profiler.hpp>

#include "RequestBatchHandler.h"
#include "../protocol/RequestCodecCore.h"
#include "../utils/Compat.h"
#include "../obs-websocket.h"

struct SerialFrameBatch {
	RequestHandler &requestHandler;
	std::queue<RequestBatchRequest> requests;
	std::vector<RequestResult> results;
	rfl::Generic::Object &variables;
	bool haltOnFailure;

	size_t frameCount = 0;
	size_t sleepUntilFrame = 0;
	std::mutex conditionMutex;
	std::condition_variable condition;

	SerialFrameBatch(RequestHandler &requestHandler, rfl::Generic::Object &variables, bool haltOnFailure)
		: requestHandler(requestHandler),
		  variables(variables),
		  haltOnFailure(haltOnFailure)
	{
	}
};

struct ParallelBatchResults {
	RequestHandler &requestHandler;
	std::vector<RequestResult> results;

	std::mutex conditionMutex;
	std::condition_variable condition;

	ParallelBatchResults(RequestHandler &requestHandler) : requestHandler(requestHandler) {}
};

static const rfl::Generic *FindGenericKey(const rfl::Generic::Object &obj, const std::string &key)
{
	for (const auto &[k, v] : obj) {
		if (k == key)
			return &v;
	}
	return nullptr;
}

// `{"inputName": "inputNameVariable"}` is essentially `inputName = inputNameVariable`
static void PreProcessVariables(const rfl::Generic::Object &variables, RequestBatchRequest &request)
{
	if (variables.empty() || !request.HasInputVariables())
		return;

	auto inputVarsParsed = rfl::json::read<rfl::Generic>(request.InputVariablesRaw);
	if (!inputVarsParsed)
		return;
	const auto *inputVars = std::get_if<rfl::Generic::Object>(&inputVarsParsed->get());
	if (!inputVars || inputVars->empty())
		return;

	rfl::Generic::Object reqObj;
	if (ObsWebSocket::Protocol::IsRawJsonObject(request.RequestDataRaw)) {
		auto reqParsed = rfl::json::read<rfl::Generic>(request.RequestDataRaw);
		if (reqParsed) {
			if (auto *obj = std::get_if<rfl::Generic::Object>(&reqParsed->get()))
				reqObj = std::move(*obj);
		}
	}

	bool modified = false;
	for (const auto &[key, value] : *inputVars) {
		const auto *valueString = std::get_if<std::string>(&value.get());
		if (!valueString) {
			blog_debug(
				"[WebSocketServer::ProcessRequestBatch] Value of field `%s` in `inputVariables `is not a string. Skipping!",
				key.c_str());
			continue;
		}

		const rfl::Generic *varVal = FindGenericKey(variables, *valueString);
		if (!varVal) {
			blog_debug(
				"[WebSocketServer::ProcessRequestBatch] `inputVariables` requested variable `%s`, but it does not exist. Skipping!",
				valueString->c_str());
			continue;
		}

		reqObj[key] = *varVal;
		modified = true;
	}

	if (modified) {
		request.RequestDataRaw = rfl::json::write(rfl::Generic(reqObj));
		request.HasRequestData = !reqObj.empty();
	}
}

// `{"sceneItemIdVariable": "sceneItemId"}` is essentially `sceneItemIdVariable = sceneItemId`
static void PostProcessVariables(rfl::Generic::Object &variables, const RequestBatchRequest &request,
				 const RequestResult &requestResult)
{
	if (!request.HasOutputVariables() || !requestResult.HasResponseData())
		return;

	auto outputVarsParsed = rfl::json::read<rfl::Generic>(request.OutputVariablesRaw);
	if (!outputVarsParsed)
		return;
	const auto *outputVars = std::get_if<rfl::Generic::Object>(&outputVarsParsed->get());
	if (!outputVars || outputVars->empty())
		return;

	auto respParsed = rfl::json::read<rfl::Generic>(requestResult.ResponseDataRaw);
	if (!respParsed)
		return;
	const auto *respObj = std::get_if<rfl::Generic::Object>(&respParsed->get());
	if (!respObj || respObj->empty())
		return;

	for (const auto &[key, value] : *outputVars) {
		const auto *valueString = std::get_if<std::string>(&value.get());
		if (!valueString) {
			blog_debug(
				"[WebSocketServer::ProcessRequestBatch] Value of field `%s` in `outputVariables` is not a string. Skipping!",
				key.c_str());
			continue;
		}

		const rfl::Generic *respVal = FindGenericKey(*respObj, *valueString);
		if (!respVal) {
			blog_debug(
				"[WebSocketServer::ProcessRequestBatch] `outputVariables` requested responseData field `%s`, but it does not exist. Skipping!",
				valueString->c_str());
			continue;
		}

		variables[key] = *respVal;
	}
}

static void ObsTickCallback(void *param, float)
{
	ScopeProfiler prof{"obs_websocket_request_batch_frame_tick"};

	auto serialFrameBatch = static_cast<SerialFrameBatch *>(param);

	// Increment frame count
	serialFrameBatch->frameCount++;

	if (serialFrameBatch->sleepUntilFrame) {
		if (serialFrameBatch->frameCount < serialFrameBatch->sleepUntilFrame)
			// Do not process any requests if in "sleep mode"
			return;
		else
			// Reset frame sleep until counter if not being used
			serialFrameBatch->sleepUntilFrame = 0;
	}

	// Begin recursing any unprocessed requests
	while (!serialFrameBatch->requests.empty()) {
		// Fetch first in queue
		RequestBatchRequest request = serialFrameBatch->requests.front();
		// Pre-process batch variables
		PreProcessVariables(serialFrameBatch->variables, request);
		// Process request and get result
		RequestResult requestResult = serialFrameBatch->requestHandler.ProcessRequest(request);
		// Post-process batch variables
		PostProcessVariables(serialFrameBatch->variables, request, requestResult);
		// Add to results vector
		serialFrameBatch->results.push_back(requestResult);
		// Remove from front of queue
		serialFrameBatch->requests.pop();

		// If haltOnFailure and the request failed, clear the queue to make the batch return early.
		if (serialFrameBatch->haltOnFailure && requestResult.StatusCode != RequestStatus::Success) {
			serialFrameBatch->requests = std::queue<RequestBatchRequest>();
			break;
		}

		// If the processed request tells us to sleep, do so accordingly
		if (requestResult.SleepFrames) {
			serialFrameBatch->sleepUntilFrame = serialFrameBatch->frameCount + requestResult.SleepFrames;
			break;
		}
	}

	// If request queue is empty, we can notify the paused worker thread
	if (serialFrameBatch->requests.empty())
		serialFrameBatch->condition.notify_one();
}

std::vector<RequestResult>
RequestBatchHandler::ProcessRequestBatch(QThreadPool &threadPool, SessionPtr session,
					 RequestBatchExecutionType::RequestBatchExecutionType executionType,
					 std::vector<RequestBatchRequest> &requests, rfl::Generic::Object &variables,
					 bool haltOnFailure)
{
	RequestHandler requestHandler(session);
	if (executionType == RequestBatchExecutionType::SerialRealtime) {
		std::vector<RequestResult> ret;
		ret.reserve(requests.size());

		// Recurse all requests in batch serially, processing the request then moving to the next one
		for (auto &request : requests) {
			PreProcessVariables(variables, request);

			RequestResult requestResult = requestHandler.ProcessRequest(request);

			PostProcessVariables(variables, request, requestResult);

			ret.push_back(requestResult);

			if (haltOnFailure && requestResult.StatusCode != RequestStatus::Success)
				break;
		}

		return ret;
	} else if (executionType == RequestBatchExecutionType::SerialFrame) {
		SerialFrameBatch serialFrameBatch(requestHandler, variables, haltOnFailure);

		// Create Request objects in the worker thread (avoid unnecessary processing in graphics thread)
		for (auto &request : requests)
			serialFrameBatch.requests.push(request);

		// Create a callback entry for the graphics thread to execute on each video frame
		obs_add_tick_callback(ObsTickCallback, &serialFrameBatch);

		// Wait until the graphics thread processes the last request in the queue
		std::unique_lock<std::mutex> lock(serialFrameBatch.conditionMutex);
		serialFrameBatch.condition.wait(lock, [&serialFrameBatch] { return serialFrameBatch.requests.empty(); });

		// Remove the created callback entry since we don't need it anymore
		obs_remove_tick_callback(ObsTickCallback, &serialFrameBatch);

		return serialFrameBatch.results;
	} else if (executionType == RequestBatchExecutionType::Parallel) {
		ParallelBatchResults parallelResults(requestHandler);

		// Acquire the lock early to prevent the batch from finishing before we're ready
		std::unique_lock<std::mutex> lock(parallelResults.conditionMutex);

		// Submit each request as a task to the thread pool to be processed ASAP
		for (auto &request : requests) {
			threadPool.start(Utils::Compat::CreateFunctionRunnable([&parallelResults, &request]() {
				RequestResult requestResult = parallelResults.requestHandler.ProcessRequest(request);

				std::unique_lock<std::mutex> lock(parallelResults.conditionMutex);
				parallelResults.results.push_back(requestResult);
				lock.unlock();
				parallelResults.condition.notify_one();
			}));
		}

		// Wait for the last request to finish processing
		size_t requestCount = requests.size();
		parallelResults.condition.wait(lock, [&parallelResults, requestCount] {
			return parallelResults.results.size() == requestCount;
		});

		return parallelResults.results;
	}

	// Return empty vector if not a batch somehow
	return std::vector<RequestResult>();
}

namespace ObsWebSocket::Rpc::detail {

RequestResult MakeParseErrorResult(bool hasRequestData, const rfl::Error &err, std::string_view rawRequestData)
{
	RequestStatus::RequestStatus code = RequestStatus::Success;
	std::string comment;
	Protocol::PopulateParseRequestError(hasRequestData, err, rawRequestData, code, comment);
	return RequestResult::Error(code, std::move(comment));
}

} // namespace ObsWebSocket::Rpc::detail
