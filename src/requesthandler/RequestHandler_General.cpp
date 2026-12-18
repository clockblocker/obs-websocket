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

#include <chrono>
#include <thread>

#include <QImageWriter>
#include <QSysInfo>

#include "RequestHandler.h"
#include "rpc/Binding.h"
#include "rpc/TypedRequest.h"
#include "../protocol/events/General.h"
#include "../protocol/procedures/General.h"
#include "../utils/Json.h"
#include "../utils/Obs_ArrayHelper.h"
#include "../utils/Obs_ObjectHelper.h"
#include "../utils/Obs_SearchHelper.h"
#include "../utils/Obs_StringHelper.h"
#include "../websocketserver/WebSocketServer.h"
#include "../eventhandler/types/EventSubscription.h"
#include "../WebSocketApi.h"
#include "../obs-websocket.h"

using namespace ObsWebSocket::Protocol;
using namespace ObsWebSocket::Rpc;

static RequestResult Handle(Of<GetVersionProc>, const Request &)
{
	QList<QByteArray> imageWriterFormats = QImageWriter::supportedImageFormats();
	std::vector<std::string> supportedImageFormats;
	supportedImageFormats.reserve(static_cast<size_t>(imageWriterFormats.size()));
	for (const QByteArray &format : imageWriterFormats) {
		supportedImageFormats.push_back(format.toStdString());
	}

	GetVersionResponse resp{
		.obsVersion = Utils::Obs::StringHelper::GetObsVersion(),
		.obsWebSocketVersion = OBS_WEBSOCKET_VERSION,
		.rpcVersion = OBS_WEBSOCKET_RPC_VERSION,
		.availableRequests = RequestHandler::GetRequestList(),
		.supportedImageFormats = std::move(supportedImageFormats),
		.platform = QSysInfo::productType().toStdString(),
		.platformDescription = QSysInfo::prettyProductName().toStdString(),
	};

	return MakeResponse(resp);
}

static RequestResult Handle(Of<GetStatsProc>, const Request &, const SessionPtr &_session)
{
	SessionMessageCounts sessionCounts;
	if (_session) {
		sessionCounts.webSocketSessionIncomingMessages = _session->IncomingMessages();
		sessionCounts.webSocketSessionOutgoingMessages = _session->OutgoingMessages();
	}

	const GetStatsResponse resp = rfl::extend(Utils::Obs::ObjectHelper::GetStats(), sessionCounts);
	return MakeResponse(resp);
}

static RequestResult Handle(Of<BroadcastCustomEventProc>, const Request &request)
{
	RequestStatus::RequestStatus statusCode;
	std::string comment;
	auto req = ParseRequest<BroadcastCustomEventRequest>(request, statusCode, comment);
	if (!req)
		return RequestResult::Error(statusCode, comment);

	auto webSocketServer = GetWebSocketServer();
	if (!webSocketServer)
		return RequestResult::Error(RequestStatus::RequestProcessingFailed, "Unable to send event due to internal error.");

	// OBS v5 CustomEvent emits the client's eventData object directly as
	// OpCode 5 `d.eventData` (not double-nested under an extra `eventData` key).
	constexpr auto &meta = EventRuntimeInfo<CustomEventEvent>::meta;
	webSocketServer->BroadcastEvent(meta.subscription, std::string(meta.eventType), req->eventData.value().str());

	return RequestResult::Success();
}

static RequestResult Handle(Of<CallVendorRequestProc>, const Request &request)
{
	RequestStatus::RequestStatus statusCode;
	std::string comment;
	auto req = ParseRequest<CallVendorRequestRequest>(request, statusCode, comment);
	if (!req)
		return RequestResult::Error(statusCode, comment);

	const std::string &vendorName = req->vendorName.value();
	const std::string &requestType = req->requestType.value();

	OBSDataAutoRelease requestData = req->requestData.has_value()
						 ? Utils::Json::RawJsonToObsData(*req->requestData)
						 : obs_data_create();

	OBSDataAutoRelease obsResponseData = obs_data_create();

	auto webSocketApi = GetWebSocketApi();
	if (!webSocketApi)
		return RequestResult::Error(RequestStatus::RequestProcessingFailed,
					    "Unable to call request due to internal error.");

	auto ret = webSocketApi->PerformVendorRequest(vendorName, requestType, requestData, obsResponseData);
	switch (ret) {
	default:
	case WebSocketApi::RequestReturnCode::Normal:
		break;
	case WebSocketApi::RequestReturnCode::NoVendor:
		return RequestResult::Error(RequestStatus::ResourceNotFound, "No vendor was found by that name.");
	case WebSocketApi::RequestReturnCode::NoVendorRequest:
		return RequestResult::Error(RequestStatus::ResourceNotFound, "No request was found by that name.");
	}

	CallVendorRequestResponse resp{
		.vendorName = vendorName,
		.requestType = requestType,
		.responseData = Utils::Json::ObsDataToRawJson(obsResponseData),
	};

	return MakeResponse(resp);
}

