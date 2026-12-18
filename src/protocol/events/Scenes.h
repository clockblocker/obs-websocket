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

#include <string>
#include <vector>

#include "../EventRuntime.h"
#include "../types/Scenes.h"

namespace ObsWebSocket::Protocol {

struct SceneCreatedEventData {
	std::string sceneName;
	std::string sceneUuid;
	bool isGroup = false;
};

struct SceneRemovedEventData {
	std::string sceneName;
	std::string sceneUuid;
	bool isGroup = false;
};

struct SceneNameChangedEventData {
	std::string sceneUuid;
	std::string oldSceneName;
	std::string sceneName;
};

struct CurrentProgramSceneChangedEventData {
	std::string sceneName;
	std::string sceneUuid;
};

struct CurrentPreviewSceneChangedEventData {
	std::string sceneName;
	std::string sceneUuid;
};

struct SceneListChangedEventData {
	std::vector<SceneEntry> scenes;
};

using SceneCreatedEvent = EventProcedure<"SceneCreated", SceneCreatedEventData>;
template <>
struct EventRuntimeInfo<SceneCreatedEvent> {
	static constexpr EventRuntimeMeta meta{
		.eventType = "SceneCreated",
		.subscription = EventSubscription::Scenes,
	};
};

using SceneRemovedEvent = EventProcedure<"SceneRemoved", SceneRemovedEventData>;
template <>
struct EventRuntimeInfo<SceneRemovedEvent> {
	static constexpr EventRuntimeMeta meta{
		.eventType = "SceneRemoved",
		.subscription = EventSubscription::Scenes,
	};
};

using SceneNameChangedEvent = EventProcedure<"SceneNameChanged", SceneNameChangedEventData>;
template <>
struct EventRuntimeInfo<SceneNameChangedEvent> {
	static constexpr EventRuntimeMeta meta{
		.eventType = "SceneNameChanged",
		.subscription = EventSubscription::Scenes,
	};
};

using CurrentProgramSceneChangedEvent = EventProcedure<"CurrentProgramSceneChanged", CurrentProgramSceneChangedEventData>;
template <>
struct EventRuntimeInfo<CurrentProgramSceneChangedEvent> {
	static constexpr EventRuntimeMeta meta{
		.eventType = "CurrentProgramSceneChanged",
		.subscription = EventSubscription::Scenes,
	};
};

using CurrentPreviewSceneChangedEvent = EventProcedure<"CurrentPreviewSceneChanged", CurrentPreviewSceneChangedEventData>;
template <>
struct EventRuntimeInfo<CurrentPreviewSceneChangedEvent> {
	static constexpr EventRuntimeMeta meta{
		.eventType = "CurrentPreviewSceneChanged",
		.subscription = EventSubscription::Scenes,
	};
};

using SceneListChangedEvent = EventProcedure<"SceneListChanged", SceneListChangedEventData>;
template <>
struct EventRuntimeInfo<SceneListChangedEvent> {
	static constexpr EventRuntimeMeta meta{
		.eventType = "SceneListChanged",
		.subscription = EventSubscription::Scenes,
	};
};

} // namespace ObsWebSocket::Protocol
