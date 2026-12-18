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

#include <optional>
#include <string>

#include <rfl/Present.hpp>

#include "../EventRuntime.h"
#include "../ObsProtocolEnums.h"

namespace ObsWebSocket::Protocol {

struct StreamStateChangedEventData {
	bool outputActive = false;
	ObsOutputState outputState = OBS_WEBSOCKET_OUTPUT_UNKNOWN;
};

struct RecordStateChangedEventData {
	bool outputActive = false;
	ObsOutputState outputState = OBS_WEBSOCKET_OUTPUT_UNKNOWN;
	rfl::Present<std::optional<std::string>> outputPath;
};

struct RecordFileChangedEventData {
	std::string newOutputPath;
};

struct ReplayBufferStateChangedEventData {
	bool outputActive = false;
	ObsOutputState outputState = OBS_WEBSOCKET_OUTPUT_UNKNOWN;
};

struct VirtualcamStateChangedEventData {
	bool outputActive = false;
	ObsOutputState outputState = OBS_WEBSOCKET_OUTPUT_UNKNOWN;
};

struct ReplayBufferSavedEventData {
	std::string savedReplayPath;
};

using StreamStateChangedEvent = EventProcedure<"StreamStateChanged", StreamStateChangedEventData, EventSubscription::Outputs>;

using RecordStateChangedEvent = EventProcedure<"RecordStateChanged", RecordStateChangedEventData, EventSubscription::Outputs>;

using RecordFileChangedEvent = EventProcedure<"RecordFileChanged", RecordFileChangedEventData, EventSubscription::Outputs>;

using ReplayBufferStateChangedEvent = EventProcedure<"ReplayBufferStateChanged", ReplayBufferStateChangedEventData, EventSubscription::Outputs>;

using VirtualcamStateChangedEvent = EventProcedure<"VirtualcamStateChanged", VirtualcamStateChangedEventData, EventSubscription::Outputs>;

using ReplayBufferSavedEvent = EventProcedure<"ReplayBufferSaved", ReplayBufferSavedEventData, EventSubscription::Outputs>;

} // namespace ObsWebSocket::Protocol
