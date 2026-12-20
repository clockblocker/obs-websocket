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

#include "../../procedures/SceneItems.h"
#include "../CatalogMeta.h"
#include "../SelectorProse.h"

namespace ObsWebSocket::Protocol {

struct SceneItemsRequestDocs {
	static constexpr auto entries = []() consteval {
		constexpr auto d = ObsCategoryBuilder("scene items");
		return rfl::doc_section(
			d.proc<GetSceneItemListProc>(
				{.description = "Gets a list of all scene items in a scene.\n\nScenes only", .complexity = 3},
				rfl::resp_fields({
					{"sceneItems", "Array of scene items in the scene"},
				}),
				rfl::req_overrides({
					{"sceneName", "Name of the scene to get the items of"},
					{"sceneUuid", "UUID of the scene to get the items of"},
				})),
			d.proc<GetGroupSceneItemListProc>(
				{.description = "Basically GetSceneItemList, but for groups.\n\nUsing groups at all in OBS is discouraged, as they are very broken under the hood. Please use nested scenes instead.\n\nGroups only", .complexity = 3},
				rfl::resp_fields({
					{"sceneItems", "Array of scene items in the group"},
				}),
				rfl::req_overrides({
					{"canvasUuid", "UUID of the canvas the group is in, if using the sceneName field"},
					{"sceneName", "Name of the group to get the items of"},
					{"sceneUuid", "UUID of the group to get the items of"},
				})),
			d.proc<GetSceneItemIdProc>(
				{.description = "Searches a scene for a source, and returns its id.\n\nScenes and Groups", .complexity = 3},
				rfl::req_fields({
					{"canvasUuid", "UUID of the canvas the scene or group is in, if using the sceneName field"},
					{"sceneName", "Name of the scene or group to search in"},
					{"sceneUuid", "UUID of the scene or group to search in"},
					{"sourceName", "Name of the source to find"},
					{"searchOffset", "Number of matches to skip during search. >= 0 means first forward. -1 means last (top) item"},
				}),
				rfl::resp_fields({
					{"sceneItemId", "Numeric ID of the scene item"},
				}),
				d.req_extras({
					{.wireName = "searchOffset", .optionalBehavior = "0"},
				})),
			d.proc<GetSceneItemSourceProc>(
				{.description = "Gets the source associated with a scene item.", .complexity = 3, .initialVersion = "5.4.0"},
				rfl::resp_fields({
					{"sourceName", "Name of the source associated with the scene item"},
					{"sourceUuid", "UUID of the source associated with the scene item"},
				})),
			d.proc<CreateSceneItemProc>(
				{.description = "Creates a new scene item using a source.\n\nScenes only", .complexity = 3},
				rfl::req_fields({
					{"sceneName", "Name of the scene to create the new item in"},
					{"sceneUuid", "UUID of the scene to create the new item in"},
					{"sourceName", "Name of the source to add to the scene"},
					{"sourceUuid", "UUID of the source to add to the scene"},
					{"sceneItemEnabled", "Enable state to apply to the scene item on creation"},
				}),
				rfl::resp_fields({
					{"sceneItemId", "Numeric ID of the scene item"},
				}),
				d.req_extras({
					{.wireName = "sceneItemEnabled", .optionalBehavior = "True"},
				})),
			d.proc<RemoveSceneItemProc>({.description = "Removes a scene item from a scene.\n\nScenes only", .complexity = 3}),
			d.proc<DuplicateSceneItemProc>(
				{.description = "Duplicates a scene item, copying all transform and crop info.\n\nScenes only", .complexity = 3},
				rfl::req_fields({
					{"destinationSceneName", "Name of the scene to create the duplicated item in"},
					{"destinationSceneUuid", "UUID of the scene to create the duplicated item in"},
					{"destinationCanvasUuid", "UUID of the canvas the destination scene is in"},
				}),
				rfl::resp_fields({
					{"sceneItemId", "Numeric ID of the duplicated scene item"},
				}),
				d.req_extras({
					{.wireName = "destinationSceneName", .optionalBehavior = "From scene is assumed"},
					{.wireName = "destinationSceneUuid", .optionalBehavior = "From scene is assumed"},
					{.wireName = "destinationCanvasUuid", .hiddenFromCatalog = true},
				})),
			d.proc<GetSceneItemTransformProc>(
				{.description = "Gets the transform and crop info of a scene item.\n\nScenes and Groups", .complexity = 3},
				rfl::resp_fields({
					{"sceneItemTransform", "Object containing scene item transform info"},
				})),
			d.proc<SetSceneItemTransformProc>(
				{.description = "Sets the transform and crop info of a scene item.", .complexity = 3},
				rfl::req_fields({
					{"sceneItemTransform", "Object containing scene item transform info to update"},
				})),
			d.proc<GetSceneItemEnabledProc>(
				{.description = "Gets the enable state of a scene item.\n\nScenes and Groups", .complexity = 3},
				rfl::resp_fields({
					{"sceneItemEnabled", "Whether the scene item is enabled. `true` for enabled, `false` for disabled"},
				})),
			d.proc<SetSceneItemEnabledProc>(
				{.description = "Sets the enable state of a scene item.\n\nScenes and Groups", .complexity = 3},
				rfl::req_fields({
					{"sceneItemEnabled", "New enable state of the scene item"},
				})),
			d.proc<GetSceneItemLockedProc>(
				{.description = "Gets the lock state of a scene item.\n\nScenes and Groups", .complexity = 3},
				rfl::resp_fields({
					{"sceneItemLocked", "Whether the scene item is locked. `true` for locked, `false` for unlocked"},
				})),
			d.proc<SetSceneItemLockedProc>(
				{.description = "Sets the lock state of a scene item.\n\nScenes and Group", .complexity = 3},
				rfl::req_fields({
					{"sceneItemLocked", "New lock state of the scene item"},
				})),
			d.proc<GetSceneItemIndexProc>(
				{.description = "Gets the index position of a scene item in a scene.\n\nAn index of 0 is at the bottom of the source list in the UI.\n\nScenes and Groups", .complexity = 3},
				rfl::resp_fields({
					{"sceneItemIndex", "Index position of the scene item"},
				})),
			d.proc<SetSceneItemIndexProc>(
				{.description = "Sets the index position of a scene item in a scene.\n\nScenes and Groups", .complexity = 3},
				rfl::req_fields({
					{"sceneItemIndex", "New index position of the scene item"},
				}),
				d.req_extras({
					{.wireName = "sceneItemIndex", .hasRestrictionsOverride = true, .restrictionsOverride = ">= 0"},
				})),
			d.proc<GetSceneItemBlendModeProc>(
				{.description = "Gets the blend mode of a scene item.\n\nBlend modes:\n\n- `OBS_BLEND_NORMAL`\n- `OBS_BLEND_ADDITIVE`\n- `OBS_BLEND_SUBTRACT`\n- `OBS_BLEND_SCREEN`\n- `OBS_BLEND_MULTIPLY`\n- `OBS_BLEND_LIGHTEN`\n- `OBS_BLEND_DARKEN`\n\nScenes and Groups", .complexity = 2},
				rfl::resp_fields({
					{"sceneItemBlendMode", "Current blend mode"},
				})),
			d.proc<SetSceneItemBlendModeProc>(
				{.description = "Sets the blend mode of a scene item.\n\nScenes and Groups", .complexity = 2},
				rfl::req_fields({
					{"sceneItemBlendMode", "New blend mode"},
				})),
			d.proc<GetSceneItemBlendMethodProc>(
				{.description = "Gets the blend method of a scene item.\n\nBlend methods:\n\n- `OBS_BLEND_METHOD_DEFAULT`\n- `OBS_BLEND_METHOD_SRGB_OFF`\n\nScenes and Groups", .complexity = 2, .initialVersion = "5.8.0"},
				rfl::resp_fields({
					{"sceneItemBlendMethod", "Current blend method"},
				})),
			d.proc<SetSceneItemBlendMethodProc>(
				{.description = "Sets the blend method of a scene item.\n\nScenes and Groups", .complexity = 2, .initialVersion = "5.8.0"},
				rfl::req_fields({
					{"sceneItemBlendMethod", "New blend method"},
				})));
	}();
};

} // namespace ObsWebSocket::Protocol
