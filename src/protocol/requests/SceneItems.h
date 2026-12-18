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
#include <span>
#include <string>
#include <vector>

// Interim Qt keyword collision guard (see Envelopes.h; fixed in reflect-cpp #375).
#pragma push_macro("emit")
#undef emit
#include <rfl/rpc/Types.hpp>
#pragma pop_macro("emit")

#include "../CommonTypes.h"
#include "../ContractMeta.h"

namespace ObsWebSocket::Protocol {

struct GetSceneItemListRequest {
	std::optional<NonEmptyString> canvasUuid;
	std::optional<NonEmptyString> sceneName;
	std::optional<NonEmptyString> sceneUuid;
};

struct GetSceneItemListResponse {
	std::vector<SceneItemEntry> sceneItems;
};

struct GetGroupSceneItemListRequest {
	std::optional<NonEmptyString> canvasUuid;
	std::optional<NonEmptyString> sceneName;
	std::optional<NonEmptyString> sceneUuid;
};

struct GetGroupSceneItemListResponse {
	std::vector<SceneItemEntry> sceneItems;
};

struct GetSceneItemIdRequest {
	std::optional<NonEmptyString> canvasUuid;
	std::optional<NonEmptyString> sceneName;
	std::optional<NonEmptyString> sceneUuid;
	NonEmptyString sourceName;
	std::optional<SearchOffset> searchOffset;
};

struct GetSceneItemIdResponse {
	int64_t sceneItemId = 0;
};

struct GetSceneItemSourceRequest {
	std::optional<NonEmptyString> canvasUuid;
	std::optional<NonEmptyString> sceneName;
	std::optional<NonEmptyString> sceneUuid;
	NonNegativeInt sceneItemId;
};

struct GetSceneItemSourceResponse {
	std::string sourceName;
	std::string sourceUuid;
};

struct CreateSceneItemRequest {
	std::optional<NonEmptyString> canvasUuid;
	std::optional<NonEmptyString> sceneName;
	std::optional<NonEmptyString> sceneUuid;
	std::optional<NonEmptyString> sourceName;
	std::optional<NonEmptyString> sourceUuid;
	std::optional<bool> sceneItemEnabled;
};

struct CreateSceneItemResponse {
	int64_t sceneItemId = 0;
};

struct RemoveSceneItemRequest {
	std::optional<NonEmptyString> canvasUuid;
	std::optional<NonEmptyString> sceneName;
	std::optional<NonEmptyString> sceneUuid;
	NonNegativeInt sceneItemId;
};

struct DuplicateSceneItemRequest {
	std::optional<NonEmptyString> canvasUuid;
	std::optional<NonEmptyString> sceneName;
	std::optional<NonEmptyString> sceneUuid;
	NonNegativeInt sceneItemId;
	std::optional<NonEmptyString> destinationSceneName;
	std::optional<NonEmptyString> destinationSceneUuid;
	std::optional<NonEmptyString> destinationCanvasUuid;
};

struct DuplicateSceneItemResponse {
	int64_t sceneItemId = 0;
};

struct GetSceneItemTransformRequest {
	std::optional<NonEmptyString> canvasUuid;
	std::optional<NonEmptyString> sceneName;
	std::optional<NonEmptyString> sceneUuid;
	NonNegativeInt sceneItemId;
};

struct GetSceneItemTransformResponse {
	SceneItemTransform sceneItemTransform;
};

struct SetSceneItemTransformRequest {
	std::optional<NonEmptyString> canvasUuid;
	std::optional<NonEmptyString> sceneName;
	std::optional<NonEmptyString> sceneUuid;
	NonNegativeInt sceneItemId;
	SceneItemTransformPatch sceneItemTransform;
};

struct GetSceneItemEnabledRequest {
	std::optional<NonEmptyString> canvasUuid;
	std::optional<NonEmptyString> sceneName;
	std::optional<NonEmptyString> sceneUuid;
	NonNegativeInt sceneItemId;
};

struct GetSceneItemEnabledResponse {
	bool sceneItemEnabled = false;
};

struct SetSceneItemEnabledRequest {
	std::optional<NonEmptyString> canvasUuid;
	std::optional<NonEmptyString> sceneName;
	std::optional<NonEmptyString> sceneUuid;
	NonNegativeInt sceneItemId;
	bool sceneItemEnabled = false;
};

struct GetSceneItemLockedRequest {
	std::optional<NonEmptyString> canvasUuid;
	std::optional<NonEmptyString> sceneName;
	std::optional<NonEmptyString> sceneUuid;
	NonNegativeInt sceneItemId;
};

struct GetSceneItemLockedResponse {
	bool sceneItemLocked = false;
};

struct SetSceneItemLockedRequest {
	std::optional<NonEmptyString> canvasUuid;
	std::optional<NonEmptyString> sceneName;
	std::optional<NonEmptyString> sceneUuid;
	NonNegativeInt sceneItemId;
	bool sceneItemLocked = false;
};

struct GetSceneItemIndexRequest {
	std::optional<NonEmptyString> canvasUuid;
	std::optional<NonEmptyString> sceneName;
	std::optional<NonEmptyString> sceneUuid;
	NonNegativeInt sceneItemId;
};

struct GetSceneItemIndexResponse {
	int sceneItemIndex = 0;
};

struct SetSceneItemIndexRequest {
	std::optional<NonEmptyString> canvasUuid;
	std::optional<NonEmptyString> sceneName;
	std::optional<NonEmptyString> sceneUuid;
	NonNegativeInt sceneItemId;
	SceneItemIndex sceneItemIndex;
};

struct GetSceneItemBlendModeRequest {
	std::optional<NonEmptyString> canvasUuid;
	std::optional<NonEmptyString> sceneName;
	std::optional<NonEmptyString> sceneUuid;
	NonNegativeInt sceneItemId;
};

struct GetSceneItemBlendModeResponse {
	ObsBlendingType sceneItemBlendMode = ObsBlendingType::OBS_BLEND_NORMAL;
};

struct SetSceneItemBlendModeRequest {
	std::optional<NonEmptyString> canvasUuid;
	std::optional<NonEmptyString> sceneName;
	std::optional<NonEmptyString> sceneUuid;
	NonNegativeInt sceneItemId;
	ObsBlendingType sceneItemBlendMode;
};

struct GetSceneItemBlendMethodRequest {
	std::optional<NonEmptyString> canvasUuid;
	std::optional<NonEmptyString> sceneName;
	std::optional<NonEmptyString> sceneUuid;
	NonNegativeInt sceneItemId;
};

struct GetSceneItemBlendMethodResponse {
	ObsBlendingMethod sceneItemBlendMethod = ObsBlendingMethod::OBS_BLEND_METHOD_DEFAULT;
};

struct SetSceneItemBlendMethodRequest {
	std::optional<NonEmptyString> canvasUuid;
	std::optional<NonEmptyString> sceneName;
	std::optional<NonEmptyString> sceneUuid;
	NonNegativeInt sceneItemId;
	ObsBlendingMethod sceneItemBlendMethod;
};

/// Intentionally undocumented private settings request.
struct GetSceneItemPrivateSettingsRequest {
	std::optional<NonEmptyString> canvasUuid;
	std::optional<NonEmptyString> sceneName;
	std::optional<NonEmptyString> sceneUuid;
	NonNegativeInt sceneItemId;
};

struct GetSceneItemPrivateSettingsResponse {
	RawJsonObject sceneItemSettings = MakeEmptyRawJsonObject();
};

/// Intentionally undocumented private settings request.
struct SetSceneItemPrivateSettingsRequest {
	std::optional<NonEmptyString> canvasUuid;
	std::optional<NonEmptyString> sceneName;
	std::optional<NonEmptyString> sceneUuid;
	NonNegativeInt sceneItemId;
	RawJsonObject sceneItemSettings;
};

} // namespace ObsWebSocket::Protocol

