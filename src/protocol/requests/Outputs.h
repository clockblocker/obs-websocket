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

#include "../types/DynamicObject.h"
#include "../types/Outputs.h"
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

struct GetOutputStatusRequest {
	NonEmptyString outputName;
};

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

struct ToggleOutputRequest {
	NonEmptyString outputName;
};

struct ToggleOutputResponse {
	bool outputActive = false;
};

struct StartOutputRequest {
	NonEmptyString outputName;
};

struct StopOutputRequest {
	NonEmptyString outputName;
};

struct GetOutputSettingsRequest {
	NonEmptyString outputName;
};

struct GetOutputSettingsResponse {
	RawJsonObject outputSettings = MakeEmptyRawJsonObject();
};

struct SetOutputSettingsRequest {
	NonEmptyString outputName;
	RawJsonObject outputSettings;
};

} // namespace ObsWebSocket::Protocol
