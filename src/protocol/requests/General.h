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

#pragma once

#include <array>
#include <cstdint>
#include <optional>
#include <span>
#include <string>
#include <vector>

// Interim Qt keyword collision guard (see Envelopes.h; fixed in reflect-cpp #375).
#pragma push_macro("emit")
#undef emit
#include <rfl/rpc/Types.hpp>
#pragma pop_macro("emit")

#include "../CommonTypes.h"
#include "../ContractMeta.h"

namespace ObsWebSocket::Protocol {

struct GetVersionResponse {
	std::string obsVersion;
	std::string obsWebSocketVersion;
	uint32_t rpcVersion = 1;
	std::vector<std::string> availableRequests;
	std::vector<std::string> supportedImageFormats;
	std::string platform;
	std::string platformDescription;
};

using GetStatsResponse = rfl::Extend<ObsStats, SessionMessageCounts>;

struct BroadcastCustomEventRequest {
	NonEmptyRawJsonObject eventData;
};

struct CallVendorRequestRequest {
	NonEmptyString vendorName;
	NonEmptyString requestType;
	std::optional<RawJsonObject> requestData;
};

struct CallVendorRequestResponse {
	std::string vendorName;
	std::string requestType;
	RawJsonObject responseData = MakeEmptyRawJsonObject();
};

struct GetHotkeyListResponse {
	std::vector<std::string> hotkeys;
};

struct TriggerHotkeyByNameRequest {
	NonEmptyString hotkeyName;
	std::optional<NonEmptyString> contextName;
};

struct TriggerHotkeyByKeySequenceRequest {
	std::optional<NonEmptyString> keyId;
	std::optional<KeyModifiers> keyModifiers;
};

struct SleepRequest {
	std::optional<SleepMillis> sleepMillis;
	std::optional<SleepFrames> sleepFrames;
};

} // namespace ObsWebSocket::Protocol