namespace rfl {

template <>
struct Metadata<ObsWebSocket::Protocol::GetSceneItemListRequest> {
	static constexpr std::array<FieldMeta, 3> fields = {{
		{.name = "canvasUuid", .description = "UUID of the canvas the scene is in, if using the sceneName field"},
		{.name = "sceneName", .description = "Name of the scene to get the items of"},
		{.name = "sceneUuid", .description = "UUID of the scene to get the items of"},
	}};
};

template <>
struct Metadata<ObsWebSocket::Protocol::GetSceneItemListResponse> {
	static constexpr std::array<FieldMeta, 1> fields = {{
		{.name = "sceneItems", .description = "Array of scene items in the scene"},
	}};
};

template <>
struct Metadata<ObsWebSocket::Protocol::GetGroupSceneItemListRequest> {
	static constexpr std::array<FieldMeta, 3> fields = {{
		{.name = "canvasUuid", .description = "UUID of the canvas the group is in, if using the sceneName field"},
		{.name = "sceneName", .description = "Name of the group to get the items of"},
		{.name = "sceneUuid", .description = "UUID of the group to get the items of"},
	}};
};

template <>
struct Metadata<ObsWebSocket::Protocol::GetGroupSceneItemListResponse> {
	static constexpr std::array<FieldMeta, 1> fields = {{
		{.name = "sceneItems", .description = "Array of scene items in the group"},
	}};
};

template <>
struct Metadata<ObsWebSocket::Protocol::GetSceneItemIdRequest> {
	static constexpr std::array<FieldMeta, 5> fields = {{
		{.name = "canvasUuid", .description = "UUID of the canvas the scene or group is in, if using the sceneName field"},
		{.name = "sceneName", .description = "Name of the scene or group to search in"},
		{.name = "sceneUuid", .description = "UUID of the scene or group to search in"},
		{.name = "sourceName", .description = "Name of the source to find"},
		{.name = "searchOffset", .description = "Number of matches to skip during search. >= 0 means first forward. -1 means last (top) item"},
	}};
};

template <>
struct Metadata<ObsWebSocket::Protocol::GetSceneItemIdResponse> {
	static constexpr std::array<FieldMeta, 1> fields = {{
		{.name = "sceneItemId", .description = "Numeric ID of the scene item"},
	}};
};

template <>
struct Metadata<ObsWebSocket::Protocol::GetSceneItemSourceRequest> {
	static constexpr std::array<FieldMeta, 4> fields = {{
		{.name = "canvasUuid", .description = "UUID of the canvas the scene is in, if using the sceneName field"},
		{.name = "sceneName", .description = "Name of the scene the item is in"},
		{.name = "sceneUuid", .description = "UUID of the scene the item is in"},
		{.name = "sceneItemId", .description = "Numeric ID of the scene item"},
	}};
};

template <>
struct Metadata<ObsWebSocket::Protocol::GetSceneItemSourceResponse> {
	static constexpr std::array<FieldMeta, 2> fields = {{
		{.name = "sourceName", .description = "Name of the source associated with the scene item"},
		{.name = "sourceUuid", .description = "UUID of the source associated with the scene item"},
	}};
};

template <>
struct Metadata<ObsWebSocket::Protocol::CreateSceneItemRequest> {
	static constexpr std::array<FieldMeta, 6> fields = {{
		{.name = "canvasUuid", .description = "UUID of the canvas the scene is in, if using the sceneName field"},
		{.name = "sceneName", .description = "Name of the scene to create the new item in"},
		{.name = "sceneUuid", .description = "UUID of the scene to create the new item in"},
		{.name = "sourceName", .description = "Name of the source to add to the scene"},
		{.name = "sourceUuid", .description = "UUID of the source to add to the scene"},
		{.name = "sceneItemEnabled", .description = "Enable state to apply to the scene item on creation"},
	}};
};

template <>
struct Metadata<ObsWebSocket::Protocol::CreateSceneItemResponse> {
	static constexpr std::array<FieldMeta, 1> fields = {{
		{.name = "sceneItemId", .description = "Numeric ID of the scene item"},
	}};
};

template <>
struct Metadata<ObsWebSocket::Protocol::RemoveSceneItemRequest> {
	static constexpr std::array<FieldMeta, 4> fields = {{
		{.name = "canvasUuid", .description = "UUID of the canvas the scene is in, if using the sceneName field"},
		{.name = "sceneName", .description = "Name of the scene the item is in"},
		{.name = "sceneUuid", .description = "UUID of the scene the item is in"},
		{.name = "sceneItemId", .description = "Numeric ID of the scene item"},
	}};
};

template <>
struct Metadata<ObsWebSocket::Protocol::DuplicateSceneItemRequest> {
	static constexpr std::array<FieldMeta, 7> fields = {{
		{.name = "canvasUuid", .description = "UUID of the canvas the scene is in, if using the sceneName field"},
		{.name = "sceneName", .description = "Name of the scene the item is in"},
		{.name = "sceneUuid", .description = "UUID of the scene the item is in"},
		{.name = "sceneItemId", .description = "Numeric ID of the scene item"},
		{.name = "destinationSceneName", .description = "Name of the scene to create the duplicated item in"},
		{.name = "destinationSceneUuid", .description = "UUID of the scene to create the duplicated item in"},
		{.name = "destinationCanvasUuid", .description = "UUID of the canvas the destination scene is in"},
	}};
};

template <>
struct Metadata<ObsWebSocket::Protocol::DuplicateSceneItemResponse> {
	static constexpr std::array<FieldMeta, 1> fields = {{
		{.name = "sceneItemId", .description = "Numeric ID of the duplicated scene item"},
	}};
};

template <>
struct Metadata<ObsWebSocket::Protocol::GetSceneItemTransformRequest> {
	static constexpr std::array<FieldMeta, 4> fields = {{
		{.name = "canvasUuid", .description = "UUID of the canvas the scene is in, if using the sceneName field"},
		{.name = "sceneName", .description = "Name of the scene the item is in"},
		{.name = "sceneUuid", .description = "UUID of the scene the item is in"},
		{.name = "sceneItemId", .description = "Numeric ID of the scene item"},
	}};
};

template <>
struct Metadata<ObsWebSocket::Protocol::GetSceneItemTransformResponse> {
	static constexpr std::array<FieldMeta, 1> fields = {{
		{.name = "sceneItemTransform", .description = "Object containing scene item transform info"},
	}};
};

template <>
struct Metadata<ObsWebSocket::Protocol::SetSceneItemTransformRequest> {
	static constexpr std::array<FieldMeta, 5> fields = {{
		{.name = "canvasUuid", .description = "UUID of the canvas the scene is in, if using the sceneName field"},
		{.name = "sceneName", .description = "Name of the scene the item is in"},
		{.name = "sceneUuid", .description = "UUID of the scene the item is in"},
		{.name = "sceneItemId", .description = "Numeric ID of the scene item"},
		{.name = "sceneItemTransform", .description = "Object containing scene item transform info to update"},
	}};
};

template <>
struct Metadata<ObsWebSocket::Protocol::GetSceneItemEnabledRequest> {
	static constexpr std::array<FieldMeta, 4> fields = {{
		{.name = "canvasUuid", .description = "UUID of the canvas the scene is in, if using the sceneName field"},
		{.name = "sceneName", .description = "Name of the scene the item is in"},
		{.name = "sceneUuid", .description = "UUID of the scene the item is in"},
		{.name = "sceneItemId", .description = "Numeric ID of the scene item"},
	}};
};

template <>
struct Metadata<ObsWebSocket::Protocol::GetSceneItemEnabledResponse> {
	static constexpr std::array<FieldMeta, 1> fields = {{
		{.name = "sceneItemEnabled", .description = "Whether the scene item is enabled. `true` for enabled, `false` for disabled"},
	}};
};

template <>
struct Metadata<ObsWebSocket::Protocol::SetSceneItemEnabledRequest> {
	static constexpr std::array<FieldMeta, 5> fields = {{
		{.name = "canvasUuid", .description = "UUID of the canvas the scene is in, if using the sceneName field"},
		{.name = "sceneName", .description = "Name of the scene the item is in"},
		{.name = "sceneUuid", .description = "UUID of the scene the item is in"},
		{.name = "sceneItemId", .description = "Numeric ID of the scene item"},
		{.name = "sceneItemEnabled", .description = "New enable state of the scene item"},
	}};
};

template <>
struct Metadata<ObsWebSocket::Protocol::GetSceneItemLockedRequest> {
	static constexpr std::array<FieldMeta, 4> fields = {{
		{.name = "canvasUuid", .description = "UUID of the canvas the scene is in, if using the sceneName field"},
		{.name = "sceneName", .description = "Name of the scene the item is in"},
		{.name = "sceneUuid", .description = "UUID of the scene the item is in"},
		{.name = "sceneItemId", .description = "Numeric ID of the scene item"},
	}};
};

template <>
struct Metadata<ObsWebSocket::Protocol::GetSceneItemLockedResponse> {
	static constexpr std::array<FieldMeta, 1> fields = {{
		{.name = "sceneItemLocked", .description = "Whether the scene item is locked. `true` for locked, `false` for unlocked"},
	}};
};

template <>
struct Metadata<ObsWebSocket::Protocol::SetSceneItemLockedRequest> {
	static constexpr std::array<FieldMeta, 5> fields = {{
		{.name = "canvasUuid", .description = "UUID of the canvas the scene is in, if using the sceneName field"},
		{.name = "sceneName", .description = "Name of the scene the item is in"},
		{.name = "sceneUuid", .description = "UUID of the scene the item is in"},
		{.name = "sceneItemId", .description = "Numeric ID of the scene item"},
		{.name = "sceneItemLocked", .description = "New lock state of the scene item"},
	}};
};

template <>
struct Metadata<ObsWebSocket::Protocol::GetSceneItemIndexRequest> {
	static constexpr std::array<FieldMeta, 4> fields = {{
		{.name = "canvasUuid", .description = "UUID of the canvas the scene is in, if using the sceneName field"},
		{.name = "sceneName", .description = "Name of the scene the item is in"},
		{.name = "sceneUuid", .description = "UUID of the scene the item is in"},
		{.name = "sceneItemId", .description = "Numeric ID of the scene item"},
	}};
};

template <>
struct Metadata<ObsWebSocket::Protocol::GetSceneItemIndexResponse> {
	static constexpr std::array<FieldMeta, 1> fields = {{
		{.name = "sceneItemIndex", .description = "Index position of the scene item"},
	}};
};

template <>
struct Metadata<ObsWebSocket::Protocol::SetSceneItemIndexRequest> {
	static constexpr std::array<FieldMeta, 5> fields = {{
		{.name = "canvasUuid", .description = "UUID of the canvas the scene is in, if using the sceneName field"},
		{.name = "sceneName", .description = "Name of the scene the item is in"},
		{.name = "sceneUuid", .description = "UUID of the scene the item is in"},
		{.name = "sceneItemId", .description = "Numeric ID of the scene item"},
		{.name = "sceneItemIndex", .description = "New index position of the scene item"},
	}};
};

template <>
struct Metadata<ObsWebSocket::Protocol::GetSceneItemBlendModeRequest> {
	static constexpr std::array<FieldMeta, 4> fields = {{
		{.name = "canvasUuid", .description = "UUID of the canvas the scene is in, if using the sceneName field"},
		{.name = "sceneName", .description = "Name of the scene the item is in"},
		{.name = "sceneUuid", .description = "UUID of the scene the item is in"},
		{.name = "sceneItemId", .description = "Numeric ID of the scene item"},
	}};
};

template <>
struct Metadata<ObsWebSocket::Protocol::GetSceneItemBlendModeResponse> {
	static constexpr std::array<FieldMeta, 1> fields = {{
		{.name = "sceneItemBlendMode", .description = "Current blend mode"},
	}};
};

template <>
struct Metadata<ObsWebSocket::Protocol::SetSceneItemBlendModeRequest> {
	static constexpr std::array<FieldMeta, 5> fields = {{
		{.name = "canvasUuid", .description = "UUID of the canvas the scene is in, if using the sceneName field"},
		{.name = "sceneName", .description = "Name of the scene the item is in"},
		{.name = "sceneUuid", .description = "UUID of the scene the item is in"},
		{.name = "sceneItemId", .description = "Numeric ID of the scene item"},
		{.name = "sceneItemBlendMode", .description = "New blend mode"},
	}};
};

template <>
struct Metadata<ObsWebSocket::Protocol::GetSceneItemBlendMethodRequest> {
	static constexpr std::array<FieldMeta, 4> fields = {{
		{.name = "canvasUuid", .description = "UUID of the canvas the scene is in, if using the sceneName field"},
		{.name = "sceneName", .description = "Name of the scene the item is in"},
		{.name = "sceneUuid", .description = "UUID of the scene the item is in"},
		{.name = "sceneItemId", .description = "Numeric ID of the scene item"},
	}};
};

template <>
struct Metadata<ObsWebSocket::Protocol::GetSceneItemBlendMethodResponse> {
	static constexpr std::array<FieldMeta, 1> fields = {{
		{.name = "sceneItemBlendMethod", .description = "Current blend method"},
	}};
};

template <>
struct Metadata<ObsWebSocket::Protocol::SetSceneItemBlendMethodRequest> {
	static constexpr std::array<FieldMeta, 5> fields = {{
		{.name = "canvasUuid", .description = "UUID of the canvas the scene is in, if using the sceneName field"},
		{.name = "sceneName", .description = "Name of the scene the item is in"},
		{.name = "sceneUuid", .description = "UUID of the scene the item is in"},
		{.name = "sceneItemId", .description = "Numeric ID of the scene item"},
		{.name = "sceneItemBlendMethod", .description = "New blend method"},
	}};
};

template <> struct SchemaName<ObsWebSocket::Protocol::GetSceneItemListRequest> { static constexpr std::string_view value = "GetSceneItemListRequest"; };
template <> struct SchemaName<ObsWebSocket::Protocol::GetSceneItemListResponse> { static constexpr std::string_view value = "GetSceneItemListResponse"; };
template <> struct SchemaName<ObsWebSocket::Protocol::GetGroupSceneItemListRequest> { static constexpr std::string_view value = "GetGroupSceneItemListRequest"; };
template <> struct SchemaName<ObsWebSocket::Protocol::GetGroupSceneItemListResponse> { static constexpr std::string_view value = "GetGroupSceneItemListResponse"; };
template <> struct SchemaName<ObsWebSocket::Protocol::GetSceneItemIdRequest> { static constexpr std::string_view value = "GetSceneItemIdRequest"; };
template <> struct SchemaName<ObsWebSocket::Protocol::GetSceneItemIdResponse> { static constexpr std::string_view value = "GetSceneItemIdResponse"; };
template <> struct SchemaName<ObsWebSocket::Protocol::GetSceneItemSourceRequest> { static constexpr std::string_view value = "GetSceneItemSourceRequest"; };
template <> struct SchemaName<ObsWebSocket::Protocol::GetSceneItemSourceResponse> { static constexpr std::string_view value = "GetSceneItemSourceResponse"; };
template <> struct SchemaName<ObsWebSocket::Protocol::CreateSceneItemRequest> { static constexpr std::string_view value = "CreateSceneItemRequest"; };
template <> struct SchemaName<ObsWebSocket::Protocol::CreateSceneItemResponse> { static constexpr std::string_view value = "CreateSceneItemResponse"; };
template <> struct SchemaName<ObsWebSocket::Protocol::RemoveSceneItemRequest> { static constexpr std::string_view value = "RemoveSceneItemRequest"; };
template <> struct SchemaName<ObsWebSocket::Protocol::DuplicateSceneItemRequest> { static constexpr std::string_view value = "DuplicateSceneItemRequest"; };
template <> struct SchemaName<ObsWebSocket::Protocol::DuplicateSceneItemResponse> { static constexpr std::string_view value = "DuplicateSceneItemResponse"; };
template <> struct SchemaName<ObsWebSocket::Protocol::GetSceneItemTransformRequest> { static constexpr std::string_view value = "GetSceneItemTransformRequest"; };
template <> struct SchemaName<ObsWebSocket::Protocol::GetSceneItemTransformResponse> { static constexpr std::string_view value = "GetSceneItemTransformResponse"; };
template <> struct SchemaName<ObsWebSocket::Protocol::SetSceneItemTransformRequest> { static constexpr std::string_view value = "SetSceneItemTransformRequest"; };
template <> struct SchemaName<ObsWebSocket::Protocol::GetSceneItemEnabledRequest> { static constexpr std::string_view value = "GetSceneItemEnabledRequest"; };
template <> struct SchemaName<ObsWebSocket::Protocol::GetSceneItemEnabledResponse> { static constexpr std::string_view value = "GetSceneItemEnabledResponse"; };
template <> struct SchemaName<ObsWebSocket::Protocol::SetSceneItemEnabledRequest> { static constexpr std::string_view value = "SetSceneItemEnabledRequest"; };
template <> struct SchemaName<ObsWebSocket::Protocol::GetSceneItemLockedRequest> { static constexpr std::string_view value = "GetSceneItemLockedRequest"; };
template <> struct SchemaName<ObsWebSocket::Protocol::GetSceneItemLockedResponse> { static constexpr std::string_view value = "GetSceneItemLockedResponse"; };
template <> struct SchemaName<ObsWebSocket::Protocol::SetSceneItemLockedRequest> { static constexpr std::string_view value = "SetSceneItemLockedRequest"; };
template <> struct SchemaName<ObsWebSocket::Protocol::GetSceneItemIndexRequest> { static constexpr std::string_view value = "GetSceneItemIndexRequest"; };
template <> struct SchemaName<ObsWebSocket::Protocol::GetSceneItemIndexResponse> { static constexpr std::string_view value = "GetSceneItemIndexResponse"; };
template <> struct SchemaName<ObsWebSocket::Protocol::SetSceneItemIndexRequest> { static constexpr std::string_view value = "SetSceneItemIndexRequest"; };
template <> struct SchemaName<ObsWebSocket::Protocol::GetSceneItemBlendModeRequest> { static constexpr std::string_view value = "GetSceneItemBlendModeRequest"; };
template <> struct SchemaName<ObsWebSocket::Protocol::GetSceneItemBlendModeResponse> { static constexpr std::string_view value = "GetSceneItemBlendModeResponse"; };
template <> struct SchemaName<ObsWebSocket::Protocol::SetSceneItemBlendModeRequest> { static constexpr std::string_view value = "SetSceneItemBlendModeRequest"; };
template <> struct SchemaName<ObsWebSocket::Protocol::GetSceneItemBlendMethodRequest> { static constexpr std::string_view value = "GetSceneItemBlendMethodRequest"; };
template <> struct SchemaName<ObsWebSocket::Protocol::GetSceneItemBlendMethodResponse> { static constexpr std::string_view value = "GetSceneItemBlendMethodResponse"; };
template <> struct SchemaName<ObsWebSocket::Protocol::SetSceneItemBlendMethodRequest> { static constexpr std::string_view value = "SetSceneItemBlendMethodRequest"; };
template <> struct SchemaName<ObsWebSocket::Protocol::GetSceneItemPrivateSettingsRequest> { static constexpr std::string_view value = "GetSceneItemPrivateSettingsRequest"; };
template <> struct SchemaName<ObsWebSocket::Protocol::GetSceneItemPrivateSettingsResponse> { static constexpr std::string_view value = "GetSceneItemPrivateSettingsResponse"; };
template <> struct SchemaName<ObsWebSocket::Protocol::SetSceneItemPrivateSettingsRequest> { static constexpr std::string_view value = "SetSceneItemPrivateSettingsRequest"; };

} // namespace rfl

