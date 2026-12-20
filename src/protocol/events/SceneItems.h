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

#include <cstddef>
#include <cstdint>
#include <string>
#include <vector>

#include "../EventRuntime.h"
#include "../types/SceneItems.h"
#include "../types/SceneTransform.h"

namespace ObsWebSocket::Protocol {

struct SceneItemCreatedEventData {
	std::string sceneName;
	std::string sceneUuid;
	std::string sourceName;
	std::string sourceUuid;
	int64_t sceneItemId = 0;
	size_t sceneItemIndex = 0;
};

struct SceneItemRemovedEventData {
	std::string sceneName;
	std::string sceneUuid;
	std::string sourceName;
	std::string sourceUuid;
	int64_t sceneItemId = 0;
};

struct SceneItemListReindexedEventData {
	std::string sceneName;
	std::string sceneUuid;
	std::vector<SceneItemBasic> sceneItems;
};

struct SceneItemEnableStateChangedEventData {
	std::string sceneName;
	std::string sceneUuid;
	int64_t sceneItemId = 0;
	bool sceneItemEnabled = false;
};

struct SceneItemLockStateChangedEventData {
	std::string sceneName;
	std::string sceneUuid;
	int64_t sceneItemId = 0;
	bool sceneItemLocked = false;
};

struct SceneItemSelectedEventData {
	std::string sceneName;
	std::string sceneUuid;
	int64_t sceneItemId = 0;
};

struct SceneItemTransformChangedEventData {
	std::string sceneName;
	std::string sceneUuid;
	int64_t sceneItemId = 0;
	SceneItemTransform sceneItemTransform;
};

using SceneItemCreatedEvent = EventProcedure<"SceneItemCreated", SceneItemCreatedEventData, EventSubscription::SceneItems>;

using SceneItemRemovedEvent = EventProcedure<"SceneItemRemoved", SceneItemRemovedEventData, EventSubscription::SceneItems>;

using SceneItemListReindexedEvent = EventProcedure<"SceneItemListReindexed", SceneItemListReindexedEventData, EventSubscription::SceneItems>;

using SceneItemEnableStateChangedEvent = EventProcedure<"SceneItemEnableStateChanged", SceneItemEnableStateChangedEventData, EventSubscription::SceneItems>;

using SceneItemLockStateChangedEvent = EventProcedure<"SceneItemLockStateChanged", SceneItemLockStateChangedEventData, EventSubscription::SceneItems>;

using SceneItemSelectedEvent = EventProcedure<"SceneItemSelected", SceneItemSelectedEventData, EventSubscription::SceneItems>;

using SceneItemTransformChangedEvent = EventProcedure<"SceneItemTransformChanged", SceneItemTransformChangedEventData, EventSubscription::SceneItemTransformChanged>;

} // namespace ObsWebSocket::Protocol
