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

consteval auto DescribeFields(DocFor<SceneCreatedEventData>)
{
	return rfl::doc({
		{.name = "sceneName", .description = "Name of the new scene"},
		{.name = "sceneUuid", .description = "UUID of the new scene"},
		{.name = "isGroup", .description = "Whether the new scene is a group"},
	});
}

consteval auto DescribeFields(DocFor<SceneRemovedEventData>)
{
	return rfl::doc({
		{.name = "sceneName", .description = "Name of the removed scene"},
		{.name = "sceneUuid", .description = "UUID of the removed scene"},
		{.name = "isGroup", .description = "Whether the scene was a group"},
	});
}

consteval auto DescribeFields(DocFor<SceneNameChangedEventData>)
{
	return rfl::doc({
		{.name = "sceneUuid", .description = "UUID of the scene"},
		{.name = "oldSceneName", .description = "Old name of the scene"},
		{.name = "sceneName", .description = "New name of the scene"},
	});
}

consteval auto DescribeFields(DocFor<CurrentProgramSceneChangedEventData>)
{
	return rfl::doc({
		{.name = "sceneName", .description = "Name of the scene that was switched to"},
		{.name = "sceneUuid", .description = "UUID of the scene that was switched to"},
	});
}

consteval auto DescribeFields(DocFor<CurrentPreviewSceneChangedEventData>)
{
	return rfl::doc({
		{.name = "sceneName", .description = "Name of the scene that was switched to"},
		{.name = "sceneUuid", .description = "UUID of the scene that was switched to"},
	});
}

consteval auto DescribeFields(DocFor<SceneListChangedEventData>)
{
	return rfl::doc({
		{.name = "scenes", .description = "Updated array of scenes"},
	});
}

consteval ContractDoc Describe(DocFor<SceneCreatedEvent>)
{
	return {.description = "A new scene has been created.",
		.category = "scenes", .complexity = 2};
}

consteval ContractDoc Describe(DocFor<SceneRemovedEvent>)
{
	return {.description = "A scene has been removed.",
		.category = "scenes", .complexity = 2};
}

consteval ContractDoc Describe(DocFor<SceneNameChangedEvent>)
{
	return {.description = "The name of a scene has changed.",
		.category = "scenes", .complexity = 2};
}

consteval ContractDoc Describe(DocFor<CurrentProgramSceneChangedEvent>)
{
	return {.description = "The current program scene has changed.",
		.category = "scenes"};
}

consteval ContractDoc Describe(DocFor<CurrentPreviewSceneChangedEvent>)
{
	return {.description = "The current preview scene has changed.",
		.category = "scenes"};
}

consteval ContractDoc Describe(DocFor<SceneListChangedEvent>)
{
	return {.description = "The list of scenes has changed.\n\nTODO: Make OBS fire this event when scenes are reordered.",
		.category = "scenes", .complexity = 2};
}

} // namespace ObsWebSocket::Protocol
