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
#include <rfl/rpc/Types.hpp>

#include "../ObsProtocolEnums.h"
#include "../types/DynamicObject.h"
#include "../types/EmptyPayload.h"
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

using GetSceneItemListProc = rfl::rpc::Procedure<"GetSceneItemList", GetSceneItemListRequest, GetSceneItemListResponse>;
using GetGroupSceneItemListProc = rfl::rpc::Procedure<"GetGroupSceneItemList", GetGroupSceneItemListRequest, GetGroupSceneItemListResponse>;
using GetSceneItemIdProc = rfl::rpc::Procedure<"GetSceneItemId", GetSceneItemIdRequest, GetSceneItemIdResponse>;
using GetSceneItemSourceProc = rfl::rpc::Procedure<"GetSceneItemSource", GetSceneItemSourceRequest, GetSceneItemSourceResponse>;
using CreateSceneItemProc = rfl::rpc::Procedure<"CreateSceneItem", CreateSceneItemRequest, CreateSceneItemResponse>;
using RemoveSceneItemProc = rfl::rpc::Procedure<"RemoveSceneItem", RemoveSceneItemRequest, EmptyPayload>;
using DuplicateSceneItemProc = rfl::rpc::Procedure<"DuplicateSceneItem", DuplicateSceneItemRequest, DuplicateSceneItemResponse>;
using GetSceneItemTransformProc = rfl::rpc::Procedure<"GetSceneItemTransform", GetSceneItemTransformRequest, GetSceneItemTransformResponse>;
using SetSceneItemTransformProc = rfl::rpc::Procedure<"SetSceneItemTransform", SetSceneItemTransformRequest, EmptyPayload>;
using GetSceneItemEnabledProc = rfl::rpc::Procedure<"GetSceneItemEnabled", GetSceneItemEnabledRequest, GetSceneItemEnabledResponse>;
using SetSceneItemEnabledProc = rfl::rpc::Procedure<"SetSceneItemEnabled", SetSceneItemEnabledRequest, EmptyPayload>;
using GetSceneItemLockedProc = rfl::rpc::Procedure<"GetSceneItemLocked", GetSceneItemLockedRequest, GetSceneItemLockedResponse>;
using SetSceneItemLockedProc = rfl::rpc::Procedure<"SetSceneItemLocked", SetSceneItemLockedRequest, EmptyPayload>;
using GetSceneItemIndexProc = rfl::rpc::Procedure<"GetSceneItemIndex", GetSceneItemIndexRequest, GetSceneItemIndexResponse>;
using SetSceneItemIndexProc = rfl::rpc::Procedure<"SetSceneItemIndex", SetSceneItemIndexRequest, EmptyPayload>;
using GetSceneItemBlendModeProc = rfl::rpc::Procedure<"GetSceneItemBlendMode", GetSceneItemBlendModeRequest, GetSceneItemBlendModeResponse>;
using SetSceneItemBlendModeProc = rfl::rpc::Procedure<"SetSceneItemBlendMode", SetSceneItemBlendModeRequest, EmptyPayload>;
using GetSceneItemBlendMethodProc = rfl::rpc::Procedure<"GetSceneItemBlendMethod", GetSceneItemBlendMethodRequest, GetSceneItemBlendMethodResponse>;
using SetSceneItemBlendMethodProc = rfl::rpc::Procedure<"SetSceneItemBlendMethod", SetSceneItemBlendMethodRequest, EmptyPayload>;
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
