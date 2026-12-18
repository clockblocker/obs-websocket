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

#include "EventHandler.h"
#include "../protocol/events/Outputs.h"
#include "../utils/Obs_StringHelper.h"

using namespace ObsWebSocket::Protocol;

static bool GetOutputStateActive(ObsOutputState state)
{
	switch (state) {
	case OBS_WEBSOCKET_OUTPUT_STARTED:
	case OBS_WEBSOCKET_OUTPUT_RESUMED:
	case OBS_WEBSOCKET_OUTPUT_RECONNECTED:
		return true;
	case OBS_WEBSOCKET_OUTPUT_STARTING:
	case OBS_WEBSOCKET_OUTPUT_STOPPING:
	case OBS_WEBSOCKET_OUTPUT_STOPPED:
	case OBS_WEBSOCKET_OUTPUT_RECONNECTING:
	case OBS_WEBSOCKET_OUTPUT_PAUSED:
		return false;
	default:
		return false;
	}
}

void EventHandler::HandleStreamStateChanged(ObsOutputState state)
{
	BroadcastTypedEvent<StreamStateChangedEvent>({
		.outputActive = GetOutputStateActive(state),
		.outputState = state,
	});
}

void EventHandler::HandleRecordStateChanged(ObsOutputState state)
{
	std::optional<std::string> outputPath;
	if (state == OBS_WEBSOCKET_OUTPUT_STOPPED || state == OBS_WEBSOCKET_OUTPUT_STARTED) {
		outputPath = Utils::Obs::StringHelper::GetLastRecordFileName();
	}

	BroadcastTypedEvent<RecordStateChangedEvent>({
		.outputActive = GetOutputStateActive(state),
		.outputState = state,
		.outputPath = rfl::Present<std::optional<std::string>>(std::move(outputPath)),
	});
}

void EventHandler::HandleRecordFileChanged(void *param, calldata_t *data)
{
	auto eventHandler = static_cast<EventHandler *>(param);

	eventHandler->BroadcastTypedEvent<RecordFileChangedEvent>({
		.newOutputPath = calldata_string(data, "next_file"),
	});
}

void EventHandler::HandleReplayBufferStateChanged(ObsOutputState state)
{
	BroadcastTypedEvent<ReplayBufferStateChangedEvent>({
		.outputActive = GetOutputStateActive(state),
		.outputState = state,
	});
}

void EventHandler::HandleVirtualcamStateChanged(ObsOutputState state)
{
	BroadcastTypedEvent<VirtualcamStateChangedEvent>({
		.outputActive = GetOutputStateActive(state),
		.outputState = state,
	});
}

void EventHandler::HandleReplayBufferSaved()
{
	BroadcastTypedEvent<ReplayBufferSavedEvent>({
		.savedReplayPath = Utils::Obs::StringHelper::GetLastReplayBufferFileName(),
	});
}