namespace rfl {

template <>
struct Metadata<ObsWebSocket::Protocol::GetVersionResponse> {
	static constexpr std::array<FieldMeta, 7> fields = {{
		{.name = "obsVersion", .description = "Current OBS Studio version"},
		{.name = "obsWebSocketVersion", .description = "Current obs-websocket version"},
		{.name = "rpcVersion", .description = "Current latest obs-websocket RPC version"},
		{.name = "availableRequests", .description = "Array of available RPC requests for the currently negotiated RPC version"},
		{.name = "supportedImageFormats", .description = "Image formats available in `GetSourceScreenshot` and `SaveSourceScreenshot` requests."},
		{.name = "platform", .description = "Name of the platform. Usually `windows`, `macos`, or `ubuntu` (linux flavor). Not guaranteed to be any of those"},
		{.name = "platformDescription", .description = "Description of the platform, like `Windows 10 (10.0)`"},
	}};
};

template <>
struct Metadata<ObsWebSocket::Protocol::GetStatsResponse> {
	static constexpr std::array<FieldMeta, 11> fields = {{
		{.name = "cpuUsage", .description = "Current CPU usage in percent"},
		{.name = "memoryUsage", .description = "Amount of memory in MB currently being used by OBS"},
		{.name = "availableDiskSpace", .description = "Available disk space on the device being used for recording storage"},
		{.name = "activeFps", .description = "Current FPS being rendered"},
		{.name = "averageFrameRenderTime", .description = "Average time in milliseconds that OBS is taking to render a frame"},
		{.name = "renderSkippedFrames", .description = "Number of frames skipped by OBS in the render thread"},
		{.name = "renderTotalFrames", .description = "Total number of frames outputted by the render thread"},
		{.name = "outputSkippedFrames", .description = "Number of frames skipped by OBS in the output thread"},
		{.name = "outputTotalFrames", .description = "Total number of frames outputted by the output thread"},
		{.name = "webSocketSessionIncomingMessages", .description = "Total number of messages received by obs-websocket from the client"},
		{.name = "webSocketSessionOutgoingMessages", .description = "Total number of messages sent by obs-websocket to the client"},
	}};
};

template <>
struct Metadata<ObsWebSocket::Protocol::BroadcastCustomEventRequest> {
	static constexpr std::array<FieldMeta, 1> fields = {{
		{.name = "eventData", .description = "Data payload to emit to all receivers"},
	}};
};

template <>
struct Metadata<ObsWebSocket::Protocol::CallVendorRequestRequest> {
	static constexpr std::array<FieldMeta, 3> fields = {{
		{.name = "vendorName", .description = "Name of the vendor to use"},
		{.name = "requestType", .description = "The request type to call"},
		{.name = "requestData", .description = "Object containing appropriate request data"},
	}};
};

template <>
struct Metadata<ObsWebSocket::Protocol::CallVendorRequestResponse> {
	static constexpr std::array<FieldMeta, 3> fields = {{
		{.name = "vendorName", .description = "Echoed of `vendorName`"},
		{.name = "requestType", .description = "Echoed of `requestType`"},
		{.name = "responseData", .description = "Object containing appropriate response data. {} if request does not provide any response data"},
	}};
};

template <>
struct Metadata<ObsWebSocket::Protocol::GetHotkeyListResponse> {
	static constexpr std::array<FieldMeta, 1> fields = {{
		{.name = "hotkeys", .description = "Array of hotkey names"},
	}};
};

template <>
struct Metadata<ObsWebSocket::Protocol::TriggerHotkeyByNameRequest> {
	static constexpr std::array<FieldMeta, 2> fields = {{
		{.name = "hotkeyName", .description = "Name of the hotkey to trigger"},
		{.name = "contextName", .description = "Name of context of the hotkey to trigger"},
	}};
};

template <>
struct Metadata<ObsWebSocket::Protocol::TriggerHotkeyByKeySequenceRequest> {
	static constexpr std::array<FieldMeta, 2> fields = {{
		{.name = "keyId", .description = "The OBS key ID to use. See https://github.com/obsproject/obs-studio/blob/master/libobs/obs-hotkeys.h"},
		{.name = "keyModifiers", .description = "Object containing key modifiers to apply"},
	}};
};

template <>
struct Metadata<ObsWebSocket::Protocol::SleepRequest> {
	static constexpr std::array<FieldMeta, 2> fields = {{
		{.name = "sleepMillis", .description = "Number of milliseconds to sleep for (if `SERIAL_REALTIME` mode)"},
		{.name = "sleepFrames", .description = "Number of frames to sleep for (if `SERIAL_FRAME` mode)"},
	}};
};

template <> struct SchemaName<ObsWebSocket::Protocol::GetVersionResponse> { static constexpr std::string_view value = "GetVersionResponse"; };
template <> struct SchemaName<ObsWebSocket::Protocol::GetStatsResponse> { static constexpr std::string_view value = "GetStatsResponse"; };
template <> struct SchemaName<ObsWebSocket::Protocol::BroadcastCustomEventRequest> { static constexpr std::string_view value = "BroadcastCustomEventRequest"; };
template <> struct SchemaName<ObsWebSocket::Protocol::CallVendorRequestRequest> { static constexpr std::string_view value = "CallVendorRequestRequest"; };
template <> struct SchemaName<ObsWebSocket::Protocol::CallVendorRequestResponse> { static constexpr std::string_view value = "CallVendorRequestResponse"; };
template <> struct SchemaName<ObsWebSocket::Protocol::GetHotkeyListResponse> { static constexpr std::string_view value = "GetHotkeyListResponse"; };
template <> struct SchemaName<ObsWebSocket::Protocol::TriggerHotkeyByNameRequest> { static constexpr std::string_view value = "TriggerHotkeyByNameRequest"; };
template <> struct SchemaName<ObsWebSocket::Protocol::TriggerHotkeyByKeySequenceRequest> { static constexpr std::string_view value = "TriggerHotkeyByKeySequenceRequest"; };
template <> struct SchemaName<ObsWebSocket::Protocol::SleepRequest> { static constexpr std::string_view value = "SleepRequest"; };

} // namespace rfl

