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

#include "../../events/Canvases.h"
#include "../CatalogMeta.h"

namespace ObsWebSocket::Protocol {

struct CanvasesEventDocs {
	static constexpr auto entries = []() consteval {
		constexpr auto d = ObsCategoryBuilder("canvases");
		return rfl::doc_section(
			d.proc<CanvasCreatedEvent>(
				{.description = "A new canvas has been created.", .complexity = 2, .initialVersion = "5.7.0"},
				rfl::data_fields({
					{"canvasName", "Name of the new canvas"},
					{"canvasUuid", "UUID of the new canvas"},
				})),
			d.proc<CanvasRemovedEvent>(
				{.description = "A canvas has been removed.", .complexity = 2, .initialVersion = "5.7.0"},
				rfl::data_fields({
					{"canvasName", "Name of the removed canvas"},
					{"canvasUuid", "UUID of the removed canvas"},
				})),
			d.proc<CanvasNameChangedEvent>(
				{.description = "The name of a canvas has changed.", .complexity = 2, .initialVersion = "5.7.0"},
				rfl::data_fields({
					{"canvasUuid", "UUID of the canvas"},
					{"oldCanvasName", "Old name of the canvas"},
					{"canvasName", "New name of the canvas"},
				})));
	}();
};

} // namespace ObsWebSocket::Protocol
