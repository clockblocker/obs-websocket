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

#include <cstdint>
#include <string>
#include <vector>

#include <rfl/Flatten.hpp>
#include <rfl/rpc/Types.hpp>

#include "../types/DynamicObject.h"
#include "../types/EmptyPayload.h"
#include "../types/Outputs.h"
#include "../types/Selectors.h"
#include "../types/Validation.h"

namespace ObsWebSocket::Protocol {

struct GetVirtualCamStatusResponse {
	bool outputActive = false;
};

struct ToggleVirtualCamResponse {
	bool outputActive = false;
};

struct GetReplayBufferStatusResponse {
	bool outputActive = false;
};

struct ToggleReplayBufferResponse {
	bool outputActive = false;
};

struct GetLastReplayBufferReplayResponse {
	std::string savedReplayPath;
};

struct GetOutputListResponse {
	std::vector<OutputEntry> outputs;
};

using GetOutputStatusRequest = OutputSelector;

struct GetOutputStatusResponse {
	bool outputActive = false;
	bool outputReconnecting = false;
	std::string outputTimecode;
	uint64_t outputDuration = 0;
	float outputCongestion = 0.0f;
	uint64_t outputBytes = 0;
	int outputSkippedFrames = 0;
	int outputTotalFrames = 0;
};

using ToggleOutputRequest = OutputSelector;

struct ToggleOutputResponse {
	bool outputActive = false;
};

using StartOutputRequest = OutputSelector;

using StopOutputRequest = OutputSelector;

using GetOutputSettingsRequest = OutputSelector;

struct GetOutputSettingsResponse {
	RawJsonObject outputSettings = MakeEmptyRawJsonObject();
};

struct SetOutputSettingsRequest {
	rfl::Flatten<OutputSelector> output;
	RawJsonObject outputSettings;
};

using GetVirtualCamStatusProc = rfl::rpc::Procedure<"GetVirtualCamStatus", EmptyPayload, GetVirtualCamStatusResponse>;
using ToggleVirtualCamProc = rfl::rpc::Procedure<"ToggleVirtualCam", EmptyPayload, ToggleVirtualCamResponse>;
using StartVirtualCamProc = rfl::rpc::Procedure<"StartVirtualCam", EmptyPayload, EmptyPayload>;
using StopVirtualCamProc = rfl::rpc::Procedure<"StopVirtualCam", EmptyPayload, EmptyPayload>;
using GetReplayBufferStatusProc = rfl::rpc::Procedure<"GetReplayBufferStatus", EmptyPayload, GetReplayBufferStatusResponse>;
using ToggleReplayBufferProc = rfl::rpc::Procedure<"ToggleReplayBuffer", EmptyPayload, ToggleReplayBufferResponse>;
using StartReplayBufferProc = rfl::rpc::Procedure<"StartReplayBuffer", EmptyPayload, EmptyPayload>;
using StopReplayBufferProc = rfl::rpc::Procedure<"StopReplayBuffer", EmptyPayload, EmptyPayload>;
using SaveReplayBufferProc = rfl::rpc::Procedure<"SaveReplayBuffer", EmptyPayload, EmptyPayload>;
using GetLastReplayBufferReplayProc = rfl::rpc::Procedure<"GetLastReplayBufferReplay", EmptyPayload, GetLastReplayBufferReplayResponse>;
using GetOutputListProc = rfl::rpc::Procedure<"GetOutputList", EmptyPayload, GetOutputListResponse>;
using GetOutputStatusProc = rfl::rpc::Procedure<"GetOutputStatus", GetOutputStatusRequest, GetOutputStatusResponse>;
using ToggleOutputProc = rfl::rpc::Procedure<"ToggleOutput", ToggleOutputRequest, ToggleOutputResponse>;
using StartOutputProc = rfl::rpc::Procedure<"StartOutput", StartOutputRequest, EmptyPayload>;
using StopOutputProc = rfl::rpc::Procedure<"StopOutput", StopOutputRequest, EmptyPayload>;
using GetOutputSettingsProc = rfl::rpc::Procedure<"GetOutputSettings", GetOutputSettingsRequest, GetOutputSettingsResponse>;
using SetOutputSettingsProc = rfl::rpc::Procedure<"SetOutputSettings", SetOutputSettingsRequest, EmptyPayload>;

using OutputsRequestProcedures = rfl::rpc::Group<
	GetVirtualCamStatusProc,
	ToggleVirtualCamProc,
	StartVirtualCamProc,
	StopVirtualCamProc,
	GetReplayBufferStatusProc,
	ToggleReplayBufferProc,
	StartReplayBufferProc,
	StopReplayBufferProc,
	SaveReplayBufferProc,
	GetLastReplayBufferReplayProc,
	GetOutputListProc,
	GetOutputStatusProc,
	ToggleOutputProc,
	StartOutputProc,
	StopOutputProc,
	GetOutputSettingsProc,
	SetOutputSettingsProc
>;

} // namespace ObsWebSocket::Protocol