static RequestResult Handle(Of<GetHotkeyListProc>, const Request &)
{
	GetHotkeyListResponse resp{
		.hotkeys = Utils::Obs::ArrayHelper::GetHotkeyNameList(),
	};
	return MakeResponse(resp);
}

static RequestResult Handle(Of<TriggerHotkeyByNameProc>, const Request &request)
{
	RequestStatus::RequestStatus statusCode;
	std::string comment;
	auto req = ParseRequest<TriggerHotkeyByNameRequest>(request, statusCode, comment);
	if (!req)
		return RequestResult::Error(statusCode, comment);

	std::string contextName = req->contextName.has_value() ? req->contextName->value() : std::string{};

	obs_hotkey_t *hotkey = Utils::Obs::SearchHelper::GetHotkeyByName(req->hotkeyName.value(), contextName);
	if (!hotkey)
		return RequestResult::Error(RequestStatus::ResourceNotFound, "No hotkeys were found by that name.");

	obs_hotkey_trigger_routed_callback(obs_hotkey_get_id(hotkey), true);
	obs_hotkey_trigger_routed_callback(obs_hotkey_get_id(hotkey), false);

	return RequestResult::Success();
}

static RequestResult Handle(Of<TriggerHotkeyByKeySequenceProc>, const Request &request)
{
	RequestStatus::RequestStatus statusCode;
	std::string comment;
	auto req = ParseRequest<TriggerHotkeyByKeySequenceRequest>(request, statusCode, comment);
	if (!req)
		return RequestResult::Error(statusCode, comment);

	obs_key_combination_t combo = {0};

	if (req->keyId.has_value()) {
		combo.key = obs_key_from_name(req->keyId->value().c_str());
	}

	if (req->keyModifiers.has_value()) {
		const KeyModifiers &km = *req->keyModifiers;
		uint32_t keyModifiers = 0;
		if (km.shift.value_or(false))
			keyModifiers |= INTERACT_SHIFT_KEY;
		if (km.control.value_or(false))
			keyModifiers |= INTERACT_CONTROL_KEY;
		if (km.alt.value_or(false))
			keyModifiers |= INTERACT_ALT_KEY;
		if (km.command.value_or(false))
			keyModifiers |= INTERACT_COMMAND_KEY;
		combo.modifiers = keyModifiers;
	}

	if (!combo.modifiers && (combo.key == OBS_KEY_NONE || combo.key >= OBS_KEY_LAST_VALUE))
		return RequestResult::Error(RequestStatus::CannotAct,
					    "Your provided request fields cannot be used to trigger a hotkey.");

	// Apparently things break when you don't start by setting the combo to false
	obs_hotkey_inject_event(combo, false);
	obs_hotkey_inject_event(combo, true);
	obs_hotkey_inject_event(combo, false);

	return RequestResult::Success();
}

static RequestResult Handle(Of<SleepProc>, const Request &request)
{
	if (request.ExecutionType != RequestBatchExecutionType::SerialRealtime &&
	    request.ExecutionType != RequestBatchExecutionType::SerialFrame) {
		return RequestResult::Error(RequestStatus::UnsupportedRequestBatchExecutionType);
	}

	if (!request.HasRequestData)
		return RequestResult::Error(RequestStatus::MissingRequestData,
					    "Your request data is missing or invalid (non-object)");

	RequestStatus::RequestStatus statusCode;
	std::string comment;
	auto req = ParseRequest<SleepRequest>(request, statusCode, comment);
	if (!req)
		return RequestResult::Error(statusCode, comment);

	if (request.ExecutionType == RequestBatchExecutionType::SerialRealtime) {
		if (!req->sleepMillis.has_value())
			return RequestResult::Error(RequestStatus::MissingRequestField,
						    "Your request is missing the `sleepMillis` field.");
		std::this_thread::sleep_for(std::chrono::milliseconds(req->sleepMillis->value()));
		return RequestResult::Success();
	} else {
		if (!req->sleepFrames.has_value())
			return RequestResult::Error(RequestStatus::MissingRequestField,
						    "Your request is missing the `sleepFrames` field.");
		RequestResult ret = RequestResult::Success();
		ret.SleepFrames = static_cast<size_t>(req->sleepFrames->value());
		return ret;
	}
}

OBS_BIND_CATEGORY(General, GeneralRequestProcedures)
