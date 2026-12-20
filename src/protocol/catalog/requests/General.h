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

#include "../../procedures/General.h"
#include "../CatalogMeta.h"

namespace ObsWebSocket::Protocol {

struct GeneralRequestDocs {
	static constexpr auto entries = []() consteval {
		constexpr auto d = ObsCategoryBuilder("general");
		return rfl::doc_section(
			d.proc<GetVersionProc>(
				{.description = "Gets data about the current plugin and RPC version."},
				rfl::resp_fields({
					{"obsVersion", "Current OBS Studio version"},
					{"obsWebSocketVersion", "Current obs-websocket version"},
					{"rpcVersion", "Current latest obs-websocket RPC version"},
					{"availableRequests", "Array of available RPC requests for the currently negotiated RPC version"},
					{"supportedImageFormats", "Image formats available in `GetSourceScreenshot` and `SaveSourceScreenshot` requests."},
					{"platform", "Name of the platform. Usually `windows`, `macos`, or `ubuntu` (linux flavor). Not guaranteed to be any of those"},
					{"platformDescription", "Description of the platform, like `Windows 10 (10.0)`"},
				})),
			d.proc<GetStatsProc>(
				{.description = "Gets statistics about OBS, obs-websocket, and the current session.", .complexity = 2},
				rfl::resp_fields({
					{"cpuUsage", "Current CPU usage in percent"},
					{"memoryUsage", "Amount of memory in MB currently being used by OBS"},
					{"availableDiskSpace", "Available disk space on the device being used for recording storage"},
					{"activeFps", "Current FPS being rendered"},
					{"averageFrameRenderTime", "Average time in milliseconds that OBS is taking to render a frame"},
					{"renderSkippedFrames", "Number of frames skipped by OBS in the render thread"},
					{"renderTotalFrames", "Total number of frames outputted by the render thread"},
					{"outputSkippedFrames", "Number of frames skipped by OBS in the output thread"},
					{"outputTotalFrames", "Total number of frames outputted by the output thread"},
					{"webSocketSessionIncomingMessages", "Total number of messages received by obs-websocket from the client"},
					{"webSocketSessionOutgoingMessages", "Total number of messages sent by obs-websocket to the client"},
				})),
			d.proc<BroadcastCustomEventProc>(
				{.description = "Broadcasts a `CustomEvent` to all WebSocket clients. Receivers are clients which are identified and subscribed."},
				rfl::req_fields({
					{"eventData", "Data payload to emit to all receivers"},
				})),
			d.proc<CallVendorRequestProc>(
				{.description = "Call a request registered to a vendor.\n\nA vendor is a unique name registered by a third-party plugin or script, which allows for custom requests and events to be added to obs-websocket.\nIf a plugin or script implements vendor requests or events, documentation is expected to be provided with them.", .complexity = 3},
				rfl::req_fields({
					{"vendorName", "Name of the vendor to use"},
					{"requestType", "The request type to call"},
					{"requestData", "Object containing appropriate request data"},
				}),
				rfl::resp_fields({
					{"vendorName", "Echoed of `vendorName`"},
					{"requestType", "Echoed of `requestType`"},
					{"responseData", "Object containing appropriate response data. {} if request does not provide any response data"},
				}),
				d.req_extras({
					{.wireName = "requestData", .optionalBehavior = "{}"},
				})),
			d.proc<GetHotkeyListProc>(
				{.description = "Gets an array of all hotkey names in OBS.\n\nNote: Hotkey functionality in obs-websocket comes as-is, and we do not guarantee support if things are broken. In 9/10 usages of hotkey requests, there exists a better, more reliable method via other requests.", .complexity = 4},
				rfl::resp_fields({
					{"hotkeys", "Array of hotkey names"},
				})),
			d.proc<TriggerHotkeyByNameProc>(
				{.description = "Triggers a hotkey using its name. See `GetHotkeyList`.\n\nNote: Hotkey functionality in obs-websocket comes as-is, and we do not guarantee support if things are broken. In 9/10 usages of hotkey requests, there exists a better, more reliable method via other requests.", .complexity = 4},
				rfl::req_fields({
					{"hotkeyName", "Name of the hotkey to trigger"},
					{"contextName", "Name of context of the hotkey to trigger"},
				})),
			d.proc<TriggerHotkeyByKeySequenceProc>(
				{.description = "Triggers a hotkey using a sequence of keys.\n\nNote: Hotkey functionality in obs-websocket comes as-is, and we do not guarantee support if things are broken. In 9/10 usages of hotkey requests, there exists a better, more reliable method via other requests.", .complexity = 4},
				rfl::req_fields({
					{"keyId", "The OBS key ID to use. See https://github.com/obsproject/obs-studio/blob/master/libobs/obs-hotkeys.h"},
					{"keyModifiers", "Object containing key modifiers to apply"},
				}),
				d.req_extras({
					{.wireName = "keyId", .optionalBehavior = "Not pressed"},
					{.wireName = "keyModifiers", .optionalBehavior = "Ignored", .expandNested = true},
				})),
			d.proc<SleepProc>(
				{.description = "Sleeps for a time duration or number of frames. Only available in request batches with types `SERIAL_REALTIME` or `SERIAL_FRAME`.", .complexity = 2},
				rfl::req_fields({
					{"sleepMillis", "Number of milliseconds to sleep for (if `SERIAL_REALTIME` mode)"},
					{"sleepFrames", "Number of frames to sleep for (if `SERIAL_FRAME` mode)"},
				})));
	}();
};

} // namespace ObsWebSocket::Protocol
