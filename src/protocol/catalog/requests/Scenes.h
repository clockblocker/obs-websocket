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

#include "../../procedures/Scenes.h"
#include "../CatalogMeta.h"
#include "../SelectorProse.h"

namespace ObsWebSocket::Protocol {

struct ScenesRequestDocs {
	static constexpr auto entries = []() consteval {
		constexpr auto d = ObsCategoryBuilder("scenes");
		return rfl::doc_section(
			d.proc<GetSceneListProc>(
				{.description = "Gets an array of scenes in OBS.", .complexity = 2},
				rfl::req_fields({
					{"canvasUuid", "UUID of the canvas the scenes are in"},
				}),
				rfl::resp_fields({
					{"currentProgramSceneName", "Current program scene name. Can be `null` if non-main canvas or internal state desync"},
					{"currentProgramSceneUuid", "Current program scene UUID. Can be `null` if non-main canvas or internal state desync"},
					{"currentPreviewSceneName", "Current preview scene name. `null` if not in studio mode or non-main canvas"},
					{"currentPreviewSceneUuid", "Current preview scene UUID. `null` if not in studio mode or non-main canvas"},
					{"scenes", "Array of scenes"},
				})),
			d.proc<GetGroupListProc>(
				{.description = "Gets an array of all groups in OBS.\n\nGroups in OBS are actually scenes, but renamed and modified. In obs-websocket, we treat them as scenes where we can.", .complexity = 2},
				rfl::req_fields({
					{"canvasUuid", "UUID of the canvas the groups are in"},
				}),
				rfl::resp_fields({
					{"groups", "Array of group names"},
				}),
				d.req_extras({
					{.wireName = "canvasUuid", .hiddenFromCatalog = true},
				})),
			d.proc<GetCurrentProgramSceneProc>(
				{.description = "Gets the current program scene.\n\nNote 1: This request is slated to have the `currentProgram`-prefixed fields removed from in an upcoming RPC version.\n\nNote 2: Canvases do not have any concept of a program or preview scene, so this request does not support canvases."},
				rfl::resp_fields({
					{"sceneName", "Current program scene name"},
					{"sceneUuid", "Current program scene UUID"},
					{"currentProgramSceneName", "Current program scene name (Deprecated)"},
					{"currentProgramSceneUuid", "Current program scene UUID (Deprecated)"},
				})),
			d.proc<SetCurrentProgramSceneProc>(
				{.description = "Sets the current program scene."},
				rfl::req_overrides({
					{"sceneName", "Scene name to set as the current program scene"},
					{"sceneUuid", "Scene UUID to set as the current program scene"},
				}),
				rfl::hidden_req_fields({"canvasUuid"})),
			d.proc<GetCurrentPreviewSceneProc>(
				{.description = "Gets the current preview scene.\n\nOnly available when studio mode is enabled.\n\nNote: This request is slated to have the `currentPreview`-prefixed fields removed from in an upcoming RPC version."},
				rfl::resp_fields({
					{"sceneName", "Current preview scene name"},
					{"sceneUuid", "Current preview scene UUID"},
					{"currentPreviewSceneName", "Current preview scene name"},
					{"currentPreviewSceneUuid", "Current preview scene UUID"},
				})),
			d.proc<SetCurrentPreviewSceneProc>(
				{.description = "Sets the current preview scene.\n\nOnly available when studio mode is enabled."},
				rfl::req_overrides({
					{"sceneName", "Scene name to set as the current preview scene"},
					{"sceneUuid", "Scene UUID to set as the current preview scene"},
				}),
				rfl::hidden_req_fields({"canvasUuid"})),
			d.proc<CreateSceneProc>(
				{.description = "Creates a new scene in OBS.", .complexity = 2},
				rfl::req_fields({
					{"canvasUuid", "UUID of the canvas to create the new scene in. Leave default to assume main canvas"},
					{"sceneName", "Name for the new scene"},
				}),
				rfl::resp_fields({
					{"sceneUuid", "UUID of the created scene"},
				})),
			d.proc<RemoveSceneProc>(
				{.description = "Removes a scene from OBS.", .complexity = 2},
				rfl::req_overrides({
					{"sceneName", "Name of the scene to remove"},
					{"sceneUuid", "UUID of the scene to remove"},
				})),
			d.proc<SetSceneNameProc>(
				{.description = "Sets the name of a scene (rename).", .complexity = 2},
				rfl::req_fields({
					{"sceneName", "Name of the scene to be renamed"},
					{"sceneUuid", "UUID of the scene to be renamed"},
					{"newSceneName", "New name for the scene"},
				})),
			d.proc<GetSceneSceneTransitionOverrideProc>(
				{.description = "Gets the scene transition overridden for a scene.\n\nNote: A transition UUID response field is not currently able to be implemented as of 2024-1-18.", .complexity = 2},
				rfl::resp_fields({
					{"transitionName", "Name of the overridden scene transition, else `null`"},
					{"transitionDuration", "Duration of the overridden scene transition, else `null`"},
				})),
			d.proc<SetSceneSceneTransitionOverrideProc>(
				{.description = "Sets the scene transition overridden for a scene.", .complexity = 2},
				rfl::req_fields({
					{"transitionName", "Name of the scene transition to use as override. Specify `null` to remove"},
					{"transitionDuration", "Duration to use for any overridden transition. Specify `null` to remove"},
				}),
				d.req_extras({
					{.wireName = "transitionName", .optionalBehavior = "Unchanged"},
					{.wireName = "transitionDuration", .optionalBehavior = "Unchanged"},
				})));
	}();
};

} // namespace ObsWebSocket::Protocol
