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

#include <cstdint>
#include <string>

#include "../EventRuntime.h"

namespace ObsWebSocket::Protocol {

struct CurrentSceneTransitionChangedEventData {
	std::string transitionName;
	std::string transitionUuid;
};

struct CurrentSceneTransitionDurationChangedEventData {
	int64_t transitionDuration = 0;
};

struct SceneTransitionStartedEventData {
	std::string transitionName;
	std::string transitionUuid;
};

struct SceneTransitionEndedEventData {
	std::string transitionName;
	std::string transitionUuid;
};

struct SceneTransitionVideoEndedEventData {
	std::string transitionName;
	std::string transitionUuid;
};

using CurrentSceneTransitionChangedEvent = EventProcedure<"CurrentSceneTransitionChanged", CurrentSceneTransitionChangedEventData>;
template <>
struct EventRuntimeInfo<CurrentSceneTransitionChangedEvent> {
	static constexpr EventRuntimeMeta meta{
		.eventType = "CurrentSceneTransitionChanged",
		.subscription = EventSubscription::Transitions,
	};
};

using CurrentSceneTransitionDurationChangedEvent = EventProcedure<"CurrentSceneTransitionDurationChanged", CurrentSceneTransitionDurationChangedEventData>;
template <>
struct EventRuntimeInfo<CurrentSceneTransitionDurationChangedEvent> {
	static constexpr EventRuntimeMeta meta{
		.eventType = "CurrentSceneTransitionDurationChanged",
		.subscription = EventSubscription::Transitions,
	};
};

using SceneTransitionStartedEvent = EventProcedure<"SceneTransitionStarted", SceneTransitionStartedEventData>;
template <>
struct EventRuntimeInfo<SceneTransitionStartedEvent> {
	static constexpr EventRuntimeMeta meta{
		.eventType = "SceneTransitionStarted",
		.subscription = EventSubscription::Transitions,
	};
};

using SceneTransitionEndedEvent = EventProcedure<"SceneTransitionEnded", SceneTransitionEndedEventData>;
template <>
struct EventRuntimeInfo<SceneTransitionEndedEvent> {
	static constexpr EventRuntimeMeta meta{
		.eventType = "SceneTransitionEnded",
		.subscription = EventSubscription::Transitions,
	};
};

using SceneTransitionVideoEndedEvent = EventProcedure<"SceneTransitionVideoEnded", SceneTransitionVideoEndedEventData>;
template <>
struct EventRuntimeInfo<SceneTransitionVideoEndedEvent> {
	static constexpr EventRuntimeMeta meta{
		.eventType = "SceneTransitionVideoEnded",
		.subscription = EventSubscription::Transitions,
	};
};

} // namespace ObsWebSocket::Protocol
