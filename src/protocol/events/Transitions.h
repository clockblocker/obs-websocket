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

using CurrentSceneTransitionChangedEvent = EventProcedure<"CurrentSceneTransitionChanged", CurrentSceneTransitionChangedEventData, EventSubscription::Transitions>;

using CurrentSceneTransitionDurationChangedEvent = EventProcedure<"CurrentSceneTransitionDurationChanged", CurrentSceneTransitionDurationChangedEventData, EventSubscription::Transitions>;

using SceneTransitionStartedEvent = EventProcedure<"SceneTransitionStarted", SceneTransitionStartedEventData, EventSubscription::Transitions>;

using SceneTransitionEndedEvent = EventProcedure<"SceneTransitionEnded", SceneTransitionEndedEventData, EventSubscription::Transitions>;

using SceneTransitionVideoEndedEvent = EventProcedure<"SceneTransitionVideoEnded", SceneTransitionVideoEndedEventData, EventSubscription::Transitions>;

} // namespace ObsWebSocket::Protocol
