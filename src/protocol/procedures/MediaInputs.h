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
#include <optional>

#include <rfl/Flatten.hpp>
#include <rfl/Present.hpp>
#include <rfl/rpc/Types.hpp>

#include "../ObsProtocolEnums.h"
#include "../types/EmptyPayload.h"
#include "../types/Selectors.h"
#include "../types/Validation.h"

namespace ObsWebSocket::Protocol {

using GetMediaInputStatusRequest = InputSelector;

struct GetMediaInputStatusResponse {
	ObsMediaState mediaState = ObsMediaState::OBS_MEDIA_STATE_NONE;
	rfl::Present<std::optional<int64_t>> mediaDuration;
	rfl::Present<std::optional<int64_t>> mediaCursor;
};

struct SetMediaInputCursorRequest {
	rfl::Flatten<InputSelector> input;
	NonNegativeInt mediaCursor;
};

struct OffsetMediaInputCursorRequest {
	rfl::Flatten<InputSelector> input;
	int64_t mediaCursorOffset = 0;
};

struct TriggerMediaInputActionRequest {
	rfl::Flatten<InputSelector> input;
	ObsMediaInputAction mediaAction;
};

using GetMediaInputStatusProc = rfl::rpc::Procedure<"GetMediaInputStatus", GetMediaInputStatusRequest, GetMediaInputStatusResponse>;
using SetMediaInputCursorProc = rfl::rpc::Procedure<"SetMediaInputCursor", SetMediaInputCursorRequest, EmptyPayload>;
using OffsetMediaInputCursorProc = rfl::rpc::Procedure<"OffsetMediaInputCursor", OffsetMediaInputCursorRequest, EmptyPayload>;
using TriggerMediaInputActionProc = rfl::rpc::Procedure<"TriggerMediaInputAction", TriggerMediaInputActionRequest, EmptyPayload>;

using MediaInputsRequestProcedures = rfl::rpc::Group<
	GetMediaInputStatusProc,
	SetMediaInputCursorProc,
	OffsetMediaInputCursorProc,
	TriggerMediaInputActionProc
>;

} // namespace ObsWebSocket::Protocol
