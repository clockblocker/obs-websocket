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

#include "../../procedures/MediaInputs.h"
#include "../CatalogMeta.h"
#include "../SelectorProse.h"

namespace ObsWebSocket::Protocol {

struct MediaInputsRequestDocs {
	static constexpr auto entries = []() consteval {
		constexpr auto d = ObsCategoryBuilder("media inputs");
		return rfl::doc_section(
			d.proc<GetMediaInputStatusProc>(
				{.description = "Gets the status of a media input.\n\nMedia States:\n\n- `OBS_MEDIA_STATE_NONE`\n- `OBS_MEDIA_STATE_PLAYING`\n- `OBS_MEDIA_STATE_OPENING`\n- `OBS_MEDIA_STATE_BUFFERING`\n- `OBS_MEDIA_STATE_PAUSED`\n- `OBS_MEDIA_STATE_STOPPED`\n- `OBS_MEDIA_STATE_ENDED`\n- `OBS_MEDIA_STATE_ERROR`", .complexity = 2},
				rfl::resp_fields({
					{"mediaState", "State of the media input"},
					{"mediaDuration", "Total duration of the playing media in milliseconds. `null` if not playing"},
					{"mediaCursor", "Position of the cursor in milliseconds. `null` if not playing"},
				}),
				rfl::req_overrides({
					{"inputName", "Name of the media input"},
					{"inputUuid", "UUID of the media input"},
				})),
			d.proc<SetMediaInputCursorProc>(
				{.description = "Sets the cursor position of a media input.\n\nThis request does not perform bounds checking of the cursor position.", .complexity = 2},
				rfl::req_fields({
					{"inputName", "Name of the media input"},
					{"inputUuid", "UUID of the media input"},
					{"mediaCursor", "New cursor position to set"},
				})),
			d.proc<OffsetMediaInputCursorProc>(
				{.description = "Offsets the current cursor position of a media input by the specified value.\n\nThis request does not perform bounds checking of the cursor position.", .complexity = 2},
				rfl::req_fields({
					{"inputName", "Name of the media input"},
					{"inputUuid", "UUID of the media input"},
					{"mediaCursorOffset", "Value to offset the current cursor position by"},
				})),
			d.proc<TriggerMediaInputActionProc>(
				{.description = "Triggers an action on a media input.", .complexity = 2},
				rfl::req_fields({
					{"inputName", "Name of the media input"},
					{"inputUuid", "UUID of the media input"},
					{"mediaAction", "Identifier of the `ObsMediaInputAction` enum"},
				})));
	}();
};

} // namespace ObsWebSocket::Protocol
