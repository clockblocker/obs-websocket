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

#include "../../events/MediaInputs.h"
#include "../CatalogMeta.h"

namespace ObsWebSocket::Protocol {

struct MediaInputsEventDocs {
	static constexpr auto entries = []() consteval {
		constexpr auto d = ObsCategoryBuilder("media inputs");
		return rfl::doc_section(
			d.proc<MediaInputPlaybackStartedEvent>(
				{.description = "A media input has started playing.", .complexity = 2},
				rfl::data_fields({
					{"inputName", "Name of the input"},
					{"inputUuid", "UUID of the input"},
				})),
			d.proc<MediaInputPlaybackEndedEvent>(
				{.description = "A media input has finished playing.", .complexity = 2},
				rfl::data_fields({
					{"inputName", "Name of the input"},
					{"inputUuid", "UUID of the input"},
				})),
			d.proc<MediaInputActionTriggeredEvent>(
				{.description = "An action has been performed on an input.", .complexity = 2},
				rfl::data_fields({
					{"inputName", "Name of the input"},
					{"inputUuid", "UUID of the input"},
					{"mediaAction", "Action performed on the input. See `ObsMediaInputAction` enum"},
				})));
	}();
};

} // namespace ObsWebSocket::Protocol
