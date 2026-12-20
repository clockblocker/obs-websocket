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

#include "../../events/Scenes.h"
#include "../CatalogMeta.h"

namespace ObsWebSocket::Protocol {

struct ScenesEventDocs {
	static constexpr auto entries = []() consteval {
		constexpr auto d = ObsCategoryBuilder("scenes");
		return rfl::doc_section(
			d.proc<SceneCreatedEvent>(
				{.description = "A new scene has been created.", .complexity = 2},
				rfl::data_fields({
					{"sceneName", "Name of the new scene"},
					{"sceneUuid", "UUID of the new scene"},
					{"isGroup", "Whether the new scene is a group"},
				})),
			d.proc<SceneRemovedEvent>(
				{.description = "A scene has been removed.", .complexity = 2},
				rfl::data_fields({
					{"sceneName", "Name of the removed scene"},
					{"sceneUuid", "UUID of the removed scene"},
					{"isGroup", "Whether the scene was a group"},
				})),
			d.proc<SceneNameChangedEvent>(
				{.description = "The name of a scene has changed.", .complexity = 2},
				rfl::data_fields({
					{"sceneUuid", "UUID of the scene"},
					{"oldSceneName", "Old name of the scene"},
					{"sceneName", "New name of the scene"},
				})),
			d.proc<CurrentProgramSceneChangedEvent>(
				{.description = "The current program scene has changed."},
				rfl::data_fields({
					{"sceneName", "Name of the scene that was switched to"},
					{"sceneUuid", "UUID of the scene that was switched to"},
				})),
			d.proc<CurrentPreviewSceneChangedEvent>(
				{.description = "The current preview scene has changed."},
				rfl::data_fields({
					{"sceneName", "Name of the scene that was switched to"},
					{"sceneUuid", "UUID of the scene that was switched to"},
				})),
			d.proc<SceneListChangedEvent>(
				{.description = "The list of scenes has changed.\n\nTODO: Make OBS fire this event when scenes are reordered.", .complexity = 2},
				rfl::data_fields({
					{"scenes", "Updated array of scenes"},
				})));
	}();
};

} // namespace ObsWebSocket::Protocol
