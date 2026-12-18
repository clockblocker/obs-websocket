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

using SceneCreatedEvent = EventProcedure<"SceneCreated", SceneCreatedEventData, EventSubscription::Scenes>;

using SceneRemovedEvent = EventProcedure<"SceneRemoved", SceneRemovedEventData, EventSubscription::Scenes>;

using SceneNameChangedEvent = EventProcedure<"SceneNameChanged", SceneNameChangedEventData, EventSubscription::Scenes>;

using CurrentProgramSceneChangedEvent = EventProcedure<"CurrentProgramSceneChanged", CurrentProgramSceneChangedEventData, EventSubscription::Scenes>;

using CurrentPreviewSceneChangedEvent = EventProcedure<"CurrentPreviewSceneChanged", CurrentPreviewSceneChangedEventData, EventSubscription::Scenes>;

using SceneListChangedEvent = EventProcedure<"SceneListChanged", SceneListChangedEventData, EventSubscription::Scenes>;

} // namespace ObsWebSocket::Protocol
