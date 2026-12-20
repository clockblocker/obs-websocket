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

#include "../../events/SceneItems.h"
#include "../CatalogMeta.h"

namespace ObsWebSocket::Protocol {

struct SceneItemsEventDocs {
	static constexpr auto entries = []() consteval {
		constexpr auto d = ObsCategoryBuilder("scene items");
		return rfl::doc_section(
			d.proc<SceneItemCreatedEvent>(
				{.description = "A scene item has been created.", .complexity = 3},
				rfl::data_fields({
					{"sceneName", "Name of the scene the item was added to"},
					{"sceneUuid", "UUID of the scene the item was added to"},
					{"sourceName", "Name of the underlying source (input/scene)"},
					{"sourceUuid", "UUID of the underlying source (input/scene)"},
					{"sceneItemId", "Numeric ID of the scene item"},
					{"sceneItemIndex", "Index position of the item"},
				})),
			d.proc<SceneItemRemovedEvent>(
				{.description = "A scene item has been removed.\n\nThis event is not emitted when the scene the item is in is removed.", .complexity = 3},
				rfl::data_fields({
					{"sceneName", "Name of the scene the item was removed from"},
					{"sceneUuid", "UUID of the scene the item was removed from"},
					{"sourceName", "Name of the underlying source (input/scene)"},
					{"sourceUuid", "UUID of the underlying source (input/scene)"},
					{"sceneItemId", "Numeric ID of the scene item"},
				})),
			d.proc<SceneItemListReindexedEvent>(
				{.description = "A scene's item list has been reindexed.", .complexity = 3},
				rfl::data_fields({
					{"sceneName", "Name of the scene"},
					{"sceneUuid", "UUID of the scene"},
					{"sceneItems", "Array of scene item objects"},
				})),
			d.proc<SceneItemEnableStateChangedEvent>(
				{.description = "A scene item's enable state has changed.", .complexity = 3},
				rfl::data_fields({
					{"sceneName", "Name of the scene the item is in"},
					{"sceneUuid", "UUID of the scene the item is in"},
					{"sceneItemId", "Numeric ID of the scene item"},
					{"sceneItemEnabled", "Whether the scene item is enabled (visible)"},
				})),
			d.proc<SceneItemLockStateChangedEvent>(
				{.description = "A scene item's lock state has changed.", .complexity = 3},
				rfl::data_fields({
					{"sceneName", "Name of the scene the item is in"},
					{"sceneUuid", "UUID of the scene the item is in"},
					{"sceneItemId", "Numeric ID of the scene item"},
					{"sceneItemLocked", "Whether the scene item is locked"},
				})),
			d.proc<SceneItemSelectedEvent>(
				{.description = "A scene item has been selected in the Ui.", .complexity = 2},
				rfl::data_fields({
					{"sceneName", "Name of the scene the item is in"},
					{"sceneUuid", "UUID of the scene the item is in"},
					{"sceneItemId", "Numeric ID of the scene item"},
				})),
			d.proc<SceneItemTransformChangedEvent>(
				{.description = "The transform/crop of a scene item has changed.", .complexity = 4},
				rfl::data_fields({
					{"sceneName", "The name of the scene the item is in"},
					{"sceneUuid", "The UUID of the scene the item is in"},
					{"sceneItemId", "Numeric ID of the scene item"},
					{"sceneItemTransform", "New transform/crop info of the scene item"},
				})));
	}();
};

} // namespace ObsWebSocket::Protocol
