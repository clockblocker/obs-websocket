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

} // namespace ObsWebSocket::Protocol

namespace rfl {

template <>
struct Metadata<ObsWebSocket::Protocol::SceneItemCreatedEventData> {
	static constexpr std::array<FieldMeta, 6> fields = {{
		{.name = "sceneName", .description = "Name of the scene the item was added to"},
		{.name = "sceneUuid", .description = "UUID of the scene the item was added to"},
		{.name = "sourceName", .description = "Name of the underlying source (input/scene)"},
		{.name = "sourceUuid", .description = "UUID of the underlying source (input/scene)"},
		{.name = "sceneItemId", .description = "Numeric ID of the scene item"},
		{.name = "sceneItemIndex", .description = "Index position of the item"},
	}};
};

template <>
struct Metadata<ObsWebSocket::Protocol::SceneItemRemovedEventData> {
	static constexpr std::array<FieldMeta, 5> fields = {{
		{.name = "sceneName", .description = "Name of the scene the item was removed from"},
		{.name = "sceneUuid", .description = "UUID of the scene the item was removed from"},
		{.name = "sourceName", .description = "Name of the underlying source (input/scene)"},
		{.name = "sourceUuid", .description = "UUID of the underlying source (input/scene)"},
		{.name = "sceneItemId", .description = "Numeric ID of the scene item"},
	}};
};

template <>
struct Metadata<ObsWebSocket::Protocol::SceneItemListReindexedEventData> {
	static constexpr std::array<FieldMeta, 3> fields = {{
		{.name = "sceneName", .description = "Name of the scene"},
		{.name = "sceneUuid", .description = "UUID of the scene"},
		{.name = "sceneItems", .description = "Array of scene item objects"},
	}};
};

template <>
struct Metadata<ObsWebSocket::Protocol::SceneItemEnableStateChangedEventData> {
	static constexpr std::array<FieldMeta, 4> fields = {{
		{.name = "sceneName", .description = "Name of the scene the item is in"},
		{.name = "sceneUuid", .description = "UUID of the scene the item is in"},
		{.name = "sceneItemId", .description = "Numeric ID of the scene item"},
		{.name = "sceneItemEnabled", .description = "Whether the scene item is enabled (visible)"},
	}};
};

template <>
struct Metadata<ObsWebSocket::Protocol::SceneItemLockStateChangedEventData> {
	static constexpr std::array<FieldMeta, 4> fields = {{
		{.name = "sceneName", .description = "Name of the scene the item is in"},
		{.name = "sceneUuid", .description = "UUID of the scene the item is in"},
		{.name = "sceneItemId", .description = "Numeric ID of the scene item"},
		{.name = "sceneItemLocked", .description = "Whether the scene item is locked"},
	}};
};

template <>
struct Metadata<ObsWebSocket::Protocol::SceneItemSelectedEventData> {
	static constexpr std::array<FieldMeta, 3> fields = {{
		{.name = "sceneName", .description = "Name of the scene the item is in"},
		{.name = "sceneUuid", .description = "UUID of the scene the item is in"},
		{.name = "sceneItemId", .description = "Numeric ID of the scene item"},
	}};
};

template <>
struct Metadata<ObsWebSocket::Protocol::SceneItemTransformChangedEventData> {
	static constexpr std::array<FieldMeta, 4> fields = {{
		{.name = "sceneName", .description = "The name of the scene the item is in"},
		{.name = "sceneUuid", .description = "The UUID of the scene the item is in"},
		{.name = "sceneItemId", .description = "Numeric ID of the scene item"},
		{.name = "sceneItemTransform", .description = "New transform/crop info of the scene item"},
	}};
};

template <> struct SchemaName<ObsWebSocket::Protocol::SceneItemCreatedEventData> { static constexpr std::string_view value = "SceneItemCreatedEventData"; };
template <> struct SchemaName<ObsWebSocket::Protocol::SceneItemRemovedEventData> { static constexpr std::string_view value = "SceneItemRemovedEventData"; };
template <> struct SchemaName<ObsWebSocket::Protocol::SceneItemListReindexedEventData> { static constexpr std::string_view value = "SceneItemListReindexedEventData"; };
template <> struct SchemaName<ObsWebSocket::Protocol::SceneItemEnableStateChangedEventData> { static constexpr std::string_view value = "SceneItemEnableStateChangedEventData"; };
template <> struct SchemaName<ObsWebSocket::Protocol::SceneItemLockStateChangedEventData> { static constexpr std::string_view value = "SceneItemLockStateChangedEventData"; };
template <> struct SchemaName<ObsWebSocket::Protocol::SceneItemSelectedEventData> { static constexpr std::string_view value = "SceneItemSelectedEventData"; };
template <> struct SchemaName<ObsWebSocket::Protocol::SceneItemTransformChangedEventData> { static constexpr std::string_view value = "SceneItemTransformChangedEventData"; };

} // namespace rfl

