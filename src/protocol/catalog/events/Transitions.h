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

struct TransitionsEventDocs {
	static constexpr auto entries = []() consteval {
		constexpr auto d = ObsCategoryBuilder("transitions");
		return rfl::doc_section(
			d.proc<CurrentSceneTransitionChangedEvent>(
				{.description = "The current scene transition has changed.", .complexity = 2},
				rfl::data_fields({
					{"transitionName", "Name of the new transition"},
					{"transitionUuid", "UUID of the new transition"},
				})),
			d.proc<CurrentSceneTransitionDurationChangedEvent>(
				{.description = "The current scene transition duration has changed.", .complexity = 2},
				rfl::data_fields({
					{"transitionDuration", "Transition duration in milliseconds"},
				})),
			d.proc<SceneTransitionStartedEvent>(
				{.description = "A scene transition has started.", .complexity = 2},
				rfl::data_fields({
					{"transitionName", "Scene transition name"},
					{"transitionUuid", "Scene transition UUID"},
				})),
			d.proc<SceneTransitionEndedEvent>(
				{.description = "A scene transition has completed fully.\n\nNote: Does not appear to trigger when the transition is interrupted by the user.", .complexity = 2},
				rfl::data_fields({
					{"transitionName", "Scene transition name"},
					{"transitionUuid", "Scene transition UUID"},
				})),
			d.proc<SceneTransitionVideoEndedEvent>(
				{.description = "A scene transition's video has completed fully.\n\nUseful for stinger transitions to tell when the video *actually* ends.\n`SceneTransitionEnded` only signifies the cut point, not the completion of transition playback.\n\nNote: Appears to be called by every transition, regardless of relevance.", .complexity = 2},
				rfl::data_fields({
					{"transitionName", "Scene transition name"},
					{"transitionUuid", "Scene transition UUID"},
				})));
	}();
};

} // namespace ObsWebSocket::Protocol
