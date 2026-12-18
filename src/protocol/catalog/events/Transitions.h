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

#include "../../events/Transitions.h"
#include "../CatalogMeta.h"

namespace ObsWebSocket::Protocol {

consteval auto DescribeFields(DocFor<CurrentSceneTransitionChangedEventData>)
{
	return rfl::doc({
		{.name = "transitionName", .description = "Name of the new transition"},
		{.name = "transitionUuid", .description = "UUID of the new transition"},
	});
}

consteval auto DescribeFields(DocFor<CurrentSceneTransitionDurationChangedEventData>)
{
	return rfl::doc({
		{.name = "transitionDuration", .description = "Transition duration in milliseconds"},
	});
}

consteval auto DescribeFields(DocFor<SceneTransitionStartedEventData>)
{
	return rfl::doc({
		{.name = "transitionName", .description = "Scene transition name"},
		{.name = "transitionUuid", .description = "Scene transition UUID"},
	});
}

consteval auto DescribeFields(DocFor<SceneTransitionEndedEventData>)
{
	return rfl::doc({
		{.name = "transitionName", .description = "Scene transition name"},
		{.name = "transitionUuid", .description = "Scene transition UUID"},
	});
}

consteval auto DescribeFields(DocFor<SceneTransitionVideoEndedEventData>)
{
	return rfl::doc({
		{.name = "transitionName", .description = "Scene transition name"},
		{.name = "transitionUuid", .description = "Scene transition UUID"},
	});
}

consteval ContractDoc Describe(DocFor<CurrentSceneTransitionChangedEvent>)
{
	return {.description = "The current scene transition has changed.",
		.category = "transitions", .complexity = 2};
}

consteval ContractDoc Describe(DocFor<CurrentSceneTransitionDurationChangedEvent>)
{
	return {.description = "The current scene transition duration has changed.",
		.category = "transitions", .complexity = 2};
}

consteval ContractDoc Describe(DocFor<SceneTransitionStartedEvent>)
{
	return {.description = "A scene transition has started.",
		.category = "transitions", .complexity = 2};
}

consteval ContractDoc Describe(DocFor<SceneTransitionEndedEvent>)
{
	return {.description = "A scene transition has completed fully.\n\nNote: Does not appear to trigger when the transition is interrupted by the user.",
		.category = "transitions", .complexity = 2};
}

consteval ContractDoc Describe(DocFor<SceneTransitionVideoEndedEvent>)
{
	return {.description = "A scene transition's video has completed fully.\n\nUseful for stinger transitions to tell when the video *actually* ends.\n`SceneTransitionEnded` only signifies the cut point, not the completion of transition playback.\n\nNote: Appears to be called by every transition, regardless of relevance.",
		.category = "transitions", .complexity = 2};
}

} // namespace ObsWebSocket::Protocol