namespace ObsWebSocket::Protocol {

using SceneItemCreatedEvent = EventProcedure<"SceneItemCreated", SceneItemCreatedEventData>;
template <>
struct EventContract<SceneItemCreatedEvent> {
	static constexpr EventContractMeta meta{
		.eventType = "SceneItemCreated",
		.description = "A scene item has been created.",
		.subscription = EventSubscription::SceneItems,
		.eventSubscriptionName = "SceneItems",
		.category = "scene items",
		.complexity = 3,
		.initialVersion = "5.0.0",
		.rpcVersion = -1,
	};
};

using SceneItemRemovedEvent = EventProcedure<"SceneItemRemoved", SceneItemRemovedEventData>;
template <>
struct EventContract<SceneItemRemovedEvent> {
	static constexpr EventContractMeta meta{
		.eventType = "SceneItemRemoved",
		.description = "A scene item has been removed.\n\nThis event is not emitted when the scene the item is in is removed.",
		.subscription = EventSubscription::SceneItems,
		.eventSubscriptionName = "SceneItems",
		.category = "scene items",
		.complexity = 3,
		.initialVersion = "5.0.0",
		.rpcVersion = -1,
	};
};

using SceneItemListReindexedEvent = EventProcedure<"SceneItemListReindexed", SceneItemListReindexedEventData>;
template <>
struct EventContract<SceneItemListReindexedEvent> {
	static constexpr EventContractMeta meta{
		.eventType = "SceneItemListReindexed",
		.description = "A scene's item list has been reindexed.",
		.subscription = EventSubscription::SceneItems,
		.eventSubscriptionName = "SceneItems",
		.category = "scene items",
		.complexity = 3,
		.initialVersion = "5.0.0",
		.rpcVersion = -1,
	};
};

using SceneItemEnableStateChangedEvent = EventProcedure<"SceneItemEnableStateChanged", SceneItemEnableStateChangedEventData>;
template <>
struct EventContract<SceneItemEnableStateChangedEvent> {
	static constexpr EventContractMeta meta{
		.eventType = "SceneItemEnableStateChanged",
		.description = "A scene item's enable state has changed.",
		.subscription = EventSubscription::SceneItems,
		.eventSubscriptionName = "SceneItems",
		.category = "scene items",
		.complexity = 3,
		.initialVersion = "5.0.0",
		.rpcVersion = -1,
	};
};

using SceneItemLockStateChangedEvent = EventProcedure<"SceneItemLockStateChanged", SceneItemLockStateChangedEventData>;
template <>
struct EventContract<SceneItemLockStateChangedEvent> {
	static constexpr EventContractMeta meta{
		.eventType = "SceneItemLockStateChanged",
		.description = "A scene item's lock state has changed.",
		.subscription = EventSubscription::SceneItems,
		.eventSubscriptionName = "SceneItems",
		.category = "scene items",
		.complexity = 3,
		.initialVersion = "5.0.0",
		.rpcVersion = -1,
	};
};

using SceneItemSelectedEvent = EventProcedure<"SceneItemSelected", SceneItemSelectedEventData>;
template <>
struct EventContract<SceneItemSelectedEvent> {
	static constexpr EventContractMeta meta{
		.eventType = "SceneItemSelected",
		.description = "A scene item has been selected in the Ui.",
		.subscription = EventSubscription::SceneItems,
		.eventSubscriptionName = "SceneItems",
		.category = "scene items",
		.complexity = 2,
		.initialVersion = "5.0.0",
		.rpcVersion = -1,
	};
};

using SceneItemTransformChangedEvent = EventProcedure<"SceneItemTransformChanged", SceneItemTransformChangedEventData>;
template <>
struct EventContract<SceneItemTransformChangedEvent> {
	static constexpr EventContractMeta meta{
		.eventType = "SceneItemTransformChanged",
		.description = "The transform/crop of a scene item has changed.",
		.subscription = EventSubscription::SceneItemTransformChanged,
		.eventSubscriptionName = "SceneItemTransformChanged",
		.category = "scene items",
		.complexity = 4,
		.initialVersion = "5.0.0",
		.rpcVersion = -1,
	};
};

} // namespace ObsWebSocket::Protocol
