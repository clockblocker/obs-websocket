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

#include "../../procedures/Transitions.h"
#include "../CatalogMeta.h"

namespace ObsWebSocket::Protocol {

consteval auto DescribeFields(DocFor<GetTransitionKindListResponse>)
{
	return rfl::doc({
		{.name = "transitionKinds", .description = "Array of transition kinds"},
	});
}

consteval auto DescribeFields(DocFor<GetSceneTransitionListResponse>)
{
	return rfl::doc({
		{.name = "currentSceneTransitionName", .description = "Name of the current scene transition. Can be null"},
		{.name = "currentSceneTransitionUuid", .description = "UUID of the current scene transition. Can be null"},
		{.name = "currentSceneTransitionKind", .description = "Kind of the current scene transition. Can be null"},
		{.name = "transitions", .description = "Array of transitions"},
	});
}

consteval auto DescribeFields(DocFor<GetCurrentSceneTransitionResponse>)
{
	return rfl::doc({
		{.name = "transitionName", .description = "Name of the transition"},
		{.name = "transitionUuid", .description = "UUID of the transition"},
		{.name = "transitionKind", .description = "Kind of the transition"},
		{.name = "transitionFixed", .description = "Whether the transition uses a fixed (unconfigurable) duration"},
		{.name = "transitionDuration", .description = "Configured transition duration in milliseconds. `null` if transition is fixed"},
		{.name = "transitionConfigurable", .description = "Whether the transition supports being configured"},
		{.name = "transitionSettings", .description = "Object of settings for the transition. `null` if transition is not configurable"},
	});
}

consteval auto DescribeFields(DocFor<SetCurrentSceneTransitionRequest>)
{
	return rfl::doc({
		{.name = "transitionName", .description = "Name of the transition to make active"},
	});
}

consteval auto DescribeFields(DocFor<SetCurrentSceneTransitionDurationRequest>)
{
	return rfl::doc({
		{.name = "transitionDuration", .description = "Duration in milliseconds"},
	});
}

consteval auto DescribeFields(DocFor<SetCurrentSceneTransitionSettingsRequest>)
{
	return rfl::doc({
		{.name = "transitionSettings", .description = "Settings object to apply to the transition. Can be `{}`"},
		{.name = "overlay", .description = "Whether to overlay over the current settings or replace them"},
	});
}

consteval auto DescribeFields(DocFor<GetCurrentSceneTransitionCursorResponse>)
{
	return rfl::doc({
		{.name = "transitionCursor", .description = "Cursor position, between 0.0 and 1.0"},
	});
}

consteval auto DescribeFields(DocFor<SetTBarPositionRequest>)
{
	return rfl::doc({
		{.name = "position", .description = "New position"},
		{.name = "release", .description = "Whether to release the TBar. Only set `false` if you know that you will be sending another position update"},
	});
}

template <>
struct FieldCatalogExtras<SetCurrentSceneTransitionSettingsRequest> {
	static constexpr std::array<FieldCatalogExtra, 1> entries = {{
		{.wireName = "overlay", .optionalBehavior = "true"},
	}};
};

template <>
struct FieldCatalogExtras<SetTBarPositionRequest> {
	static constexpr std::array<FieldCatalogExtra, 1> entries = {{
		{.wireName = "release", .optionalBehavior = "`true`"},
	}};
};

consteval ContractDoc Describe(DocFor<GetTransitionKindListProc>)
{
	return {.description = "Gets an array of all available transition kinds.\n\nSimilar to `GetInputKindList`",
		.category = "transitions", .complexity = 2};
}

consteval ContractDoc Describe(DocFor<GetSceneTransitionListProc>)
{
	return {.description = "Gets an array of all scene transitions in OBS.",
		.category = "transitions", .complexity = 3};
}

consteval ContractDoc Describe(DocFor<GetCurrentSceneTransitionProc>)
{
	return {.description = "Gets information about the current scene transition.",
		.category = "transitions", .complexity = 2};
}

consteval ContractDoc Describe(DocFor<SetCurrentSceneTransitionProc>)
{
	return {.description = "Sets the current scene transition.\n\nSmall note: While the namespace of scene transitions is generally unique, that uniqueness is not a guarantee as it is with other resources like inputs.",
		.category = "transitions", .complexity = 2};
}

consteval ContractDoc Describe(DocFor<SetCurrentSceneTransitionDurationProc>)
{
	return {.description = "Sets the duration of the current scene transition, if it is not fixed.",
		.category = "transitions", .complexity = 2};
}

consteval ContractDoc Describe(DocFor<SetCurrentSceneTransitionSettingsProc>)
{
	return {.description = "Sets the settings of the current scene transition.",
		.category = "transitions", .complexity = 3};
}

consteval ContractDoc Describe(DocFor<GetCurrentSceneTransitionCursorProc>)
{
	return {.description = "Gets the cursor position of the current scene transition.\n\nNote: `transitionCursor` will return 1.0 when the transition is inactive.",
		.category = "transitions", .complexity = 2};
}

consteval ContractDoc Describe(DocFor<TriggerStudioModeTransitionProc>)
{
	return {.description = "Triggers the current scene transition. Same functionality as the `Transition` button in studio mode.",
		.category = "transitions"};
}

consteval ContractDoc Describe(DocFor<SetTBarPositionProc>)
{
	return {.description = "Sets the position of the TBar.\n\n**Very important note**: This will be deprecated and replaced in a future version of obs-websocket.",
		.category = "transitions", .complexity = 3};
}

} // namespace ObsWebSocket::Protocol
