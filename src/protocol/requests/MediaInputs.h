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

#include <rfl/Present.hpp>

#include "../ObsProtocolEnums.h"
#include "../types/Validation.h"

namespace ObsWebSocket::Protocol {

struct GetMediaInputStatusRequest {
	std::optional<NonEmptyString> inputName;
	std::optional<NonEmptyString> inputUuid;
};

struct GetMediaInputStatusResponse {
	ObsMediaState mediaState = ObsMediaState::OBS_MEDIA_STATE_NONE;
	rfl::Present<std::optional<int64_t>> mediaDuration;
	rfl::Present<std::optional<int64_t>> mediaCursor;
};

struct SetMediaInputCursorRequest {
	std::optional<NonEmptyString> inputName;
	std::optional<NonEmptyString> inputUuid;
	NonNegativeInt mediaCursor;
};

struct OffsetMediaInputCursorRequest {
	std::optional<NonEmptyString> inputName;
	std::optional<NonEmptyString> inputUuid;
	int64_t mediaCursorOffset = 0;
};

struct TriggerMediaInputActionRequest {
	std::optional<NonEmptyString> inputName;
	std::optional<NonEmptyString> inputUuid;
	ObsMediaInputAction mediaAction;
};

} // namespace ObsWebSocket::Protocol
