/*
obs-websocket
Copyright (C) 2016-2021 Stephane Lepin <stephane.lepin@gmail.com>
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

#include <cmath>
#include <cstdint>
#include <limits>
#include <optional>
#include <string>
#include <string_view>
#include <variant>
#include <vector>

#include <obs-module.h>
#include <rfl/json/read.hpp>
#include <util/profiler.hpp>

#include "WebSocketServer.h"
#include "../requesthandler/RequestHandler.h"
#include "../requesthandler/RequestBatchHandler.h"
#include "../obs-websocket.h"
#include "../Config.h"
#include "../utils/Crypto.h"
#include "../utils/Platform.h"
#include "../utils/Compat.h"

namespace {

using namespace ObsWebSocket::Protocol;

bool IsSupportedRpcVersion(uint64_t requestedVersion)
{
	return (requestedVersion == CURRENT_RPC_VERSION);
}

// Cold-path zero-DOM field probes for exact legacy WebSocketCloseCode classification
struct IdentifyProbe {
	rfl::Omittable<rfl::json::Raw> rpcVersion;
	rfl::Omittable<rfl::json::Raw> authentication;
	rfl::Omittable<rfl::json::Raw> eventSubscriptions;
};

struct ReidentifyProbe {
	rfl::Omittable<rfl::json::Raw> eventSubscriptions;
};

struct RequestEnvelopeProbe {
	rfl::Omittable<rfl::json::Raw> requestType;
	rfl::Omittable<rfl::json::Raw> requestId;
	rfl::Omittable<rfl::json::Raw> requestData;
};

struct RequestBatchProbe {
	rfl::Omittable<rfl::json::Raw> requestId;
	rfl::Omittable<rfl::json::Raw> haltOnFailure;
	rfl::Omittable<rfl::json::Raw> executionType;
	rfl::Omittable<rfl::json::Raw> variables;
	rfl::Omittable<rfl::json::Raw> requests;
};

bool ParseUnsignedStrict(std::string_view raw, uint64_t &out)
{
	const auto sv = TrimJsonWhitespace(raw);
	if (sv.empty() || sv.front() == '-' || sv.find('.') != std::string_view::npos ||
	    sv.find('e') != std::string_view::npos || sv.find('E') != std::string_view::npos)
		return false;
	auto parsed = rfl::json::read<uint64_t>(sv);
	if (!parsed)
		return false;
	out = *parsed;
	return true;
}

bool ParseJsonNumberToOpCode(std::string_view raw, int64_t &out)
{
	const auto sv = TrimJsonWhitespace(raw);
	if (sv.empty())
		return false;
	if (auto i = rfl::json::read<int64_t>(sv); i.has_value()) {
		out = *i;
		return true;
	}
	if (auto d = rfl::json::read<double>(sv); d.has_value() && std::isfinite(*d)) {
		out = static_cast<int64_t>(*d);
		return true;
	}
	return false;
}

RequestResponseData ConstructRequestResponseData(const RequestResult &requestResult, const std::string &requestType,
						 const rfl::Omittable<rfl::json::Raw> &requestId)
{
	RequestStatusPayload status{
		.result = (requestResult.StatusCode == RequestStatus::Success),
		.code = static_cast<uint16_t>(requestResult.StatusCode),
	};
	if (!requestResult.Comment.empty())
		status.comment = requestResult.Comment;

	RequestResponseData out{
		.requestType = requestType,
		.requestStatus = std::move(status),
	};

	if (requestId.has_value() && !IsRawJsonNull(requestId->str()))
		out.requestId = *requestId;

	if (requestResult.HasResponseData())
		out.responseData = rfl::json::Raw::from_trusted_string(requestResult.ResponseDataRaw);

	return out;
}

} // namespace

std::string WebSocketServer::BuildHelloMessage(SessionPtr session, const std::string &authSecret, const std::string &authSalt)
{
	HelloData hello{
		.obsStudioVersion = obs_get_version_string(),
		.obsWebSocketVersion = OBS_WEBSOCKET_VERSION,
		.rpcVersion = OBS_WEBSOCKET_RPC_VERSION,
	};

	if (session->AuthenticationRequired()) {
		session->SetSecret(authSecret);
		std::string sessionChallenge = Utils::Crypto::GenerateSalt();
		session->SetChallenge(sessionChallenge);
		hello.authentication = HelloAuthentication{
			.challenge = std::move(sessionChallenge),
			.salt = authSalt,
		};
	}

	return EncodeEnvelope(WebSocketOpCode::Hello, hello);
}

std::string WebSocketServer::BuildEventMessage(uint64_t requiredIntent, const std::string &eventType,
					       std::string_view eventDataJson)
{
	EventData eventMsg{
		.eventType = eventType,
		.eventIntent = requiredIntent,
	};
	if (IsRawJsonObject(eventDataJson)) {
		eventMsg.eventData = rfl::json::Raw::from_trusted_string(std::string(eventDataJson));
	}
	return EncodeEnvelope(WebSocketOpCode::Event, eventMsg);
}

void WebSocketServer::HandleWireMessage(SessionPtr session, ProcessResult &ret, std::string_view jsonPayload)
{
	const auto trimmed = TrimJsonWhitespace(jsonPayload);
	if (trimmed.empty()) {
		ret.closeCode = WebSocketCloseCode::MessageDecodeError;
		ret.closeReason = "Unable to decode Json: empty payload.";
		return;
	}

	// Validate JSON syntax and verify root is a JSON object
	if (trimmed.front() != '{') {
		// Verify it's even valid JSON first so malformed JSON reports MessageDecodeError either way
		ret.closeCode = WebSocketCloseCode::MessageDecodeError;
		ret.closeReason = "You sent a non-object payload.";
		return;
	}

	auto env = rfl::json::read<IncomingWireEnvelope>(trimmed);
	if (!env) {
		ret.closeCode = WebSocketCloseCode::MessageDecodeError;
		ret.closeReason = std::string("Unable to decode Json: ") + env.error().what();
		return;
	}

	// Disconnect client if 4.x protocol is detected
	if (!session->IsIdentified() && env->requestTypeLegacy.has_value()) {
		blog(LOG_WARNING, "[WebSocketServer::onMessage] Client %s appears to be running a pre-5.0.0 protocol.",
		     session->RemoteAddress().c_str());
		ret.closeCode = WebSocketCloseCode::UnsupportedRpcVersion;
		ret.closeReason =
			"You appear to be attempting to connect with the pre-5.0.0 plugin protocol. Check to make sure your client is updated.";
		return;
	}

	// Validate op code
	if (!env->op.has_value()) {
		ret.closeCode = WebSocketCloseCode::UnknownOpCode;
		ret.closeReason = "Your request is missing an `op`.";
		return;
	}

	int64_t opNum = -1;
	if (!ParseJsonNumberToOpCode(env->op->str(), opNum)) {
		ret.closeCode = WebSocketCloseCode::UnknownOpCode;
		ret.closeReason = "Your `op` is not a number.";
		return;
	}

	// Validate d payload object
	if (!env->d.has_value() || IsRawJsonNull(env->d->str())) {
		ret.closeCode = WebSocketCloseCode::MissingDataField;
		ret.closeReason = "Your payload is missing data (`d`).";
		return;
	}

	if (!IsRawJsonObject(env->d->str())) {
		ret.closeCode = WebSocketCloseCode::InvalidDataFieldType;
		ret.closeReason = "Your payload's data (`d`) is not an object.";
		return;
	}

	ProcessMessage(session, ret, static_cast<WebSocketOpCode::WebSocketOpCode>(opNum), env->d->str());
}

void WebSocketServer::ProcessMessage(SessionPtr session, WebSocketServer::ProcessResult &ret,
				     WebSocketOpCode::WebSocketOpCode opCode, std::string_view payloadDataRaw)
{
	// Only `Identify` is allowed when not identified
	if (!session->IsIdentified() && opCode != WebSocketOpCode::Identify) {
		ret.closeCode = WebSocketCloseCode::NotIdentified;
		ret.closeReason = "You attempted to send a non-Identify message while not identified.";
		return;
	}

	switch (opCode) {
	case WebSocketOpCode::Identify: { // Identify
		std::unique_lock<std::mutex> sessionLock(session->OperationMutex);
		if (session->IsIdentified()) {
			ret.closeCode = WebSocketCloseCode::AlreadyIdentified;
			ret.closeReason = "You are already Identified with the obs-websocket server.";
			return;
		}

		// Fast path: single zero-DOM parse into typed IdentifyData
		uint64_t requestedRpcVersion = 0;
		std::optional<uint64_t> requestedSubscriptions;
		std::optional<std::string> providedAuth;

		if (auto parsed = rfl::json::read<IdentifyData>(payloadDataRaw); parsed.has_value()) {
			requestedRpcVersion = parsed->rpcVersion;
			if (parsed->authentication.has_value())
				providedAuth = std::move(*parsed->authentication);
			if (parsed->eventSubscriptions.has_value())
				requestedSubscriptions = *parsed->eventSubscriptions;
		} else {
			// Cold path: probe raw fields to preserve exact legacy OBS close code precedence
			auto probe = rfl::json::read<IdentifyProbe>(payloadDataRaw);
			if (!probe) {
				ret.closeCode = WebSocketCloseCode::MessageDecodeError;
				ret.closeReason = std::string("Unable to decode Identify payload: ") + probe.error().what();
				return;
			}

			if (session->AuthenticationRequired()) {
				if (!probe->authentication.has_value()) {
					ret.closeCode = WebSocketCloseCode::AuthenticationFailed;
					ret.closeReason =
						"Your payload's data is missing an `authentication` string, however authentication is required.";
					return;
				}
				auto authStr = rfl::json::read<std::string>(probe->authentication->str());
				if (!authStr) {
					ret.closeCode = WebSocketCloseCode::AuthenticationFailed;
					ret.closeReason = "Your `authentication` field is not a string.";
					return;
				}
				providedAuth = std::move(*authStr);
			}

			if (!probe->rpcVersion.has_value()) {
				ret.closeCode = WebSocketCloseCode::MissingDataField;
				ret.closeReason = "Your payload's data is missing an `rpcVersion`.";
				return;
			}
			if (!ParseUnsignedStrict(probe->rpcVersion->str(), requestedRpcVersion)) {
				ret.closeCode = WebSocketCloseCode::InvalidDataFieldType;
				ret.closeReason = "Your `rpcVersion` is not an unsigned number.";
				return;
			}

			if (probe->eventSubscriptions.has_value()) {
				uint64_t subs = 0;
				if (!ParseUnsignedStrict(probe->eventSubscriptions->str(), subs)) {
					ret.closeCode = WebSocketCloseCode::InvalidDataFieldType;
					ret.closeReason = "Your `eventSubscriptions` is not an unsigned number.";
					return;
				}
				requestedSubscriptions = subs;
			}
		}

		if (session->AuthenticationRequired()) {
			if (!providedAuth.has_value()) {
				ret.closeCode = WebSocketCloseCode::AuthenticationFailed;
				ret.closeReason =
					"Your payload's data is missing an `authentication` string, however authentication is required.";
				return;
			}
			if (!Utils::Crypto::CheckAuthenticationString(session->Secret(), session->Challenge(), *providedAuth)) {
				auto conf = GetConfig();
				if (conf && conf->AlertsEnabled) {
					QString title = obs_module_text("OBSWebSocket.TrayNotification.AuthenticationFailed.Title");
					QString body =
						QString(obs_module_text("OBSWebSocket.TrayNotification.AuthenticationFailed.Body"))
							.arg(QString::fromStdString(session->RemoteAddress()));
					Utils::Platform::SendTrayNotification(QSystemTrayIcon::Warning, title, body);
				}
				ret.closeCode = WebSocketCloseCode::AuthenticationFailed;
				ret.closeReason = "Authentication failed.";
				return;
			}
		}

		if (!IsSupportedRpcVersion(requestedRpcVersion)) {
			ret.closeCode = WebSocketCloseCode::UnsupportedRpcVersion;
			ret.closeReason = "Your requested RPC version is not supported by this server.";
			return;
		}
		session->SetRpcVersion(static_cast<uint8_t>(requestedRpcVersion));

		if (requestedSubscriptions.has_value())
			session->SetEventSubscriptions(*requestedSubscriptions);

		// Announce subscribe
		if (_clientSubscriptionCallback)
			_clientSubscriptionCallback(true, session->EventSubscriptions());

		// Mark session as identified
		session->SetIsIdentified(true);

		// Send desktop notification. TODO: Move to UI code
		auto conf = GetConfig();
		if (conf && conf->AlertsEnabled) {
			QString title = obs_module_text("OBSWebSocket.TrayNotification.Identified.Title");
			QString body = QString(obs_module_text("OBSWebSocket.TrayNotification.Identified.Body"))
					       .arg(QString::fromStdString(session->RemoteAddress()));
			Utils::Platform::SendTrayNotification(QSystemTrayIcon::Information, title, body);
		}

		ret.resultJson = EncodeEnvelope(WebSocketOpCode::Identified, IdentifiedData{session->RpcVersion()});
	}
		return;
	case WebSocketOpCode::Reidentify: { // Reidentify
		std::unique_lock<std::mutex> sessionLock(session->OperationMutex);

		// Announce unsubscribe
		if (_clientSubscriptionCallback)
			_clientSubscriptionCallback(false, session->EventSubscriptions());

		auto parsed = rfl::json::read<ReidentifyData>(payloadDataRaw);
		if (!parsed) {
			ret.closeCode = WebSocketCloseCode::InvalidDataFieldType;
			ret.closeReason = "Your `eventSubscriptions` is not an unsigned number.";
			return;
		}
		if (parsed->eventSubscriptions.has_value())
			session->SetEventSubscriptions(*parsed->eventSubscriptions);

		// Announce subscribe
		if (_clientSubscriptionCallback)
			_clientSubscriptionCallback(true, session->EventSubscriptions());

		ret.resultJson = EncodeEnvelope(WebSocketOpCode::Identified, IdentifiedData{session->RpcVersion()});
	}
		return;
	case WebSocketOpCode::Request: { // Request
		// Fast path: single zero-DOM parse into typed RequestEnvelopeData
		std::string requestType;
		rfl::json::Raw requestId;
		std::string requestDataRaw;

		if (auto parsed = rfl::json::read<RequestEnvelopeData>(payloadDataRaw); parsed.has_value()) {
			requestType = std::move(parsed->requestType);
			requestId = std::move(parsed->requestId);
			if (parsed->requestData.has_value())
				requestDataRaw = parsed->requestData->str();
		} else {
			// Cold path: exact close-code classification
			auto probe = rfl::json::read<RequestEnvelopeProbe>(payloadDataRaw);
			if (!probe) {
				ret.closeCode = WebSocketCloseCode::MessageDecodeError;
				ret.closeReason = std::string("Unable to decode Request payload: ") + probe.error().what();
				return;
			}
			if (!probe->requestId.has_value()) {
				ret.closeCode = WebSocketCloseCode::MissingDataField;
				ret.closeReason = "Your payload data is missing a `requestId`.";
				return;
			}
			if (!probe->requestType.has_value()) {
				ret.closeCode = WebSocketCloseCode::MissingDataField;
				ret.closeReason = "Your payload's data is missing an `requestType`.";
				return;
			}
			auto rt = rfl::json::read<std::string>(probe->requestType->str());
			if (!rt) {
				ret.closeCode = WebSocketCloseCode::InvalidDataFieldType;
				ret.closeReason = "Your `requestType` is not a string.";
				return;
			}
			requestType = std::move(*rt);
			requestId = std::move(*probe->requestId);
			if (probe->requestData.has_value())
				requestDataRaw = probe->requestData->str();
		}

		RequestResult requestResult;
		if (_obsReady) {
			Request request(requestType, std::move(requestDataRaw));

			RequestHandler requestHandler(session);
			requestResult = requestHandler.ProcessRequest(request);
		} else {
			requestResult = RequestResult::Error(RequestStatus::NotReady, "OBS is not ready to perform the request.");
		}

		RequestStatusPayload status{
			.result = (requestResult.StatusCode == RequestStatus::Success),
			.code = static_cast<uint16_t>(requestResult.StatusCode),
		};
		if (!requestResult.Comment.empty())
			status.comment = requestResult.Comment;

		RequestResponseData respData{
			.requestType = requestType,
			.requestId = std::move(requestId),
			.requestStatus = std::move(status),
		};
		if (requestResult.HasResponseData())
			respData.responseData = rfl::json::Raw::from_trusted_string(requestResult.ResponseDataRaw);

		ret.resultJson = EncodeEnvelope(WebSocketOpCode::RequestResponse, respData);
	}
		return;
	case WebSocketOpCode::RequestBatch: { // RequestBatch
		auto probe = rfl::json::read<RequestBatchProbe>(payloadDataRaw);
		if (!probe) {
			ret.closeCode = WebSocketCloseCode::MessageDecodeError;
			ret.closeReason = std::string("Unable to decode RequestBatch payload: ") + probe.error().what();
			return;
		}

		// RequestID checking has to be done here where we are able to close the connection.
		if (!probe->requestId.has_value()) {
			ret.closeCode = WebSocketCloseCode::MissingDataField;
			ret.closeReason = "Your payload data is missing a `requestId`.";
			return;
		}

		RequestBatchExecutionType::RequestBatchExecutionType executionType = RequestBatchExecutionType::SerialRealtime;
		if (probe->executionType.has_value() && !IsRawJsonNull(probe->executionType->str())) {
			uint64_t rawExecType = 0;
			if (!ParseUnsignedStrict(probe->executionType->str(), rawExecType)) {
				ret.closeCode = WebSocketCloseCode::InvalidDataFieldType;
				ret.closeReason = "Your `executionType` is not a number.";
				return;
			}

			if (rawExecType > static_cast<uint64_t>(std::numeric_limits<int8_t>::max()) ||
			    !RequestBatchExecutionType::IsValid(static_cast<int8_t>(rawExecType)) ||
			    static_cast<int8_t>(rawExecType) == RequestBatchExecutionType::None) {
				ret.closeCode = WebSocketCloseCode::InvalidDataFieldValue;
				ret.closeReason = "Your `executionType` has an invalid value.";
				return;
			}

			// The thread pool must support 2 or more threads else parallel requests will deadlock.
			if (static_cast<int8_t>(rawExecType) == RequestBatchExecutionType::Parallel &&
			    _threadPool.maxThreadCount() < 2) {
				ret.closeCode = WebSocketCloseCode::UnsupportedFeature;
				ret.closeReason =
					"Parallel request batch processing is not available on this system due to limited core count.";
				return;
			}

			executionType = static_cast<RequestBatchExecutionType::RequestBatchExecutionType>(rawExecType);
		}

		rfl::Generic::Object variables;
		if (probe->variables.has_value() && !IsRawJsonNull(probe->variables->str())) {
			if (!IsRawJsonObject(probe->variables->str())) {
				ret.closeCode = WebSocketCloseCode::InvalidDataFieldType;
				ret.closeReason = "Your `variables` is not an object.";
				return;
			}

			if (executionType == RequestBatchExecutionType::Parallel) {
				ret.closeCode = WebSocketCloseCode::UnsupportedFeature;
				ret.closeReason = "Variables are not supported in Parallel mode.";
				return;
			}

			auto parsedVars = rfl::json::read<rfl::Generic>(probe->variables->str());
			if (parsedVars) {
				if (auto *obj = std::get_if<rfl::Generic::Object>(&parsedVars->get()))
					variables = std::move(*obj);
			}
		}

		bool haltOnFailure = false;
		if (probe->haltOnFailure.has_value() && !IsRawJsonNull(probe->haltOnFailure->str())) {
			auto parsedHalt = rfl::json::read<bool>(probe->haltOnFailure->str());
			if (!parsedHalt) {
				ret.closeCode = WebSocketCloseCode::InvalidDataFieldType;
				ret.closeReason = "Your `haltOnFailure` is not a boolean.";
				return;
			}
			haltOnFailure = *parsedHalt;
		}

		if (!probe->requests.has_value()) {
			ret.closeCode = WebSocketCloseCode::MissingDataField;
			ret.closeReason = "Your payload data is missing a `requests`.";
			return;
		}

		if (!IsRawJsonArray(probe->requests->str())) {
			ret.closeCode = WebSocketCloseCode::InvalidDataFieldType;
			ret.closeReason = "Your `requests` is not an array.";
			return;
		}

		auto parsedItems = rfl::json::read<std::vector<RequestBatchItem>>(probe->requests->str());
		if (!parsedItems) {
			ret.closeCode = WebSocketCloseCode::InvalidDataFieldType;
			ret.closeReason = "Your `requests` contains an invalid request entry.";
			return;
		}

		std::vector<std::string> resolvedTypes;
		resolvedTypes.reserve(parsedItems->size());

		std::vector<RequestResult> resultsVector;
		if (_obsReady) {
			std::vector<RequestBatchRequest> requestsVector;
			requestsVector.reserve(parsedItems->size());
			for (const auto &item : *parsedItems) {
				std::string reqType;
				if (item.requestType.has_value()) {
					if (auto s = rfl::json::read<std::string>(item.requestType->str()); s.has_value())
						reqType = std::move(*s);
				}
				resolvedTypes.push_back(reqType);
				requestsVector.emplace_back(
					std::move(reqType), item.requestData.has_value() ? item.requestData->str() : std::string{},
					executionType,
					item.inputVariables.has_value() ? item.inputVariables->str() : std::string{},
					item.outputVariables.has_value() ? item.outputVariables->str() : std::string{});
			}

			resultsVector = RequestBatchHandler::ProcessRequestBatch(_threadPool, session, executionType,
										 requestsVector, variables, haltOnFailure);
		} else {
			for (const auto &item : *parsedItems) {
				std::string reqType;
				if (item.requestType.has_value()) {
					if (auto s = rfl::json::read<std::string>(item.requestType->str()); s.has_value())
						reqType = std::move(*s);
				}
				resolvedTypes.push_back(std::move(reqType));
			}

			if (haltOnFailure) {
				resultsVector.push_back(
					RequestResult::Error(RequestStatus::NotReady, "OBS is not ready to perform the request."));
			} else {
				for (size_t i = 0; i < parsedItems->size(); i++)
					resultsVector.push_back(RequestResult::Error(RequestStatus::NotReady,
										     "OBS is not ready to perform the request."));
			}
		}

		std::vector<RequestResponseData> results;
		results.reserve(resultsVector.size());
		for (size_t i = 0; i < resultsVector.size(); ++i) {
			results.push_back(
				ConstructRequestResponseData(resultsVector[i], resolvedTypes[i], (*parsedItems)[i].requestId));
		}

		RequestBatchResponseData batchResp{
			.requestId = std::move(*probe->requestId),
			.results = std::move(results),
		};

		ret.resultJson = EncodeEnvelope(WebSocketOpCode::RequestBatchResponse, batchResp);
	}
		return;
	default:
		ret.closeCode = WebSocketCloseCode::UnknownOpCode;
		ret.closeReason = std::string("Unknown OpCode: ") + std::to_string(opCode);
		return;
	}
}

// It isn't consistent to directly call the WebSocketServer from the events system, but it would also be dumb to make it unnecessarily complicated.
void WebSocketServer::BroadcastEvent(uint64_t requiredIntent, const std::string &eventType, const std::string &eventDataJson,
				     uint8_t rpcVersion)
{
	if (!_server.is_listening() || !_obsReady)
		return;

	_threadPool.start(Utils::Compat::CreateFunctionRunnable([eventType, requiredIntent, eventDataJson, rpcVersion, this]() {
		// Lazily encode JSON and MsgPack only when a matching subscribed client exists.
		std::string messageJson;
		std::string messageMsgPack;

		// Recurse connected sessions and send the event to suitable sessions.
		std::unique_lock<std::mutex> lock(_sessionMutex);
		for (auto &it : _sessions) {
			if (!it.second->IsIdentified())
				continue;
			if (rpcVersion && it.second->RpcVersion() != rpcVersion)
				continue;
			if ((it.second->EventSubscriptions() & requiredIntent) != 0) {
				websocketpp::lib::error_code errorCode;
				if (messageJson.empty())
					messageJson = BuildEventMessage(requiredIntent, eventType, eventDataJson);

				switch (it.second->Encoding()) {
				case WebSocketEncoding::Json:
					_server.send((websocketpp::connection_hdl)it.first, messageJson,
						     websocketpp::frame::opcode::text, errorCode);
					it.second->IncrementOutgoingMessages();
					break;
				case WebSocketEncoding::MsgPack:
					if (messageMsgPack.empty()) {
						auto mp = ObsWebSocket::Protocol::MsgPack::EncodeFromJson(messageJson);
						if (mp)
							messageMsgPack = std::move(*mp);
						else
							blog(LOG_ERROR,
							     "[WebSocketServer::BroadcastEvent] Error encoding MsgPack event: %s",
							     mp.error().what().c_str());
					}
					if (!messageMsgPack.empty()) {
						_server.send((websocketpp::connection_hdl)it.first, messageMsgPack,
							     websocketpp::frame::opcode::binary, errorCode);
						it.second->IncrementOutgoingMessages();
					}
					break;
				}
				if (errorCode)
					blog(LOG_ERROR, "[WebSocketServer::BroadcastEvent] Error sending event message: %s",
					     errorCode.message().c_str());
			}
		}
		lock.unlock();
		if (IsDebugEnabled() && (EventSubscription::All & requiredIntent) != 0) { // Don't log high volume events
			if (messageJson.empty())
				messageJson = BuildEventMessage(requiredIntent, eventType, eventDataJson);
			blog(LOG_INFO, "[WebSocketServer::BroadcastEvent] Outgoing event:\n%s", messageJson.c_str());
		}
	}));
}
