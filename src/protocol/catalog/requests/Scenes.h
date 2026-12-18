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

#include "../../procedures/Scenes.h"
#include "../CatalogMeta.h"
#include "../SelectorProse.h"

namespace ObsWebSocket::Protocol {

consteval auto DescribeFields(DocFor<GetSceneListRequest>)
{
	return rfl::doc({
		{.name = "canvasUuid", .description = "UUID of the canvas the scenes are in"},
	});
}

consteval auto DescribeFields(DocFor<GetSceneListResponse>)
{
	return rfl::doc({
		{.name = "currentProgramSceneName", .description = "Current program scene name. Can be `null` if non-main canvas or internal state desync"},
		{.name = "currentProgramSceneUuid", .description = "Current program scene UUID. Can be `null` if non-main canvas or internal state desync"},
		{.name = "currentPreviewSceneName", .description = "Current preview scene name. `null` if not in studio mode or non-main canvas"},
		{.name = "currentPreviewSceneUuid", .description = "Current preview scene UUID. `null` if not in studio mode or non-main canvas"},
		{.name = "scenes", .description = "Array of scenes"},
	});
}

consteval auto DescribeFields(DocFor<GetGroupListRequest>)
{
	return rfl::doc({
		{.name = "canvasUuid", .description = "UUID of the canvas the groups are in"},
	});
}

consteval auto DescribeFields(DocFor<GetGroupListResponse>)
{
	return rfl::doc({
		{.name = "groups", .description = "Array of group names"},
	});
}

consteval auto DescribeFields(DocFor<GetCurrentProgramSceneResponse>)
{
	return rfl::doc({
		{.name = "sceneName", .description = "Current program scene name"},
		{.name = "sceneUuid", .description = "Current program scene UUID"},
		{.name = "currentProgramSceneName", .description = "Current program scene name (Deprecated)"},
		{.name = "currentProgramSceneUuid", .description = "Current program scene UUID (Deprecated)"},
	});
}

consteval auto DescribeFields(DocFor<GetCurrentPreviewSceneResponse>)
{
	return rfl::doc({
		{.name = "sceneName", .description = "Current preview scene name"},
		{.name = "sceneUuid", .description = "Current preview scene UUID"},
		{.name = "currentPreviewSceneName", .description = "Current preview scene name"},
		{.name = "currentPreviewSceneUuid", .description = "Current preview scene UUID"},
	});
}

consteval auto DescribeFields(DocFor<CreateSceneRequest>)
{
	return rfl::doc({
		{.name = "canvasUuid", .description = "UUID of the canvas to create the new scene in. Leave default to assume main canvas"},
		{.name = "sceneName", .description = "Name for the new scene"},
	});
}

consteval auto DescribeFields(DocFor<CreateSceneResponse>)
{
	return rfl::doc({
		{.name = "sceneUuid", .description = "UUID of the created scene"},
	});
}

consteval auto DescribeFields(DocFor<SetSceneNameRequest>)
{
	return rfl::doc({
		{.name = "sceneName", .description = "Name of the scene to be renamed"},
		{.name = "sceneUuid", .description = "UUID of the scene to be renamed"},
		{.name = "newSceneName", .description = "New name for the scene"},
	});
}

consteval auto DescribeFields(DocFor<GetSceneSceneTransitionOverrideResponse>)
{
	return rfl::doc({
		{.name = "transitionName", .description = "Name of the overridden scene transition, else `null`"},
		{.name = "transitionDuration", .description = "Duration of the overridden scene transition, else `null`"},
	});
}

consteval auto DescribeFields(DocFor<SetSceneSceneTransitionOverrideRequest>)
{
	return rfl::doc({
		{.name = "transitionName", .description = "Name of the scene transition to use as override. Specify `null` to remove"},
		{.name = "transitionDuration", .description = "Duration to use for any overridden transition. Specify `null` to remove"},
	});
}

template <>
struct RequestFieldDocOverrides<SetCurrentProgramSceneProc> {
	static constexpr std::array<rfl::FieldDoc, 2> fields = {{
		{.name = "sceneName", .description = "Scene name to set as the current program scene"},
		{.name = "sceneUuid", .description = "Scene UUID to set as the current program scene"},
	}};
};

template <>
struct RequestHiddenFields<SetCurrentProgramSceneProc> {
	static constexpr std::array<std::string_view, 1> fields = {{"canvasUuid"}};
};

template <>
struct RequestFieldDocOverrides<SetCurrentPreviewSceneProc> {
	static constexpr std::array<rfl::FieldDoc, 2> fields = {{
		{.name = "sceneName", .description = "Scene name to set as the current preview scene"},
		{.name = "sceneUuid", .description = "Scene UUID to set as the current preview scene"},
	}};
};

template <>
struct RequestHiddenFields<SetCurrentPreviewSceneProc> {
	static constexpr std::array<std::string_view, 1> fields = {{"canvasUuid"}};
};

template <>
struct RequestFieldDocOverrides<RemoveSceneProc> {
	static constexpr std::array<rfl::FieldDoc, 2> fields = {{
		{.name = "sceneName", .description = "Name of the scene to remove"},
		{.name = "sceneUuid", .description = "UUID of the scene to remove"},
	}};
};

template <>
struct FieldCatalogExtras<GetGroupListRequest> {
	static constexpr std::array<FieldCatalogExtra, 1> entries = {{
		{.wireName = "canvasUuid", .hiddenFromCatalog = true},
	}};
};

template <>
struct FieldCatalogExtras<SetSceneSceneTransitionOverrideRequest> {
	static constexpr std::array<FieldCatalogExtra, 2> entries = {{
		{.wireName = "transitionName", .optionalBehavior = "Unchanged"},
		{.wireName = "transitionDuration", .optionalBehavior = "Unchanged"},
	}};
};

consteval ContractDoc Describe(DocFor<GetSceneListProc>)
{
	return {.description = "Gets an array of scenes in OBS.",
		.category = "scenes", .complexity = 2};
}

consteval ContractDoc Describe(DocFor<GetGroupListProc>)
{
	return {.description = "Gets an array of all groups in OBS.\n\nGroups in OBS are actually scenes, but renamed and modified. In obs-websocket, we treat them as scenes where we can.",
		.category = "scenes", .complexity = 2};
}

consteval ContractDoc Describe(DocFor<GetCurrentProgramSceneProc>)
{
	return {.description = "Gets the current program scene.\n\nNote 1: This request is slated to have the `currentProgram`-prefixed fields removed from in an upcoming RPC version.\n\nNote 2: Canvases do not have any concept of a program or preview scene, so this request does not support canvases.",
		.category = "scenes"};
}

consteval ContractDoc Describe(DocFor<SetCurrentProgramSceneProc>)
{
	return {.description = "Sets the current program scene.",
		.category = "scenes"};
}

consteval ContractDoc Describe(DocFor<GetCurrentPreviewSceneProc>)
{
	return {.description = "Gets the current preview scene.\n\nOnly available when studio mode is enabled.\n\nNote: This request is slated to have the `currentPreview`-prefixed fields removed from in an upcoming RPC version.",
		.category = "scenes"};
}

consteval ContractDoc Describe(DocFor<SetCurrentPreviewSceneProc>)
{
	return {.description = "Sets the current preview scene.\n\nOnly available when studio mode is enabled.",
		.category = "scenes"};
}

consteval ContractDoc Describe(DocFor<CreateSceneProc>)
{
	return {.description = "Creates a new scene in OBS.",
		.category = "scenes", .complexity = 2};
}

consteval ContractDoc Describe(DocFor<RemoveSceneProc>)
{
	return {.description = "Removes a scene from OBS.",
		.category = "scenes", .complexity = 2};
}

consteval ContractDoc Describe(DocFor<SetSceneNameProc>)
{
	return {.description = "Sets the name of a scene (rename).",
		.category = "scenes", .complexity = 2};
}

consteval ContractDoc Describe(DocFor<GetSceneSceneTransitionOverrideProc>)
{
	return {.description = "Gets the scene transition overridden for a scene.\n\nNote: A transition UUID response field is not currently able to be implemented as of 2024-1-18.",
		.category = "scenes", .complexity = 2};
}

consteval ContractDoc Describe(DocFor<SetSceneSceneTransitionOverrideProc>)
{
	return {.description = "Sets the scene transition overridden for a scene.",
		.category = "scenes", .complexity = 2};
}

} // namespace ObsWebSocket::Protocol
