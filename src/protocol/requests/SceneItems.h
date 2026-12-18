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

#include <cstdint>
#include <optional>
#include <string>
#include <vector>

#include "../ObsProtocolEnums.h"
#include "../types/DynamicObject.h"
#include "../types/SceneItems.h"
#include "../types/SceneTransform.h"
#include "../types/Validation.h"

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
