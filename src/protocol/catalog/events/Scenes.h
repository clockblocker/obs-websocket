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

#include "../../events/Scenes.h"
#include "../CatalogMeta.h"

namespace rfl {

template <>
struct Documentation<ObsWebSocket::Protocol::SceneCreatedEventData, ObsWebSocket::Protocol::ObsCatalog> {
	static constexpr std::array<FieldDoc, 3> fields = {{
		{.name = "sceneName", .description = "Name of the new scene"},
		{.name = "sceneUuid", .description = "UUID of the new scene"},
		{.name = "isGroup", .description = "Whether the new scene is a group"},
	}};
};

template <>
struct Documentation<ObsWebSocket::Protocol::SceneRemovedEventData, ObsWebSocket::Protocol::ObsCatalog> {
	static constexpr std::array<FieldDoc, 3> fields = {{
		{.name = "sceneName", .description = "Name of the removed scene"},
		{.name = "sceneUuid", .description = "UUID of the removed scene"},
		{.name = "isGroup", .description = "Whether the scene was a group"},
	}};
};

template <>
struct Documentation<ObsWebSocket::Protocol::SceneNameChangedEventData, ObsWebSocket::Protocol::ObsCatalog> {
	static constexpr std::array<FieldDoc, 3> fields = {{
		{.name = "sceneUuid", .description = "UUID of the scene"},
		{.name = "oldSceneName", .description = "Old name of the scene"},
		{.name = "sceneName", .description = "New name of the scene"},
	}};
};

template <>
struct Documentation<ObsWebSocket::Protocol::CurrentProgramSceneChangedEventData, ObsWebSocket::Protocol::ObsCatalog> {
	static constexpr std::array<FieldDoc, 2> fields = {{
		{.name = "sceneName", .description = "Name of the scene that was switched to"},
		{.name = "sceneUuid", .description = "UUID of the scene that was switched to"},
	}};
};

template <>
struct Documentation<ObsWebSocket::Protocol::CurrentPreviewSceneChangedEventData, ObsWebSocket::Protocol::ObsCatalog> {
	static constexpr std::array<FieldDoc, 2> fields = {{
		{.name = "sceneName", .description = "Name of the scene that was switched to"},
		{.name = "sceneUuid", .description = "UUID of the scene that was switched to"},
	}};
};

template <>
struct Documentation<ObsWebSocket::Protocol::SceneListChangedEventData, ObsWebSocket::Protocol::ObsCatalog> {
	static constexpr std::array<FieldDoc, 1> fields = {{
		{.name = "scenes", .description = "Updated array of scenes"},
	}};
};


template <> struct SchemaName<ObsWebSocket::Protocol::SceneCreatedEventData> { static constexpr std::string_view value = "SceneCreatedEventData"; };
template <> struct SchemaName<ObsWebSocket::Protocol::SceneRemovedEventData> { static constexpr std::string_view value = "SceneRemovedEventData"; };
template <> struct SchemaName<ObsWebSocket::Protocol::SceneNameChangedEventData> { static constexpr std::string_view value = "SceneNameChangedEventData"; };
template <> struct SchemaName<ObsWebSocket::Protocol::CurrentProgramSceneChangedEventData> { static constexpr std::string_view value = "CurrentProgramSceneChangedEventData"; };
template <> struct SchemaName<ObsWebSocket::Protocol::CurrentPreviewSceneChangedEventData> { static constexpr std::string_view value = "CurrentPreviewSceneChangedEventData"; };
template <> struct SchemaName<ObsWebSocket::Protocol::SceneListChangedEventData> { static constexpr std::string_view value = "SceneListChangedEventData"; };

} // namespace rfl

namespace ObsWebSocket::Protocol {

template <>
struct EventContract<SceneCreatedEvent> {
	static constexpr EventContractMeta meta{
		.eventType = EventRuntimeInfo<SceneCreatedEvent>::meta.eventType,
		.description = "A new scene has been created.",
		.subscription = EventRuntimeInfo<SceneCreatedEvent>::meta.subscription,
		.eventSubscriptionName = "Scenes",
		.category = "scenes",
		.complexity = 2,
		.initialVersion = "5.0.0",
		.rpcVersion = -1,
	};
};

template <>
struct EventContract<SceneRemovedEvent> {
	static constexpr EventContractMeta meta{
		.eventType = EventRuntimeInfo<SceneRemovedEvent>::meta.eventType,
		.description = "A scene has been removed.",
		.subscription = EventRuntimeInfo<SceneRemovedEvent>::meta.subscription,
		.eventSubscriptionName = "Scenes",
		.category = "scenes",
		.complexity = 2,
		.initialVersion = "5.0.0",
		.rpcVersion = -1,
	};
};

template <>
struct EventContract<SceneNameChangedEvent> {
	static constexpr EventContractMeta meta{
		.eventType = EventRuntimeInfo<SceneNameChangedEvent>::meta.eventType,
		.description = "The name of a scene has changed.",
		.subscription = EventRuntimeInfo<SceneNameChangedEvent>::meta.subscription,
		.eventSubscriptionName = "Scenes",
		.category = "scenes",
		.complexity = 2,
		.initialVersion = "5.0.0",
		.rpcVersion = -1,
	};
};

template <>
struct EventContract<CurrentProgramSceneChangedEvent> {
	static constexpr EventContractMeta meta{
		.eventType = EventRuntimeInfo<CurrentProgramSceneChangedEvent>::meta.eventType,
		.description = "The current program scene has changed.",
		.subscription = EventRuntimeInfo<CurrentProgramSceneChangedEvent>::meta.subscription,
		.eventSubscriptionName = "Scenes",
		.category = "scenes",
		.complexity = 1,
		.initialVersion = "5.0.0",
		.rpcVersion = -1,
	};
};

template <>
struct EventContract<CurrentPreviewSceneChangedEvent> {
	static constexpr EventContractMeta meta{
		.eventType = EventRuntimeInfo<CurrentPreviewSceneChangedEvent>::meta.eventType,
		.description = "The current preview scene has changed.",
		.subscription = EventRuntimeInfo<CurrentPreviewSceneChangedEvent>::meta.subscription,
		.eventSubscriptionName = "Scenes",
		.category = "scenes",
		.complexity = 1,
		.initialVersion = "5.0.0",
		.rpcVersion = -1,
	};
};

template <>
struct EventContract<SceneListChangedEvent> {
	static constexpr EventContractMeta meta{
		.eventType = EventRuntimeInfo<SceneListChangedEvent>::meta.eventType,
		.description = "The list of scenes has changed.\n\nTODO: Make OBS fire this event when scenes are reordered.",
		.subscription = EventRuntimeInfo<SceneListChangedEvent>::meta.subscription,
		.eventSubscriptionName = "Scenes",
		.category = "scenes",
		.complexity = 2,
		.initialVersion = "5.0.0",
		.rpcVersion = -1,
	};
};

} // namespace ObsWebSocket::Protocol
