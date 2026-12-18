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

#include "../../events/SceneItems.h"
#include "../CatalogMeta.h"

namespace rfl {

template <>
struct Documentation<ObsWebSocket::Protocol::SceneItemCreatedEventData, ObsWebSocket::Protocol::ObsCatalog> {
	static constexpr std::array<FieldDoc, 6> fields = {{
		{.name = "sceneName", .description = "Name of the scene the item was added to"},
		{.name = "sceneUuid", .description = "UUID of the scene the item was added to"},
		{.name = "sourceName", .description = "Name of the underlying source (input/scene)"},
		{.name = "sourceUuid", .description = "UUID of the underlying source (input/scene)"},
		{.name = "sceneItemId", .description = "Numeric ID of the scene item"},
		{.name = "sceneItemIndex", .description = "Index position of the item"},
	}};
};

template <>
struct Documentation<ObsWebSocket::Protocol::SceneItemRemovedEventData, ObsWebSocket::Protocol::ObsCatalog> {
	static constexpr std::array<FieldDoc, 5> fields = {{
		{.name = "sceneName", .description = "Name of the scene the item was removed from"},
		{.name = "sceneUuid", .description = "UUID of the scene the item was removed from"},
		{.name = "sourceName", .description = "Name of the underlying source (input/scene)"},
		{.name = "sourceUuid", .description = "UUID of the underlying source (input/scene)"},
		{.name = "sceneItemId", .description = "Numeric ID of the scene item"},
	}};
};

template <>
struct Documentation<ObsWebSocket::Protocol::SceneItemListReindexedEventData, ObsWebSocket::Protocol::ObsCatalog> {
	static constexpr std::array<FieldDoc, 3> fields = {{
		{.name = "sceneName", .description = "Name of the scene"},
		{.name = "sceneUuid", .description = "UUID of the scene"},
		{.name = "sceneItems", .description = "Array of scene item objects"},
	}};
};

template <>
struct Documentation<ObsWebSocket::Protocol::SceneItemEnableStateChangedEventData, ObsWebSocket::Protocol::ObsCatalog> {
	static constexpr std::array<FieldDoc, 4> fields = {{
		{.name = "sceneName", .description = "Name of the scene the item is in"},
		{.name = "sceneUuid", .description = "UUID of the scene the item is in"},
		{.name = "sceneItemId", .description = "Numeric ID of the scene item"},
		{.name = "sceneItemEnabled", .description = "Whether the scene item is enabled (visible)"},
	}};
};

template <>
struct Documentation<ObsWebSocket::Protocol::SceneItemLockStateChangedEventData, ObsWebSocket::Protocol::ObsCatalog> {
	static constexpr std::array<FieldDoc, 4> fields = {{
		{.name = "sceneName", .description = "Name of the scene the item is in"},
		{.name = "sceneUuid", .description = "UUID of the scene the item is in"},
		{.name = "sceneItemId", .description = "Numeric ID of the scene item"},
		{.name = "sceneItemLocked", .description = "Whether the scene item is locked"},
	}};
};

template <>
struct Documentation<ObsWebSocket::Protocol::SceneItemSelectedEventData, ObsWebSocket::Protocol::ObsCatalog> {
	static constexpr std::array<FieldDoc, 3> fields = {{
		{.name = "sceneName", .description = "Name of the scene the item is in"},
		{.name = "sceneUuid", .description = "UUID of the scene the item is in"},
		{.name = "sceneItemId", .description = "Numeric ID of the scene item"},
	}};
};

template <>
struct Documentation<ObsWebSocket::Protocol::SceneItemTransformChangedEventData, ObsWebSocket::Protocol::ObsCatalog> {
	static constexpr std::array<FieldDoc, 4> fields = {{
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

consteval ContractDoc Describe(DocFor<SceneItemCreatedEvent>)
{
	return {.description = "A scene item has been created.",
		.category = "scene items", .complexity = 3};
}

consteval ContractDoc Describe(DocFor<SceneItemRemovedEvent>)
{
	return {.description = "A scene item has been removed.\n\nThis event is not emitted when the scene the item is in is removed.",
		.category = "scene items", .complexity = 3};
}

consteval ContractDoc Describe(DocFor<SceneItemListReindexedEvent>)
{
	return {.description = "A scene's item list has been reindexed.",
		.category = "scene items", .complexity = 3};
}

consteval ContractDoc Describe(DocFor<SceneItemEnableStateChangedEvent>)
{
	return {.description = "A scene item's enable state has changed.",
		.category = "scene items", .complexity = 3};
}

consteval ContractDoc Describe(DocFor<SceneItemLockStateChangedEvent>)
{
	return {.description = "A scene item's lock state has changed.",
		.category = "scene items", .complexity = 3};
}

consteval ContractDoc Describe(DocFor<SceneItemSelectedEvent>)
{
	return {.description = "A scene item has been selected in the Ui.",
		.category = "scene items", .complexity = 2};
}

consteval ContractDoc Describe(DocFor<SceneItemTransformChangedEvent>)
{
	return {.description = "The transform/crop of a scene item has changed.",
		.category = "scene items", .complexity = 4};
}

} // namespace ObsWebSocket::Protocol
