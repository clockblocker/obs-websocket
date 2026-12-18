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

#include "../../procedures/General.h"
#include "../CatalogMeta.h"

namespace ObsWebSocket::Protocol {

consteval auto DescribeFields(DocFor<GetVersionResponse>)
{
	return rfl::doc({
		{.name = "obsVersion", .description = "Current OBS Studio version"},
		{.name = "obsWebSocketVersion", .description = "Current obs-websocket version"},
		{.name = "rpcVersion", .description = "Current latest obs-websocket RPC version"},
		{.name = "availableRequests", .description = "Array of available RPC requests for the currently negotiated RPC version"},
		{.name = "supportedImageFormats", .description = "Image formats available in `GetSourceScreenshot` and `SaveSourceScreenshot` requests."},
		{.name = "platform", .description = "Name of the platform. Usually `windows`, `macos`, or `ubuntu` (linux flavor). Not guaranteed to be any of those"},
		{.name = "platformDescription", .description = "Description of the platform, like `Windows 10 (10.0)`"},
	});
}

consteval auto DescribeFields(DocFor<GetStatsResponse>)
{
	return rfl::doc({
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
	});
}

consteval auto DescribeFields(DocFor<BroadcastCustomEventRequest>)
{
	return rfl::doc({
		{.name = "eventData", .description = "Data payload to emit to all receivers"},
	});
}

consteval auto DescribeFields(DocFor<CallVendorRequestRequest>)
{
	return rfl::doc({
		{.name = "vendorName", .description = "Name of the vendor to use"},
		{.name = "requestType", .description = "The request type to call"},
		{.name = "requestData", .description = "Object containing appropriate request data"},
	});
}

consteval auto DescribeFields(DocFor<CallVendorRequestResponse>)
{
	return rfl::doc({
		{.name = "vendorName", .description = "Echoed of `vendorName`"},
		{.name = "requestType", .description = "Echoed of `requestType`"},
		{.name = "responseData", .description = "Object containing appropriate response data. {} if request does not provide any response data"},
	});
}

consteval auto DescribeFields(DocFor<GetHotkeyListResponse>)
{
	return rfl::doc({
		{.name = "hotkeys", .description = "Array of hotkey names"},
	});
}

consteval auto DescribeFields(DocFor<TriggerHotkeyByNameRequest>)
{
	return rfl::doc({
		{.name = "hotkeyName", .description = "Name of the hotkey to trigger"},
		{.name = "contextName", .description = "Name of context of the hotkey to trigger"},
	});
}

consteval auto DescribeFields(DocFor<TriggerHotkeyByKeySequenceRequest>)
{
	return rfl::doc({
		{.name = "keyId", .description = "The OBS key ID to use. See https://github.com/obsproject/obs-studio/blob/master/libobs/obs-hotkeys.h"},
		{.name = "keyModifiers", .description = "Object containing key modifiers to apply"},
	});
}

consteval auto DescribeFields(DocFor<SleepRequest>)
{
	return rfl::doc({
		{.name = "sleepMillis", .description = "Number of milliseconds to sleep for (if `SERIAL_REALTIME` mode)"},
		{.name = "sleepFrames", .description = "Number of frames to sleep for (if `SERIAL_FRAME` mode)"},
	});
}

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

consteval ContractDoc Describe(DocFor<GetVersionProc>)
{
	return {.description = "Gets data about the current plugin and RPC version.",
		.category = "general"};
}

consteval ContractDoc Describe(DocFor<GetStatsProc>)
{
	return {.description = "Gets statistics about OBS, obs-websocket, and the current session.",
		.category = "general", .complexity = 2};
}

consteval ContractDoc Describe(DocFor<BroadcastCustomEventProc>)
{
	return {.description = "Broadcasts a `CustomEvent` to all WebSocket clients. Receivers are clients which are identified and subscribed.",
		.category = "general"};
}

consteval ContractDoc Describe(DocFor<CallVendorRequestProc>)
{
	return {.description = "Call a request registered to a vendor.\n\nA vendor is a unique name registered by a third-party plugin or script, which allows for custom requests and events to be added to obs-websocket.\nIf a plugin or script implements vendor requests or events, documentation is expected to be provided with them.",
		.category = "general", .complexity = 3};
}

consteval ContractDoc Describe(DocFor<GetHotkeyListProc>)
{
	return {.description = "Gets an array of all hotkey names in OBS.\n\nNote: Hotkey functionality in obs-websocket comes as-is, and we do not guarantee support if things are broken. In 9/10 usages of hotkey requests, there exists a better, more reliable method via other requests.",
		.category = "general", .complexity = 4};
}

consteval ContractDoc Describe(DocFor<TriggerHotkeyByNameProc>)
{
	return {.description = "Triggers a hotkey using its name. See `GetHotkeyList`.\n\nNote: Hotkey functionality in obs-websocket comes as-is, and we do not guarantee support if things are broken. In 9/10 usages of hotkey requests, there exists a better, more reliable method via other requests.",
		.category = "general", .complexity = 4};
}

consteval ContractDoc Describe(DocFor<TriggerHotkeyByKeySequenceProc>)
{
	return {.description = "Triggers a hotkey using a sequence of keys.\n\nNote: Hotkey functionality in obs-websocket comes as-is, and we do not guarantee support if things are broken. In 9/10 usages of hotkey requests, there exists a better, more reliable method via other requests.",
		.category = "general", .complexity = 4};
}

consteval ContractDoc Describe(DocFor<SleepProc>)
{
	return {.description = "Sleeps for a time duration or number of frames. Only available in request batches with types `SERIAL_REALTIME` or `SERIAL_FRAME`.",
		.category = "general", .complexity = 2};
}

} // namespace ObsWebSocket::Protocol
