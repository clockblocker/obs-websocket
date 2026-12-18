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

#include <rfl/Flatten.hpp>

#include "../ObsProtocolEnums.h"
#include "../types/DynamicObject.h"
#include "../types/SceneItems.h"
#include "../types/SceneTransform.h"
#include "../types/Selectors.h"
#include "../types/Validation.h"

namespace ObsWebSocket::Protocol {

using GetSceneItemListRequest = SceneSelector;

struct GetSceneItemListResponse {
	std::vector<SceneItemEntry> sceneItems;
};

using GetGroupSceneItemListRequest = SceneSelector;

struct GetGroupSceneItemListResponse {
	std::vector<SceneItemEntry> sceneItems;
};

struct GetSceneItemIdRequest {
	rfl::Flatten<SceneSelector> scene;
	NonEmptyString sourceName;
	std::optional<SearchOffset> searchOffset;
};

struct GetSceneItemIdResponse {
	int64_t sceneItemId = 0;
};

using GetSceneItemSourceRequest = SceneItemSelector;

struct GetSceneItemSourceResponse {
	std::string sourceName;
	std::string sourceUuid;
};

struct CreateSceneItemRequest {
	rfl::Flatten<SceneSelector> scene;
	std::optional<NonEmptyString> sourceName;
	std::optional<NonEmptyString> sourceUuid;
	std::optional<bool> sceneItemEnabled;
};

struct CreateSceneItemResponse {
	int64_t sceneItemId = 0;
};

using RemoveSceneItemRequest = SceneItemSelector;

struct DuplicateSceneItemRequest {
	rfl::Flatten<SceneItemSelector> sceneItem;
	std::optional<NonEmptyString> destinationSceneName;
	std::optional<NonEmptyString> destinationSceneUuid;
	std::optional<NonEmptyString> destinationCanvasUuid;
};

struct DuplicateSceneItemResponse {
	int64_t sceneItemId = 0;
};

using GetSceneItemTransformRequest = SceneItemSelector;

struct GetSceneItemTransformResponse {
	SceneItemTransform sceneItemTransform;
};

struct SetSceneItemTransformRequest {
	rfl::Flatten<SceneItemSelector> sceneItem;
	SceneItemTransformPatch sceneItemTransform;
};

using GetSceneItemEnabledRequest = SceneItemSelector;

struct GetSceneItemEnabledResponse {
	bool sceneItemEnabled = false;
};

struct SetSceneItemEnabledRequest {
	rfl::Flatten<SceneItemSelector> sceneItem;
	bool sceneItemEnabled = false;
};

using GetSceneItemLockedRequest = SceneItemSelector;

struct GetSceneItemLockedResponse {
	bool sceneItemLocked = false;
};

struct SetSceneItemLockedRequest {
	rfl::Flatten<SceneItemSelector> sceneItem;
	bool sceneItemLocked = false;
};

using GetSceneItemIndexRequest = SceneItemSelector;

struct GetSceneItemIndexResponse {
	int sceneItemIndex = 0;
};

struct SetSceneItemIndexRequest {
	rfl::Flatten<SceneItemSelector> sceneItem;
	SceneItemIndex sceneItemIndex;
};

using GetSceneItemBlendModeRequest = SceneItemSelector;

struct GetSceneItemBlendModeResponse {
	ObsBlendingType sceneItemBlendMode = ObsBlendingType::OBS_BLEND_NORMAL;
};

struct SetSceneItemBlendModeRequest {
	rfl::Flatten<SceneItemSelector> sceneItem;
	ObsBlendingType sceneItemBlendMode;
};

using GetSceneItemBlendMethodRequest = SceneItemSelector;

struct GetSceneItemBlendMethodResponse {
	ObsBlendingMethod sceneItemBlendMethod = ObsBlendingMethod::OBS_BLEND_METHOD_DEFAULT;
};

struct SetSceneItemBlendMethodRequest {
	rfl::Flatten<SceneItemSelector> sceneItem;
	ObsBlendingMethod sceneItemBlendMethod;
};

/// Intentionally undocumented private settings request.
using GetSceneItemPrivateSettingsRequest = SceneItemSelector;

struct GetSceneItemPrivateSettingsResponse {
	RawJsonObject sceneItemSettings = MakeEmptyRawJsonObject();
};

/// Intentionally undocumented private settings request.
struct SetSceneItemPrivateSettingsRequest {
	rfl::Flatten<SceneItemSelector> sceneItem;
	RawJsonObject sceneItemSettings;
};

} // namespace ObsWebSocket::Protocol
