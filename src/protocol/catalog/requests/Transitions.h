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

#include "../../procedures/Transitions.h"
#include "../CatalogMeta.h"

namespace ObsWebSocket::Protocol {

struct TransitionsRequestDocs {
	static constexpr auto entries = []() consteval {
		constexpr auto d = ObsCategoryBuilder("transitions");
		return rfl::doc_section(
			d.proc<GetTransitionKindListProc>(
				{.description = "Gets an array of all available transition kinds.\n\nSimilar to `GetInputKindList`", .complexity = 2},
				rfl::resp_fields({
					{"transitionKinds", "Array of transition kinds"},
				})),
			d.proc<GetSceneTransitionListProc>(
				{.description = "Gets an array of all scene transitions in OBS.", .complexity = 3},
				rfl::resp_fields({
					{"currentSceneTransitionName", "Name of the current scene transition. Can be null"},
					{"currentSceneTransitionUuid", "UUID of the current scene transition. Can be null"},
					{"currentSceneTransitionKind", "Kind of the current scene transition. Can be null"},
					{"transitions", "Array of transitions"},
				})),
			d.proc<GetCurrentSceneTransitionProc>(
				{.description = "Gets information about the current scene transition.", .complexity = 2},
				rfl::resp_fields({
					{"transitionName", "Name of the transition"},
					{"transitionUuid", "UUID of the transition"},
					{"transitionKind", "Kind of the transition"},
					{"transitionFixed", "Whether the transition uses a fixed (unconfigurable) duration"},
					{"transitionDuration", "Configured transition duration in milliseconds. `null` if transition is fixed"},
					{"transitionConfigurable", "Whether the transition supports being configured"},
					{"transitionSettings", "Object of settings for the transition. `null` if transition is not configurable"},
				})),
			d.proc<SetCurrentSceneTransitionProc>(
				{.description = "Sets the current scene transition.\n\nSmall note: While the namespace of scene transitions is generally unique, that uniqueness is not a guarantee as it is with other resources like inputs.", .complexity = 2},
				rfl::req_fields({
					{"transitionName", "Name of the transition to make active"},
				})),
			d.proc<SetCurrentSceneTransitionDurationProc>(
				{.description = "Sets the duration of the current scene transition, if it is not fixed.", .complexity = 2},
				rfl::req_fields({
					{"transitionDuration", "Duration in milliseconds"},
				})),
			d.proc<SetCurrentSceneTransitionSettingsProc>(
				{.description = "Sets the settings of the current scene transition.", .complexity = 3},
				rfl::req_fields({
					{"transitionSettings", "Settings object to apply to the transition. Can be `{}`"},
					{"overlay", "Whether to overlay over the current settings or replace them"},
				}),
				d.req_extras({
					{.wireName = "overlay", .optionalBehavior = "true"},
				})),
			d.proc<GetCurrentSceneTransitionCursorProc>(
				{.description = "Gets the cursor position of the current scene transition.\n\nNote: `transitionCursor` will return 1.0 when the transition is inactive.", .complexity = 2},
				rfl::resp_fields({
					{"transitionCursor", "Cursor position, between 0.0 and 1.0"},
				})),
			d.proc<TriggerStudioModeTransitionProc>({.description = "Triggers the current scene transition. Same functionality as the `Transition` button in studio mode."}),
			d.proc<SetTBarPositionProc>(
				{.description = "Sets the position of the TBar.\n\n**Very important note**: This will be deprecated and replaced in a future version of obs-websocket.", .complexity = 3},
				rfl::req_fields({
					{"position", "New position"},
					{"release", "Whether to release the TBar. Only set `false` if you know that you will be sending another position update"},
				}),
				d.req_extras({
					{.wireName = "release", .optionalBehavior = "`true`"},
				})));
	}();
};

} // namespace ObsWebSocket::Protocol