namespace ObsWebSocket::Protocol {

template <>
struct FieldCatalogExtras<GetSceneItemIdRequest> {
	static constexpr std::array<FieldCatalogExtra, 1> entries = {{
		{.wireName = "searchOffset", .optionalBehavior = "0"},
	}};
};

template <>
struct FieldCatalogExtras<CreateSceneItemRequest> {
	static constexpr std::array<FieldCatalogExtra, 1> entries = {{
		{.wireName = "sceneItemEnabled", .optionalBehavior = "True"},
	}};
};

template <>
struct FieldCatalogExtras<DuplicateSceneItemRequest> {
	static constexpr std::array<FieldCatalogExtra, 3> entries = {{
		{.wireName = "destinationSceneName", .optionalBehavior = "From scene is assumed"},
		{.wireName = "destinationSceneUuid", .optionalBehavior = "From scene is assumed"},
		{.wireName = "destinationCanvasUuid", .hiddenFromCatalog = true},
	}};
};

template <>
struct FieldCatalogExtras<SetSceneItemIndexRequest> {
	static constexpr std::array<FieldCatalogExtra, 1> entries = {{
		{.wireName = "sceneItemIndex", .hasRestrictionsOverride = true, .restrictionsOverride = ">= 0"},
	}};
};

using GetSceneItemListProc = rfl::rpc::Procedure<"GetSceneItemList", GetSceneItemListRequest, GetSceneItemListResponse>;
template <>
struct RequestContract<GetSceneItemListProc> {
	static constexpr RequestContractMeta meta{
		.description = "Gets a list of all scene items in a scene.\n\nScenes only",
		.category = "scene items",
		.complexity = 3,
		.initialVersion = "5.0.0",
		.rpcVersion = -1,
	};
};

using GetGroupSceneItemListProc = rfl::rpc::Procedure<"GetGroupSceneItemList", GetGroupSceneItemListRequest, GetGroupSceneItemListResponse>;
template <>
struct RequestContract<GetGroupSceneItemListProc> {
	static constexpr RequestContractMeta meta{
		.description = "Basically GetSceneItemList, but for groups.\n\nUsing groups at all in OBS is discouraged, as they are very broken under the hood. Please use nested scenes instead.\n\nGroups only",
		.category = "scene items",
		.complexity = 3,
		.initialVersion = "5.0.0",
		.rpcVersion = -1,
	};
};

using GetSceneItemIdProc = rfl::rpc::Procedure<"GetSceneItemId", GetSceneItemIdRequest, GetSceneItemIdResponse>;
template <>
struct RequestContract<GetSceneItemIdProc> {
	static constexpr RequestContractMeta meta{
		.description = "Searches a scene for a source, and returns its id.\n\nScenes and Groups",
		.category = "scene items",
		.complexity = 3,
		.initialVersion = "5.0.0",
		.rpcVersion = -1,
	};
};

using GetSceneItemSourceProc = rfl::rpc::Procedure<"GetSceneItemSource", GetSceneItemSourceRequest, GetSceneItemSourceResponse>;
template <>
struct RequestContract<GetSceneItemSourceProc> {
	static constexpr RequestContractMeta meta{
		.description = "Gets the source associated with a scene item.",
		.category = "scene items",
		.complexity = 3,
		.initialVersion = "5.4.0",
		.rpcVersion = -1,
	};
};

using CreateSceneItemProc = rfl::rpc::Procedure<"CreateSceneItem", CreateSceneItemRequest, CreateSceneItemResponse>;
template <>
struct RequestContract<CreateSceneItemProc> {
	static constexpr RequestContractMeta meta{
		.description = "Creates a new scene item using a source.\n\nScenes only",
		.category = "scene items",
		.complexity = 3,
		.initialVersion = "5.0.0",
		.rpcVersion = -1,
	};
};

using RemoveSceneItemProc = rfl::rpc::Procedure<"RemoveSceneItem", RemoveSceneItemRequest, EmptyPayload>;
template <>
struct RequestContract<RemoveSceneItemProc> {
	static constexpr RequestContractMeta meta{
		.description = "Removes a scene item from a scene.\n\nScenes only",
		.category = "scene items",
		.complexity = 3,
		.initialVersion = "5.0.0",
		.rpcVersion = -1,
	};
};

using DuplicateSceneItemProc = rfl::rpc::Procedure<"DuplicateSceneItem", DuplicateSceneItemRequest, DuplicateSceneItemResponse>;
template <>
struct RequestContract<DuplicateSceneItemProc> {
	static constexpr RequestContractMeta meta{
		.description = "Duplicates a scene item, copying all transform and crop info.\n\nScenes only",
		.category = "scene items",
		.complexity = 3,
		.initialVersion = "5.0.0",
		.rpcVersion = -1,
	};
};

using GetSceneItemTransformProc = rfl::rpc::Procedure<"GetSceneItemTransform", GetSceneItemTransformRequest, GetSceneItemTransformResponse>;
template <>
struct RequestContract<GetSceneItemTransformProc> {
	static constexpr RequestContractMeta meta{
		.description = "Gets the transform and crop info of a scene item.\n\nScenes and Groups",
		.category = "scene items",
		.complexity = 3,
		.initialVersion = "5.0.0",
		.rpcVersion = -1,
	};
};

using SetSceneItemTransformProc = rfl::rpc::Procedure<"SetSceneItemTransform", SetSceneItemTransformRequest, EmptyPayload>;
template <>
struct RequestContract<SetSceneItemTransformProc> {
	static constexpr RequestContractMeta meta{
		.description = "Sets the transform and crop info of a scene item.",
		.category = "scene items",
		.complexity = 3,
		.initialVersion = "5.0.0",
		.rpcVersion = -1,
	};
};

using GetSceneItemEnabledProc = rfl::rpc::Procedure<"GetSceneItemEnabled", GetSceneItemEnabledRequest, GetSceneItemEnabledResponse>;
template <>
struct RequestContract<GetSceneItemEnabledProc> {
	static constexpr RequestContractMeta meta{
		.description = "Gets the enable state of a scene item.\n\nScenes and Groups",
		.category = "scene items",
		.complexity = 3,
		.initialVersion = "5.0.0",
		.rpcVersion = -1,
	};
};

using SetSceneItemEnabledProc = rfl::rpc::Procedure<"SetSceneItemEnabled", SetSceneItemEnabledRequest, EmptyPayload>;
template <>
struct RequestContract<SetSceneItemEnabledProc> {
	static constexpr RequestContractMeta meta{
		.description = "Sets the enable state of a scene item.\n\nScenes and Groups",
		.category = "scene items",
		.complexity = 3,
		.initialVersion = "5.0.0",
		.rpcVersion = -1,
	};
};

using GetSceneItemLockedProc = rfl::rpc::Procedure<"GetSceneItemLocked", GetSceneItemLockedRequest, GetSceneItemLockedResponse>;
template <>
struct RequestContract<GetSceneItemLockedProc> {
	static constexpr RequestContractMeta meta{
		.description = "Gets the lock state of a scene item.\n\nScenes and Groups",
		.category = "scene items",
		.complexity = 3,
		.initialVersion = "5.0.0",
		.rpcVersion = -1,
	};
};

using SetSceneItemLockedProc = rfl::rpc::Procedure<"SetSceneItemLocked", SetSceneItemLockedRequest, EmptyPayload>;
template <>
struct RequestContract<SetSceneItemLockedProc> {
	static constexpr RequestContractMeta meta{
		.description = "Sets the lock state of a scene item.\n\nScenes and Group",
		.category = "scene items",
		.complexity = 3,
		.initialVersion = "5.0.0",
		.rpcVersion = -1,
	};
};

using GetSceneItemIndexProc = rfl::rpc::Procedure<"GetSceneItemIndex", GetSceneItemIndexRequest, GetSceneItemIndexResponse>;
template <>
struct RequestContract<GetSceneItemIndexProc> {
	static constexpr RequestContractMeta meta{
		.description = "Gets the index position of a scene item in a scene.\n\nAn index of 0 is at the bottom of the source list in the UI.\n\nScenes and Groups",
		.category = "scene items",
		.complexity = 3,
		.initialVersion = "5.0.0",
		.rpcVersion = -1,
	};
};

using SetSceneItemIndexProc = rfl::rpc::Procedure<"SetSceneItemIndex", SetSceneItemIndexRequest, EmptyPayload>;
template <>
struct RequestContract<SetSceneItemIndexProc> {
	static constexpr RequestContractMeta meta{
		.description = "Sets the index position of a scene item in a scene.\n\nScenes and Groups",
		.category = "scene items",
		.complexity = 3,
		.initialVersion = "5.0.0",
		.rpcVersion = -1,
	};
};

using GetSceneItemBlendModeProc = rfl::rpc::Procedure<"GetSceneItemBlendMode", GetSceneItemBlendModeRequest, GetSceneItemBlendModeResponse>;
template <>
struct RequestContract<GetSceneItemBlendModeProc> {
	static constexpr RequestContractMeta meta{
		.description = "Gets the blend mode of a scene item.\n\nBlend modes:\n\n- `OBS_BLEND_NORMAL`\n- `OBS_BLEND_ADDITIVE`\n- `OBS_BLEND_SUBTRACT`\n- `OBS_BLEND_SCREEN`\n- `OBS_BLEND_MULTIPLY`\n- `OBS_BLEND_LIGHTEN`\n- `OBS_BLEND_DARKEN`\n\nScenes and Groups",
		.category = "scene items",
		.complexity = 2,
		.initialVersion = "5.0.0",
		.rpcVersion = -1,
	};
};

using SetSceneItemBlendModeProc = rfl::rpc::Procedure<"SetSceneItemBlendMode", SetSceneItemBlendModeRequest, EmptyPayload>;
template <>
struct RequestContract<SetSceneItemBlendModeProc> {
	static constexpr RequestContractMeta meta{
		.description = "Sets the blend mode of a scene item.\n\nScenes and Groups",
		.category = "scene items",
		.complexity = 2,
		.initialVersion = "5.0.0",
		.rpcVersion = -1,
	};
};

using GetSceneItemBlendMethodProc = rfl::rpc::Procedure<"GetSceneItemBlendMethod", GetSceneItemBlendMethodRequest, GetSceneItemBlendMethodResponse>;
template <>
struct RequestContract<GetSceneItemBlendMethodProc> {
	static constexpr RequestContractMeta meta{
		.description = "Gets the blend method of a scene item.\n\nBlend methods:\n\n- `OBS_BLEND_METHOD_DEFAULT`\n- `OBS_BLEND_METHOD_SRGB_OFF`\n\nScenes and Groups",
		.category = "scene items",
		.complexity = 2,
		.initialVersion = "5.8.0",
		.rpcVersion = -1,
	};
};

using SetSceneItemBlendMethodProc = rfl::rpc::Procedure<"SetSceneItemBlendMethod", SetSceneItemBlendMethodRequest, EmptyPayload>;
template <>
struct RequestContract<SetSceneItemBlendMethodProc> {
	static constexpr RequestContractMeta meta{
		.description = "Sets the blend method of a scene item.\n\nScenes and Groups",
		.category = "scene items",
		.complexity = 2,
		.initialVersion = "5.8.0",
		.rpcVersion = -1,
	};
};

using GetSceneItemPrivateSettingsProc = rfl::rpc::Procedure<"GetSceneItemPrivateSettings", GetSceneItemPrivateSettingsRequest, GetSceneItemPrivateSettingsResponse>;
using SetSceneItemPrivateSettingsProc = rfl::rpc::Procedure<"SetSceneItemPrivateSettings", SetSceneItemPrivateSettingsRequest, EmptyPayload>;
using SceneItemsRequestProcedures = rfl::rpc::Group<
	GetSceneItemListProc,
	GetGroupSceneItemListProc,
	GetSceneItemIdProc,
	GetSceneItemSourceProc,
	CreateSceneItemProc,
	RemoveSceneItemProc,
	DuplicateSceneItemProc,
	GetSceneItemTransformProc,
	SetSceneItemTransformProc,
	GetSceneItemEnabledProc,
	SetSceneItemEnabledProc,
	GetSceneItemLockedProc,
	SetSceneItemLockedProc,
	GetSceneItemIndexProc,
	SetSceneItemIndexProc,
	GetSceneItemBlendModeProc,
	SetSceneItemBlendModeProc,
	GetSceneItemBlendMethodProc,
	SetSceneItemBlendMethodProc
>;

using SceneItemsPrivateRequestProcedures = rfl::rpc::Group<
	GetSceneItemPrivateSettingsProc,
	SetSceneItemPrivateSettingsProc
>;

} // namespace ObsWebSocket::Protocol
