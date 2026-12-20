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

#include "../types/Selectors.h"
#include "CatalogMeta.h"

namespace ObsWebSocket::Protocol {

// ============================================================================
// Exporter-only shared selector prose inherited by direct selector aliases and
// `rfl::Flatten<*Selector>` composite requests. Runtime `AcquireInput` honors
// optional `canvasUuid` on name lookups (matching upstream OBS), while
// `docs/generated/protocol.json` omits it on input requests.
// ============================================================================

struct SelectorProseDocs {
	static constexpr auto entries = []() consteval {
		constexpr auto d = ObsTypeBuilder();
		return rfl::doc_section(
			d.type<InputSelector>(
				rfl::fields({
					{"canvasUuid", "UUID of the canvas the input is in, if using the inputName field"},
					{"inputName", "Name of the input"},
					{"inputUuid", "UUID of the input"},
				}),
				d.extras({
					{.wireName = "canvasUuid", .hiddenFromCatalog = true},
				})),
			d.type<SceneSelector>(rfl::fields({
				{"canvasUuid", "UUID of the canvas the scene is in, if using the sceneName field"},
				{"sceneName", "Name of the scene"},
				{"sceneUuid", "UUID of the scene"},
			})),
			d.type<SceneItemSelector>(rfl::fields({
				{"canvasUuid", "UUID of the canvas the scene is in, if using the sceneName field"},
				{"sceneName", "Name of the scene the item is in"},
				{"sceneUuid", "UUID of the scene the item is in"},
				{"sceneItemId", "Numeric ID of the scene item"},
			})),
			d.type<SourceSelector>(rfl::fields({
				{"canvasUuid", "UUID of the canvas the source is in, if using the sourceName field"},
				{"sourceName", "Name of the source"},
				{"sourceUuid", "UUID of the source"},
			})),
			d.type<SourceFilterSelector>(rfl::fields({
				{"canvasUuid", "UUID of the canvas the source is in, if using the sourceName field"},
				{"sourceName", "Name of the source the filter is on"},
				{"sourceUuid", "UUID of the source the filter is on"},
				{"filterName", "Name of the filter"},
			})),
			d.type<OutputSelector>(rfl::fields({
				{"outputName", "Output name"},
			})),
			d.type<ProfileSelector>(rfl::fields({
				{"profileName", "Name of the profile"},
			})),
			d.type<SceneCollectionSelector>(rfl::fields({
				{"sceneCollectionName", "Name of the scene collection"},
			})));
	}();
};

} // namespace ObsWebSocket::Protocol