namespace ObsWebSocket::Protocol {

template <>
struct FieldCatalogExtras<KeyModifiers> {
	static constexpr std::array<FieldCatalogExtra, 4> entries = {{
		{.wireName = "shift", .optionalBehavior = "Not pressed"},
		{.wireName = "control", .optionalBehavior = "Not pressed"},
		{.wireName = "alt", .optionalBehavior = "Not pressed"},
		{.wireName = "command", .optionalBehavior = "Not pressed"},
	}};
};

template <>
struct FieldCatalogExtras<CallVendorRequestRequest> {
	static constexpr std::array<FieldCatalogExtra, 1> entries = {{
		{.wireName = "requestData", .optionalBehavior = "{}"},
	}};
};

template <>
struct FieldCatalogExtras<TriggerHotkeyByKeySequenceRequest> {
	static constexpr std::array<FieldCatalogExtra, 2> entries = {{
		{.wireName = "keyId", .optionalBehavior = "Not pressed"},
		{.wireName = "keyModifiers", .optionalBehavior = "Ignored", .expandNested = true},
	}};
};

using GetVersionProc = rfl::rpc::Procedure<"GetVersion", EmptyPayload, GetVersionResponse>;
template <>
struct RequestContract<GetVersionProc> {
	static constexpr RequestContractMeta meta{
		.description = "Gets data about the current plugin and RPC version.",
		.category = "general",
		.complexity = 1,
		.initialVersion = "5.0.0",
		.rpcVersion = -1,
	};
};

using GetStatsProc = rfl::rpc::Procedure<"GetStats", EmptyPayload, GetStatsResponse>;
template <>
struct RequestContract<GetStatsProc> {
	static constexpr RequestContractMeta meta{
		.description = "Gets statistics about OBS, obs-websocket, and the current session.",
		.category = "general",
		.complexity = 2,
		.initialVersion = "5.0.0",
		.rpcVersion = -1,
	};
};

using BroadcastCustomEventProc = rfl::rpc::Procedure<"BroadcastCustomEvent", BroadcastCustomEventRequest, EmptyPayload>;
template <>
struct RequestContract<BroadcastCustomEventProc> {
	static constexpr RequestContractMeta meta{
		.description = "Broadcasts a `CustomEvent` to all WebSocket clients. Receivers are clients which are identified and subscribed.",
		.category = "general",
		.complexity = 1,
		.initialVersion = "5.0.0",
		.rpcVersion = -1,
	};
};

using CallVendorRequestProc = rfl::rpc::Procedure<"CallVendorRequest", CallVendorRequestRequest, CallVendorRequestResponse>;
template <>
struct RequestContract<CallVendorRequestProc> {
	static constexpr RequestContractMeta meta{
		.description = "Call a request registered to a vendor.\n\nA vendor is a unique name registered by a third-party plugin or script, which allows for custom requests and events to be added to obs-websocket.\nIf a plugin or script implements vendor requests or events, documentation is expected to be provided with them.",
		.category = "general",
		.complexity = 3,
		.initialVersion = "5.0.0",
		.rpcVersion = -1,
	};
};

using GetHotkeyListProc = rfl::rpc::Procedure<"GetHotkeyList", EmptyPayload, GetHotkeyListResponse>;
template <>
struct RequestContract<GetHotkeyListProc> {
	static constexpr RequestContractMeta meta{
		.description = "Gets an array of all hotkey names in OBS.\n\nNote: Hotkey functionality in obs-websocket comes as-is, and we do not guarantee support if things are broken. In 9/10 usages of hotkey requests, there exists a better, more reliable method via other requests.",
		.category = "general",
		.complexity = 4,
		.initialVersion = "5.0.0",
		.rpcVersion = -1,
	};
};

using TriggerHotkeyByNameProc = rfl::rpc::Procedure<"TriggerHotkeyByName", TriggerHotkeyByNameRequest, EmptyPayload>;
template <>
struct RequestContract<TriggerHotkeyByNameProc> {
	static constexpr RequestContractMeta meta{
		.description = "Triggers a hotkey using its name. See `GetHotkeyList`.\n\nNote: Hotkey functionality in obs-websocket comes as-is, and we do not guarantee support if things are broken. In 9/10 usages of hotkey requests, there exists a better, more reliable method via other requests.",
		.category = "general",
		.complexity = 4,
		.initialVersion = "5.0.0",
		.rpcVersion = -1,
	};
};

using TriggerHotkeyByKeySequenceProc = rfl::rpc::Procedure<"TriggerHotkeyByKeySequence", TriggerHotkeyByKeySequenceRequest, EmptyPayload>;
template <>
struct RequestContract<TriggerHotkeyByKeySequenceProc> {
	static constexpr RequestContractMeta meta{
		.description = "Triggers a hotkey using a sequence of keys.\n\nNote: Hotkey functionality in obs-websocket comes as-is, and we do not guarantee support if things are broken. In 9/10 usages of hotkey requests, there exists a better, more reliable method via other requests.",
		.category = "general",
		.complexity = 4,
		.initialVersion = "5.0.0",
		.rpcVersion = -1,
	};
};

using SleepProc = rfl::rpc::Procedure<"Sleep", SleepRequest, EmptyPayload>;
template <>
struct RequestContract<SleepProc> {
	static constexpr RequestContractMeta meta{
		.description = "Sleeps for a time duration or number of frames. Only available in request batches with types `SERIAL_REALTIME` or `SERIAL_FRAME`.",
		.category = "general",
		.complexity = 2,
		.initialVersion = "5.0.0",
		.rpcVersion = -1,
	};
};

using GeneralRequestProcedures = rfl::rpc::Group<
	GetVersionProc,
	GetStatsProc,
	BroadcastCustomEventProc,
	CallVendorRequestProc,
	GetHotkeyListProc,
	TriggerHotkeyByNameProc,
	TriggerHotkeyByKeySequenceProc,
	SleepProc
>;

} // namespace ObsWebSocket::Protocol
