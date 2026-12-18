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
#include <string_view>

#include <rfl/SchemaName.hpp>

#include "../../procedures/MediaInputs.h"
#include "../CatalogMeta.h"

namespace rfl {

template <>
struct Documentation<ObsWebSocket::Protocol::GetMediaInputStatusRequest, ObsWebSocket::Protocol::ObsCatalog> {
	static constexpr std::array<FieldDoc, 2> fields = {{
		{.name = "inputName", .description = "Name of the media input"},
		{.name = "inputUuid", .description = "UUID of the media input"},
	}};
};

template <>
struct Documentation<ObsWebSocket::Protocol::GetMediaInputStatusResponse, ObsWebSocket::Protocol::ObsCatalog> {
	static constexpr std::array<FieldDoc, 3> fields = {{
		{.name = "mediaState", .description = "State of the media input"},
		{.name = "mediaDuration", .description = "Total duration of the playing media in milliseconds. `null` if not playing"},
		{.name = "mediaCursor", .description = "Position of the cursor in milliseconds. `null` if not playing"},
	}};
};

template <>
struct Documentation<ObsWebSocket::Protocol::SetMediaInputCursorRequest, ObsWebSocket::Protocol::ObsCatalog> {
	static constexpr std::array<FieldDoc, 3> fields = {{
		{.name = "inputName", .description = "Name of the media input"},
		{.name = "inputUuid", .description = "UUID of the media input"},
		{.name = "mediaCursor", .description = "New cursor position to set"},
	}};
};

template <>
struct Documentation<ObsWebSocket::Protocol::OffsetMediaInputCursorRequest, ObsWebSocket::Protocol::ObsCatalog> {
	static constexpr std::array<FieldDoc, 3> fields = {{
		{.name = "inputName", .description = "Name of the media input"},
		{.name = "inputUuid", .description = "UUID of the media input"},
		{.name = "mediaCursorOffset", .description = "Value to offset the current cursor position by"},
	}};
};

template <>
struct Documentation<ObsWebSocket::Protocol::TriggerMediaInputActionRequest, ObsWebSocket::Protocol::ObsCatalog> {
	static constexpr std::array<FieldDoc, 3> fields = {{
		{.name = "inputName", .description = "Name of the media input"},
		{.name = "inputUuid", .description = "UUID of the media input"},
		{.name = "mediaAction", .description = "Identifier of the `ObsMediaInputAction` enum"},
	}};
};


template <> struct SchemaName<ObsWebSocket::Protocol::GetMediaInputStatusRequest> { static constexpr std::string_view value = "GetMediaInputStatusRequest"; };
template <> struct SchemaName<ObsWebSocket::Protocol::GetMediaInputStatusResponse> { static constexpr std::string_view value = "GetMediaInputStatusResponse"; };
template <> struct SchemaName<ObsWebSocket::Protocol::SetMediaInputCursorRequest> { static constexpr std::string_view value = "SetMediaInputCursorRequest"; };
template <> struct SchemaName<ObsWebSocket::Protocol::OffsetMediaInputCursorRequest> { static constexpr std::string_view value = "OffsetMediaInputCursorRequest"; };
template <> struct SchemaName<ObsWebSocket::Protocol::TriggerMediaInputActionRequest> { static constexpr std::string_view value = "TriggerMediaInputActionRequest"; };

} // namespace rfl

namespace ObsWebSocket::Protocol {

template <>
struct RequestContract<GetMediaInputStatusProc> {
	static constexpr RequestContractMeta meta{
		.description = "Gets the status of a media input.\n\nMedia States:\n\n- `OBS_MEDIA_STATE_NONE`\n- `OBS_MEDIA_STATE_PLAYING`\n- `OBS_MEDIA_STATE_OPENING`\n- `OBS_MEDIA_STATE_BUFFERING`\n- `OBS_MEDIA_STATE_PAUSED`\n- `OBS_MEDIA_STATE_STOPPED`\n- `OBS_MEDIA_STATE_ENDED`\n- `OBS_MEDIA_STATE_ERROR`",
		.category = "media inputs",
		.complexity = 2,
		.initialVersion = "5.0.0",
		.rpcVersion = -1,
	};
};

template <>
struct RequestContract<SetMediaInputCursorProc> {
	static constexpr RequestContractMeta meta{
		.description = "Sets the cursor position of a media input.\n\nThis request does not perform bounds checking of the cursor position.",
		.category = "media inputs",
		.complexity = 2,
		.initialVersion = "5.0.0",
		.rpcVersion = -1,
	};
};

template <>
struct RequestContract<OffsetMediaInputCursorProc> {
	static constexpr RequestContractMeta meta{
		.description = "Offsets the current cursor position of a media input by the specified value.\n\nThis request does not perform bounds checking of the cursor position.",
		.category = "media inputs",
		.complexity = 2,
		.initialVersion = "5.0.0",
		.rpcVersion = -1,
	};
};

template <>
struct RequestContract<TriggerMediaInputActionProc> {
	static constexpr RequestContractMeta meta{
		.description = "Triggers an action on a media input.",
		.category = "media inputs",
		.complexity = 2,
		.initialVersion = "5.0.0",
		.rpcVersion = -1,
	};
};

} // namespace ObsWebSocket::Protocol
