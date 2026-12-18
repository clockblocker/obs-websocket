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

#include "../../procedures/SceneItems.h"
#include "../CatalogMeta.h"
#include "../SelectorProse.h"

namespace ObsWebSocket::Protocol {

consteval auto DescribeFields(DocFor<GetSceneItemListResponse>)
{
	return rfl::doc({
		{.name = "sceneItems", .description = "Array of scene items in the scene"},
	});
}

consteval auto DescribeFields(DocFor<GetGroupSceneItemListResponse>)
{
	return rfl::doc({
		{.name = "sceneItems", .description = "Array of scene items in the group"},
	});
}

consteval auto DescribeFields(DocFor<GetSceneItemIdRequest>)
{
	return rfl::doc({
		{.name = "canvasUuid", .description = "UUID of the canvas the scene or group is in, if using the sceneName field"},
		{.name = "sceneName", .description = "Name of the scene or group to search in"},
		{.name = "sceneUuid", .description = "UUID of the scene or group to search in"},
		{.name = "sourceName", .description = "Name of the source to find"},
		{.name = "searchOffset", .description = "Number of matches to skip during search. >= 0 means first forward. -1 means last (top) item"},
	});
}

consteval auto DescribeFields(DocFor<GetSceneItemIdResponse>)
{
	return rfl::doc({
		{.name = "sceneItemId", .description = "Numeric ID of the scene item"},
	});
}

consteval auto DescribeFields(DocFor<GetSceneItemSourceResponse>)
{
	return rfl::doc({
		{.name = "sourceName", .description = "Name of the source associated with the scene item"},
		{.name = "sourceUuid", .description = "UUID of the source associated with the scene item"},
	});
}

consteval auto DescribeFields(DocFor<CreateSceneItemRequest>)
{
	return rfl::doc({
		{.name = "sceneName", .description = "Name of the scene to create the new item in"},
		{.name = "sceneUuid", .description = "UUID of the scene to create the new item in"},
		{.name = "sourceName", .description = "Name of the source to add to the scene"},
		{.name = "sourceUuid", .description = "UUID of the source to add to the scene"},
		{.name = "sceneItemEnabled", .description = "Enable state to apply to the scene item on creation"},
	});
}

consteval auto DescribeFields(DocFor<CreateSceneItemResponse>)
{
	return rfl::doc({
		{.name = "sceneItemId", .description = "Numeric ID of the scene item"},
	});
}

consteval auto DescribeFields(DocFor<DuplicateSceneItemRequest>)
{
	return rfl::doc({
		{.name = "destinationSceneName", .description = "Name of the scene to create the duplicated item in"},
		{.name = "destinationSceneUuid", .description = "UUID of the scene to create the duplicated item in"},
		{.name = "destinationCanvasUuid", .description = "UUID of the canvas the destination scene is in"},
	});
}

consteval auto DescribeFields(DocFor<DuplicateSceneItemResponse>)
{
	return rfl::doc({
		{.name = "sceneItemId", .description = "Numeric ID of the duplicated scene item"},
	});
}

consteval auto DescribeFields(DocFor<GetSceneItemTransformResponse>)
{
	return rfl::doc({
		{.name = "sceneItemTransform", .description = "Object containing scene item transform info"},
	});
}

consteval auto DescribeFields(DocFor<SetSceneItemTransformRequest>)
{
	return rfl::doc({
		{.name = "sceneItemTransform", .description = "Object containing scene item transform info to update"},
	});
}

consteval auto DescribeFields(DocFor<GetSceneItemEnabledResponse>)
{
	return rfl::doc({
		{.name = "sceneItemEnabled", .description = "Whether the scene item is enabled. `true` for enabled, `false` for disabled"},
	});
}

consteval auto DescribeFields(DocFor<SetSceneItemEnabledRequest>)
{
	return rfl::doc({
		{.name = "sceneItemEnabled", .description = "New enable state of the scene item"},
	});
}

consteval auto DescribeFields(DocFor<GetSceneItemLockedResponse>)
{
	return rfl::doc({
		{.name = "sceneItemLocked", .description = "Whether the scene item is locked. `true` for locked, `false` for unlocked"},
	});
}

consteval auto DescribeFields(DocFor<SetSceneItemLockedRequest>)
{
	return rfl::doc({
		{.name = "sceneItemLocked", .description = "New lock state of the scene item"},
	});
}

consteval auto DescribeFields(DocFor<GetSceneItemIndexResponse>)
{
	return rfl::doc({
		{.name = "sceneItemIndex", .description = "Index position of the scene item"},
	});
}

consteval auto DescribeFields(DocFor<SetSceneItemIndexRequest>)
{
	return rfl::doc({
		{.name = "sceneItemIndex", .description = "New index position of the scene item"},
	});
}

consteval auto DescribeFields(DocFor<GetSceneItemBlendModeResponse>)
{
	return rfl::doc({
		{.name = "sceneItemBlendMode", .description = "Current blend mode"},
	});
}

consteval auto DescribeFields(DocFor<SetSceneItemBlendModeRequest>)
{
	return rfl::doc({
		{.name = "sceneItemBlendMode", .description = "New blend mode"},
	});
}

consteval auto DescribeFields(DocFor<GetSceneItemBlendMethodResponse>)
{
	return rfl::doc({
		{.name = "sceneItemBlendMethod", .description = "Current blend method"},
	});
}

consteval auto DescribeFields(DocFor<SetSceneItemBlendMethodRequest>)
{
	return rfl::doc({
		{.name = "sceneItemBlendMethod", .description = "New blend method"},
	});
}

template <>
struct RequestFieldDocOverrides<GetSceneItemListProc> {
	static constexpr std::array<rfl::FieldDoc, 2> fields = {{
		{.name = "sceneName", .description = "Name of the scene to get the items of"},
		{.name = "sceneUuid", .description = "UUID of the scene to get the items of"},
	}};
};

template <>
struct RequestFieldDocOverrides<GetGroupSceneItemListProc> {
	static constexpr std::array<rfl::FieldDoc, 3> fields = {{
		{.name = "canvasUuid", .description = "UUID of the canvas the group is in, if using the sceneName field"},
		{.name = "sceneName", .description = "Name of the group to get the items of"},
		{.name = "sceneUuid", .description = "UUID of the group to get the items of"},
	}};
};

template <>
struct FieldCatalogExtras<GetSceneItemIdRequest> {
	static constexpr std::array<FieldCatalogExtra, 1> entries = {{
		{.wireName = "searchOffset", .optionalBehavior = "0"},
	}};
};

template <>
struct FieldCatalogExtras<CreateSceneItemRequest> {
	static constexpr std::array<FieldCatalogExtra, 1> entries = {{
		{.wireName = "sceneItemEnabled", .optionalBehavior = "True"},
	}};
};

template <>
struct FieldCatalogExtras<DuplicateSceneItemRequest> {
	static constexpr std::array<FieldCatalogExtra, 3> entries = {{
		{.wireName = "destinationSceneName", .optionalBehavior = "From scene is assumed"},
		{.wireName = "destinationSceneUuid", .optionalBehavior = "From scene is assumed"},
		{.wireName = "destinationCanvasUuid", .hiddenFromCatalog = true},
	}};
};

template <>
struct FieldCatalogExtras<SetSceneItemIndexRequest> {
	static constexpr std::array<FieldCatalogExtra, 1> entries = {{
		{.wireName = "sceneItemIndex", .hasRestrictionsOverride = true, .restrictionsOverride = ">= 0"},
	}};
};

consteval ContractDoc Describe(DocFor<GetSceneItemListProc>)
{
	return {.description = "Gets a list of all scene items in a scene.\n\nScenes only",
		.category = "scene items", .complexity = 3};
}

consteval ContractDoc Describe(DocFor<GetGroupSceneItemListProc>)
{
	return {.description = "Basically GetSceneItemList, but for groups.\n\nUsing groups at all in OBS is discouraged, as they are very broken under the hood. Please use nested scenes instead.\n\nGroups only",
		.category = "scene items", .complexity = 3};
}

consteval ContractDoc Describe(DocFor<GetSceneItemIdProc>)
{
	return {.description = "Searches a scene for a source, and returns its id.\n\nScenes and Groups",
		.category = "scene items", .complexity = 3};
}

consteval ContractDoc Describe(DocFor<GetSceneItemSourceProc>)
{
	return {.description = "Gets the source associated with a scene item.",
		.category = "scene items", .complexity = 3, .initialVersion = "5.4.0"};
}

consteval ContractDoc Describe(DocFor<CreateSceneItemProc>)
{
	return {.description = "Creates a new scene item using a source.\n\nScenes only",
		.category = "scene items", .complexity = 3};
}

consteval ContractDoc Describe(DocFor<RemoveSceneItemProc>)
{
	return {.description = "Removes a scene item from a scene.\n\nScenes only",
		.category = "scene items", .complexity = 3};
}

consteval ContractDoc Describe(DocFor<DuplicateSceneItemProc>)
{
	return {.description = "Duplicates a scene item, copying all transform and crop info.\n\nScenes only",
		.category = "scene items", .complexity = 3};
}

consteval ContractDoc Describe(DocFor<GetSceneItemTransformProc>)
{
	return {.description = "Gets the transform and crop info of a scene item.\n\nScenes and Groups",
		.category = "scene items", .complexity = 3};
}

consteval ContractDoc Describe(DocFor<SetSceneItemTransformProc>)
{
	return {.description = "Sets the transform and crop info of a scene item.",
		.category = "scene items", .complexity = 3};
}

consteval ContractDoc Describe(DocFor<GetSceneItemEnabledProc>)
{
	return {.description = "Gets the enable state of a scene item.\n\nScenes and Groups",
		.category = "scene items", .complexity = 3};
}

consteval ContractDoc Describe(DocFor<SetSceneItemEnabledProc>)
{
	return {.description = "Sets the enable state of a scene item.\n\nScenes and Groups",
		.category = "scene items", .complexity = 3};
}

consteval ContractDoc Describe(DocFor<GetSceneItemLockedProc>)
{
	return {.description = "Gets the lock state of a scene item.\n\nScenes and Groups",
		.category = "scene items", .complexity = 3};
}

consteval ContractDoc Describe(DocFor<SetSceneItemLockedProc>)
{
	return {.description = "Sets the lock state of a scene item.\n\nScenes and Group",
		.category = "scene items", .complexity = 3};
}

consteval ContractDoc Describe(DocFor<GetSceneItemIndexProc>)
{
	return {.description = "Gets the index position of a scene item in a scene.\n\nAn index of 0 is at the bottom of the source list in the UI.\n\nScenes and Groups",
		.category = "scene items", .complexity = 3};
}

consteval ContractDoc Describe(DocFor<SetSceneItemIndexProc>)
{
	return {.description = "Sets the index position of a scene item in a scene.\n\nScenes and Groups",
		.category = "scene items", .complexity = 3};
}

consteval ContractDoc Describe(DocFor<GetSceneItemBlendModeProc>)
{
	return {.description = "Gets the blend mode of a scene item.\n\nBlend modes:\n\n- `OBS_BLEND_NORMAL`\n- `OBS_BLEND_ADDITIVE`\n- `OBS_BLEND_SUBTRACT`\n- `OBS_BLEND_SCREEN`\n- `OBS_BLEND_MULTIPLY`\n- `OBS_BLEND_LIGHTEN`\n- `OBS_BLEND_DARKEN`\n\nScenes and Groups",
		.category = "scene items", .complexity = 2};
}

consteval ContractDoc Describe(DocFor<SetSceneItemBlendModeProc>)
{
	return {.description = "Sets the blend mode of a scene item.\n\nScenes and Groups",
		.category = "scene items", .complexity = 2};
}

consteval ContractDoc Describe(DocFor<GetSceneItemBlendMethodProc>)
{
	return {.description = "Gets the blend method of a scene item.\n\nBlend methods:\n\n- `OBS_BLEND_METHOD_DEFAULT`\n- `OBS_BLEND_METHOD_SRGB_OFF`\n\nScenes and Groups",
		.category = "scene items", .complexity = 2, .initialVersion = "5.8.0"};
}

consteval ContractDoc Describe(DocFor<SetSceneItemBlendMethodProc>)
{
	return {.description = "Sets the blend method of a scene item.\n\nScenes and Groups",
		.category = "scene items", .complexity = 2, .initialVersion = "5.8.0"};
}

} // namespace ObsWebSocket::Protocol
