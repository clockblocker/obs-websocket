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

#include "../../events/Config.h"
#include "../CatalogMeta.h"

namespace ObsWebSocket::Protocol {

consteval auto DescribeFields(DocFor<CurrentSceneCollectionChangingEventData>)
{
	return rfl::doc({
		{.name = "sceneCollectionName", .description = "Name of the current scene collection"},
	});
}

consteval auto DescribeFields(DocFor<CurrentSceneCollectionChangedEventData>)
{
	return rfl::doc({
		{.name = "sceneCollectionName", .description = "Name of the new scene collection"},
	});
}

consteval auto DescribeFields(DocFor<SceneCollectionListChangedEventData>)
{
	return rfl::doc({
		{.name = "sceneCollections", .description = "Updated list of scene collections"},
	});
}

consteval auto DescribeFields(DocFor<CurrentProfileChangingEventData>)
{
	return rfl::doc({
		{.name = "profileName", .description = "Name of the current profile"},
	});
}

consteval auto DescribeFields(DocFor<CurrentProfileChangedEventData>)
{
	return rfl::doc({
		{.name = "profileName", .description = "Name of the new profile"},
	});
}

consteval auto DescribeFields(DocFor<ProfileListChangedEventData>)
{
	return rfl::doc({
		{.name = "profiles", .description = "Updated list of profiles"},
	});
}

consteval ContractDoc Describe(DocFor<CurrentSceneCollectionChangingEvent>)
{
	return {.description = "The current scene collection has begun changing.\n\nNote: We recommend using this event to trigger a pause of all polling requests, as performing any requests during a\nscene collection change is considered undefined behavior and can cause crashes!",
		.category = "config"};
}

consteval ContractDoc Describe(DocFor<CurrentSceneCollectionChangedEvent>)
{
	return {.description = "The current scene collection has changed.\n\nNote: If polling has been paused during `CurrentSceneCollectionChanging`, this is the que to restart polling.",
		.category = "config"};
}

consteval ContractDoc Describe(DocFor<SceneCollectionListChangedEvent>)
{
	return {.description = "The scene collection list has changed.",
		.category = "config"};
}

consteval ContractDoc Describe(DocFor<CurrentProfileChangingEvent>)
{
	return {.description = "The current profile has begun changing.",
		.category = "config"};
}

consteval ContractDoc Describe(DocFor<CurrentProfileChangedEvent>)
{
	return {.description = "The current profile has changed.",
		.category = "config"};
}

consteval ContractDoc Describe(DocFor<ProfileListChangedEvent>)
{
	return {.description = "The profile list has changed.",
		.category = "config"};
}

} // namespace ObsWebSocket::Protocol
