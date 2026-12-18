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
#include <string_view>

#include <rfl/SchemaName.hpp>

#include "../../events/Config.h"
#include "../CatalogMeta.h"

namespace rfl {

template <>
struct Documentation<ObsWebSocket::Protocol::CurrentSceneCollectionChangingEventData, ObsWebSocket::Protocol::ObsCatalog> {
	static constexpr std::array<FieldDoc, 1> fields = {{
		{.name = "sceneCollectionName", .description = "Name of the current scene collection"},
	}};
};

template <>
struct Documentation<ObsWebSocket::Protocol::CurrentSceneCollectionChangedEventData, ObsWebSocket::Protocol::ObsCatalog> {
	static constexpr std::array<FieldDoc, 1> fields = {{
		{.name = "sceneCollectionName", .description = "Name of the new scene collection"},
	}};
};

template <>
struct Documentation<ObsWebSocket::Protocol::SceneCollectionListChangedEventData, ObsWebSocket::Protocol::ObsCatalog> {
	static constexpr std::array<FieldDoc, 1> fields = {{
		{.name = "sceneCollections", .description = "Updated list of scene collections"},
	}};
};

template <>
struct Documentation<ObsWebSocket::Protocol::CurrentProfileChangingEventData, ObsWebSocket::Protocol::ObsCatalog> {
	static constexpr std::array<FieldDoc, 1> fields = {{
		{.name = "profileName", .description = "Name of the current profile"},
	}};
};

template <>
struct Documentation<ObsWebSocket::Protocol::CurrentProfileChangedEventData, ObsWebSocket::Protocol::ObsCatalog> {
	static constexpr std::array<FieldDoc, 1> fields = {{
		{.name = "profileName", .description = "Name of the new profile"},
	}};
};

template <>
struct Documentation<ObsWebSocket::Protocol::ProfileListChangedEventData, ObsWebSocket::Protocol::ObsCatalog> {
	static constexpr std::array<FieldDoc, 1> fields = {{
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

template <>
struct EventContract<CurrentSceneCollectionChangingEvent> {
	static constexpr EventContractMeta meta{
		.eventType = EventRuntimeInfo<CurrentSceneCollectionChangingEvent>::meta.eventType,
		.description = "The current scene collection has begun changing.\n\nNote: We recommend using this event to trigger a pause of all polling requests, as performing any requests during a\nscene collection change is considered undefined behavior and can cause crashes!",
		.subscription = EventRuntimeInfo<CurrentSceneCollectionChangingEvent>::meta.subscription,
		.eventSubscriptionName = "Config",
		.category = "config",
		.complexity = 1,
		.initialVersion = "5.0.0",
		.rpcVersion = -1,
	};
};

template <>
struct EventContract<CurrentSceneCollectionChangedEvent> {
	static constexpr EventContractMeta meta{
		.eventType = EventRuntimeInfo<CurrentSceneCollectionChangedEvent>::meta.eventType,
		.description = "The current scene collection has changed.\n\nNote: If polling has been paused during `CurrentSceneCollectionChanging`, this is the que to restart polling.",
		.subscription = EventRuntimeInfo<CurrentSceneCollectionChangedEvent>::meta.subscription,
		.eventSubscriptionName = "Config",
		.category = "config",
		.complexity = 1,
		.initialVersion = "5.0.0",
		.rpcVersion = -1,
	};
};

template <>
struct EventContract<SceneCollectionListChangedEvent> {
	static constexpr EventContractMeta meta{
		.eventType = EventRuntimeInfo<SceneCollectionListChangedEvent>::meta.eventType,
		.description = "The scene collection list has changed.",
		.subscription = EventRuntimeInfo<SceneCollectionListChangedEvent>::meta.subscription,
		.eventSubscriptionName = "Config",
		.category = "config",
		.complexity = 1,
		.initialVersion = "5.0.0",
		.rpcVersion = -1,
	};
};

template <>
struct EventContract<CurrentProfileChangingEvent> {
	static constexpr EventContractMeta meta{
		.eventType = EventRuntimeInfo<CurrentProfileChangingEvent>::meta.eventType,
		.description = "The current profile has begun changing.",
		.subscription = EventRuntimeInfo<CurrentProfileChangingEvent>::meta.subscription,
		.eventSubscriptionName = "Config",
		.category = "config",
		.complexity = 1,
		.initialVersion = "5.0.0",
		.rpcVersion = -1,
	};
};

template <>
struct EventContract<CurrentProfileChangedEvent> {
	static constexpr EventContractMeta meta{
		.eventType = EventRuntimeInfo<CurrentProfileChangedEvent>::meta.eventType,
		.description = "The current profile has changed.",
		.subscription = EventRuntimeInfo<CurrentProfileChangedEvent>::meta.subscription,
		.eventSubscriptionName = "Config",
		.category = "config",
		.complexity = 1,
		.initialVersion = "5.0.0",
		.rpcVersion = -1,
	};
};

template <>
struct EventContract<ProfileListChangedEvent> {
	static constexpr EventContractMeta meta{
		.eventType = EventRuntimeInfo<ProfileListChangedEvent>::meta.eventType,
		.description = "The profile list has changed.",
		.subscription = EventRuntimeInfo<ProfileListChangedEvent>::meta.subscription,
		.eventSubscriptionName = "Config",
		.category = "config",
		.complexity = 1,
		.initialVersion = "5.0.0",
		.rpcVersion = -1,
	};
};

} // namespace ObsWebSocket::Protocol
