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
#include <cstdint>
#include <optional>
#include <string>
#include <vector>

#include "../CommonTypes.h"
#include "../ContractMeta.h"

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

} // namespace ObsWebSocket::Protocol

namespace rfl {

template <>
struct Metadata<ObsWebSocket::Protocol::CurrentSceneCollectionChangingEventData> {
	static constexpr std::array<FieldMeta, 1> fields = {{
		{.name = "sceneCollectionName", .description = "Name of the current scene collection"},
	}};
};

template <>
struct Metadata<ObsWebSocket::Protocol::CurrentSceneCollectionChangedEventData> {
	static constexpr std::array<FieldMeta, 1> fields = {{
		{.name = "sceneCollectionName", .description = "Name of the new scene collection"},
	}};
};

template <>
struct Metadata<ObsWebSocket::Protocol::SceneCollectionListChangedEventData> {
	static constexpr std::array<FieldMeta, 1> fields = {{
		{.name = "sceneCollections", .description = "Updated list of scene collections"},
	}};
};

template <>
struct Metadata<ObsWebSocket::Protocol::CurrentProfileChangingEventData> {
	static constexpr std::array<FieldMeta, 1> fields = {{
		{.name = "profileName", .description = "Name of the current profile"},
	}};
};

template <>
struct Metadata<ObsWebSocket::Protocol::CurrentProfileChangedEventData> {
	static constexpr std::array<FieldMeta, 1> fields = {{
		{.name = "profileName", .description = "Name of the new profile"},
	}};
};

template <>
struct Metadata<ObsWebSocket::Protocol::ProfileListChangedEventData> {
	static constexpr std::array<FieldMeta, 1> fields = {{
		{.name = "profiles", .description = "Updated list of profiles"},
	}};
};

template <> struct SchemaName<ObsWebSocket::Protocol::CurrentSceneCollectionChangingEventData> { static constexpr std::string_view value = "CurrentSceneCollectionChangingEventData"; };
template <> struct SchemaName<ObsWebSocket::Protocol::CurrentSceneCollectionChangedEventData> { static constexpr std::string_view value = "CurrentSceneCollectionChangedEventData"; };
template <> struct SchemaName<ObsWebSocket::Protocol::SceneCollectionListChangedEventData> { static constexpr std::string_view value = "SceneCollectionListChangedEventData"; };
template <> struct SchemaName<ObsWebSocket::Protocol::CurrentProfileChangingEventData> { static constexpr std::string_view value = "CurrentProfileChangingEventData"; };
template <> struct SchemaName<ObsWebSocket::Protocol::CurrentProfileChangedEventData> { static constexpr std::string_view value = "CurrentProfileChangedEventData"; };
template <> struct SchemaName<ObsWebSocket::Protocol::ProfileListChangedEventData> { static constexpr std::string_view value = "ProfileListChangedEventData"; };

} // namespace rfl

namespace ObsWebSocket::Protocol {

using CurrentSceneCollectionChangingEvent = EventProcedure<"CurrentSceneCollectionChanging", CurrentSceneCollectionChangingEventData>;
template <>
struct EventContract<CurrentSceneCollectionChangingEvent> {
	static constexpr EventContractMeta meta{
		.eventType = "CurrentSceneCollectionChanging",
		.description = "The current scene collection has begun changing.\n\nNote: We recommend using this event to trigger a pause of all polling requests, as performing any requests during a\nscene collection change is considered undefined behavior and can cause crashes!",
		.subscription = EventSubscription::Config,
		.eventSubscriptionName = "Config",
		.category = "config",
		.complexity = 1,
		.initialVersion = "5.0.0",
		.rpcVersion = -1,
	};
};

using CurrentSceneCollectionChangedEvent = EventProcedure<"CurrentSceneCollectionChanged", CurrentSceneCollectionChangedEventData>;
template <>
struct EventContract<CurrentSceneCollectionChangedEvent> {
	static constexpr EventContractMeta meta{
		.eventType = "CurrentSceneCollectionChanged",
		.description = "The current scene collection has changed.\n\nNote: If polling has been paused during `CurrentSceneCollectionChanging`, this is the que to restart polling.",
		.subscription = EventSubscription::Config,
		.eventSubscriptionName = "Config",
		.category = "config",
		.complexity = 1,
		.initialVersion = "5.0.0",
		.rpcVersion = -1,
	};
};

using SceneCollectionListChangedEvent = EventProcedure<"SceneCollectionListChanged", SceneCollectionListChangedEventData>;
template <>
struct EventContract<SceneCollectionListChangedEvent> {
	static constexpr EventContractMeta meta{
		.eventType = "SceneCollectionListChanged",
		.description = "The scene collection list has changed.",
		.subscription = EventSubscription::Config,
		.eventSubscriptionName = "Config",
		.category = "config",
		.complexity = 1,
		.initialVersion = "5.0.0",
		.rpcVersion = -1,
	};
};

using CurrentProfileChangingEvent = EventProcedure<"CurrentProfileChanging", CurrentProfileChangingEventData>;
template <>
struct EventContract<CurrentProfileChangingEvent> {
	static constexpr EventContractMeta meta{
		.eventType = "CurrentProfileChanging",
		.description = "The current profile has begun changing.",
		.subscription = EventSubscription::Config,
		.eventSubscriptionName = "Config",
		.category = "config",
		.complexity = 1,
		.initialVersion = "5.0.0",
		.rpcVersion = -1,
	};
};

using CurrentProfileChangedEvent = EventProcedure<"CurrentProfileChanged", CurrentProfileChangedEventData>;
template <>
struct EventContract<CurrentProfileChangedEvent> {
	static constexpr EventContractMeta meta{
		.eventType = "CurrentProfileChanged",
		.description = "The current profile has changed.",
		.subscription = EventSubscription::Config,
		.eventSubscriptionName = "Config",
		.category = "config",
		.complexity = 1,
		.initialVersion = "5.0.0",
		.rpcVersion = -1,
	};
};

using ProfileListChangedEvent = EventProcedure<"ProfileListChanged", ProfileListChangedEventData>;
template <>
struct EventContract<ProfileListChangedEvent> {
	static constexpr EventContractMeta meta{
		.eventType = "ProfileListChanged",
		.description = "The profile list has changed.",
		.subscription = EventSubscription::Config,
		.eventSubscriptionName = "Config",
		.category = "config",
		.complexity = 1,
		.initialVersion = "5.0.0",
		.rpcVersion = -1,
	};
};

} // namespace ObsWebSocket::Protocol
