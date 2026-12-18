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

namespace ObsWebSocket::Protocol {

struct CurrentSceneCollectionChangingEventData {
	std::string sceneCollectionName;
};

struct CurrentSceneCollectionChangedEventData {
	std::string sceneCollectionName;
};

struct SceneCollectionListChangedEventData {
	std::vector<std::string> sceneCollections;
};

struct CurrentProfileChangingEventData {
	std::string profileName;
};

struct CurrentProfileChangedEventData {
	std::string profileName;
};

struct ProfileListChangedEventData {
	std::vector<std::string> profiles;
};

using CurrentSceneCollectionChangingEvent = EventProcedure<"CurrentSceneCollectionChanging", CurrentSceneCollectionChangingEventData>;
template <>
struct EventRuntimeInfo<CurrentSceneCollectionChangingEvent> {
	static constexpr EventRuntimeMeta meta{
		.eventType = "CurrentSceneCollectionChanging",
		.subscription = EventSubscription::Config,
	};
};

using CurrentSceneCollectionChangedEvent = EventProcedure<"CurrentSceneCollectionChanged", CurrentSceneCollectionChangedEventData>;
template <>
struct EventRuntimeInfo<CurrentSceneCollectionChangedEvent> {
	static constexpr EventRuntimeMeta meta{
		.eventType = "CurrentSceneCollectionChanged",
		.subscription = EventSubscription::Config,
	};
};

using SceneCollectionListChangedEvent = EventProcedure<"SceneCollectionListChanged", SceneCollectionListChangedEventData>;
template <>
struct EventRuntimeInfo<SceneCollectionListChangedEvent> {
	static constexpr EventRuntimeMeta meta{
		.eventType = "SceneCollectionListChanged",
		.subscription = EventSubscription::Config,
	};
};

using CurrentProfileChangingEvent = EventProcedure<"CurrentProfileChanging", CurrentProfileChangingEventData>;
template <>
struct EventRuntimeInfo<CurrentProfileChangingEvent> {
	static constexpr EventRuntimeMeta meta{
		.eventType = "CurrentProfileChanging",
		.subscription = EventSubscription::Config,
	};
};

using CurrentProfileChangedEvent = EventProcedure<"CurrentProfileChanged", CurrentProfileChangedEventData>;
template <>
struct EventRuntimeInfo<CurrentProfileChangedEvent> {
	static constexpr EventRuntimeMeta meta{
		.eventType = "CurrentProfileChanged",
		.subscription = EventSubscription::Config,
	};
};

using ProfileListChangedEvent = EventProcedure<"ProfileListChanged", ProfileListChangedEventData>;
template <>
struct EventRuntimeInfo<ProfileListChangedEvent> {
	static constexpr EventRuntimeMeta meta{
		.eventType = "ProfileListChanged",
		.subscription = EventSubscription::Config,
	};
};

} // namespace ObsWebSocket::Protocol
