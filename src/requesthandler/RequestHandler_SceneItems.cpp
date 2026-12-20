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

#include <rfl/Omittable.hpp>
#include <rfl/json/Raw.hpp>

#include "RequestHandler.h"
#include "rpc/Binding.h"
#include "../protocol/procedures/SceneItems.h"
#include "../utils/Json.h"
#include "../utils/Obs_ActionHelper.h"
#include "../utils/Obs_ArrayHelper.h"
#include "../utils/Obs_ObjectHelper.h"
#include "../utils/Obs_SearchHelper.h"

using namespace ObsWebSocket::Protocol;
using namespace ObsWebSocket::Rpc;

namespace {

struct TransformObjectProbe {
	rfl::Omittable<rfl::json::Raw> sceneItemTransform;
};

} // namespace

static RpcResult<GetSceneItemListResponse> Handle(Of<GetSceneItemListProc>, const GetSceneItemListRequest &req)
{
	auto scene = TryAcquireScene(req);
	if (!scene)
		return std::move(scene).error();

	return GetSceneItemListResponse{
		.sceneItems = Utils::Obs::ArrayHelper::GetSceneItemList(obs_scene_from_source(*scene)),
	};
}

static RpcResult<GetGroupSceneItemListResponse> Handle(Of<GetGroupSceneItemListProc>, const GetGroupSceneItemListRequest &req)
{
	auto scene = TryAcquireScene(req, OBS_WEBSOCKET_SCENE_FILTER_GROUP_ONLY);
	if (!scene)
		return std::move(scene).error();

	return GetGroupSceneItemListResponse{
		.sceneItems = Utils::Obs::ArrayHelper::GetSceneItemList(obs_group_from_source(*scene)),
	};
}

static RpcResult<GetSceneItemIdResponse> Handle(Of<GetSceneItemIdProc>, const GetSceneItemIdRequest &req)
{
	auto scene = TryAcquireScene2(req, OBS_WEBSOCKET_SCENE_FILTER_SCENE_OR_GROUP);
	if (!scene)
		return std::move(scene).error();

	const int offset = req.searchOffset.has_value() ? static_cast<int>(req.searchOffset->value()) : 0;

	OBSSceneItemAutoRelease item = Utils::Obs::SearchHelper::GetSceneItemByName(*scene, req.sourceName.value(), offset);
	if (!item)
		return RpcError{RequestStatus::ResourceNotFound,
				"No scene items were found in the specified scene by that name or offset."};

	return GetSceneItemIdResponse{
		.sceneItemId = obs_sceneitem_get_id(item),
	};
}

static RpcResult<GetSceneItemSourceResponse> Handle(Of<GetSceneItemSourceProc>, const GetSceneItemSourceRequest &req)
{
	auto sceneItem = TryAcquireSceneItem(req);
	if (!sceneItem)
		return std::move(sceneItem).error();

	OBSSource source = obs_sceneitem_get_source(*sceneItem);

	return GetSceneItemSourceResponse{
		.sourceName = obs_source_get_name(source),
		.sourceUuid = obs_source_get_uuid(source),
	};
}

static RpcResult<CreateSceneItemResponse> Handle(Of<CreateSceneItemProc>, const CreateSceneItemRequest &req)
{
	auto sceneSource = TryAcquireScene(req);
	if (!sceneSource)
		return std::move(sceneSource).error();

	OBSScene scene = obs_scene_from_source(*sceneSource);

	auto source = TryAcquireSource(req);
	if (!source)
		return std::move(source).error();

	if (*sceneSource == *source)
		return RpcError{RequestStatus::CannotAct, "You cannot create scene item of a scene within itself."};

	OBSSceneItemAutoRelease sceneItem =
		Utils::Obs::ActionHelper::CreateSceneItem(*source, scene, req.sceneItemEnabled.value_or(true));
	if (!sceneItem)
		return RpcError{RequestStatus::ResourceCreationFailed, "Failed to create the scene item."};

	return CreateSceneItemResponse{
		.sceneItemId = obs_sceneitem_get_id(sceneItem),
	};
}

static RpcResult<EmptyPayload> Handle(Of<RemoveSceneItemProc>, const RemoveSceneItemRequest &req)
{
	auto sceneItem = TryAcquireSceneItem(req);
	if (!sceneItem)
		return std::move(sceneItem).error();

	// Makes the UI log `User Removed source '[source]' from scene '(null)'`. This is not a problem, just a side effect.
	obs_sceneitem_remove(*sceneItem);

	return {};
}

static RpcResult<DuplicateSceneItemResponse> Handle(Of<DuplicateSceneItemProc>, const DuplicateSceneItemRequest &req)
{
	auto sceneItem = TryAcquireSceneItem(req);
	if (!sceneItem)
		return std::move(sceneItem).error();

	// Get destination scene
	obs_scene_t *destinationSceneRaw = nullptr;
	if (req.destinationSceneName.has_value() || req.destinationSceneUuid.has_value()) {
		auto destinationSceneSource = TryAcquireSource(
			OptionalStringPtr(req.destinationCanvasUuid), OptionalStringPtr(req.destinationSceneName),
			OptionalStringPtr(req.destinationSceneUuid), "destinationCanvasUuid", "destinationSceneName",
			"destinationSceneUuid");
		if (!destinationSceneSource)
			return std::move(destinationSceneSource).error();

		if (obs_source_get_type(*destinationSceneSource) != OBS_SOURCE_TYPE_SCENE)
			return RpcError{RequestStatus::InvalidResourceType, "The specified source is not a scene."};
		if (obs_source_is_group(*destinationSceneSource))
			return RpcError{RequestStatus::InvalidResourceType, "The specified source is not a scene. (Is group)"};

		destinationSceneRaw = obs_scene_get_ref(obs_scene_from_source(*destinationSceneSource));
	} else {
		destinationSceneRaw = obs_scene_get_ref(obs_sceneitem_get_scene(*sceneItem));
		if (!destinationSceneRaw)
			return RpcError{RequestStatus::RequestProcessingFailed,
					"Internal error: Failed to get ref for scene of scene item."};
	}

	OBSSceneAutoRelease destinationScene = destinationSceneRaw;

	if (obs_sceneitem_is_group(*sceneItem) && obs_sceneitem_get_scene(*sceneItem) == destinationScene)
		return RpcError{RequestStatus::ResourceCreationFailed, "Scenes may only have one instance of a group."};

	// Get scene item details
	OBSSource sceneItemSource = obs_sceneitem_get_source(*sceneItem);
	const bool sceneItemEnabled = obs_sceneitem_visible(*sceneItem);
	obs_transform_info sceneItemTransform;
	obs_sceneitem_crop sceneItemCrop;
	obs_sceneitem_get_info2(*sceneItem, &sceneItemTransform);
	obs_sceneitem_get_crop(*sceneItem, &sceneItemCrop);

	// Create the new item
	OBSSceneItemAutoRelease newSceneItem = Utils::Obs::ActionHelper::CreateSceneItem(
		sceneItemSource, destinationScene, sceneItemEnabled, &sceneItemTransform, &sceneItemCrop);
	if (!newSceneItem)
		return RpcError{RequestStatus::ResourceCreationFailed, "Failed to create the scene item."};

	return DuplicateSceneItemResponse{
		.sceneItemId = obs_sceneitem_get_id(newSceneItem),
	};
}

static RpcResult<GetSceneItemTransformResponse> Handle(Of<GetSceneItemTransformProc>, const GetSceneItemTransformRequest &req)
{
	auto sceneItem = TryAcquireSceneItem(req, OBS_WEBSOCKET_SCENE_FILTER_SCENE_OR_GROUP);
	if (!sceneItem)
		return std::move(sceneItem).error();

	return GetSceneItemTransformResponse{
		.sceneItemTransform = Utils::Obs::ObjectHelper::GetSceneItemTransform(*sceneItem),
	};
}

// Takes RequestContext solely to inspect `ctx.raw.RequestDataRaw` via TransformObjectProbe
// when no writable transform/crop fields were provided, distinguishing empty `{}` (403
// RequestFieldEmpty) from non-empty objects with no writable fields (504 CannotAct).
static RpcResult<EmptyPayload> Handle(Of<SetSceneItemTransformProc>, const SetSceneItemTransformRequest &req, const RequestContext &ctx)
{
	auto sceneItem = TryAcquireSceneItem(req, OBS_WEBSOCKET_SCENE_FILTER_SCENE_OR_GROUP);
	if (!sceneItem)
		return std::move(sceneItem).error();

	const SceneItemTransformPatch &patch = req.sceneItemTransform;

	bool transformChanged = false;
	bool cropChanged = false;
	obs_transform_info sceneItemTransform;
	obs_sceneitem_crop sceneItemCrop;
	obs_sceneitem_get_info2(*sceneItem, &sceneItemTransform);
	obs_sceneitem_get_crop(*sceneItem, &sceneItemCrop);

	OBSSource source = obs_sceneitem_get_source(*sceneItem);
	float sourceWidth = static_cast<float>(obs_source_get_width(source));
	float sourceHeight = static_cast<float>(obs_source_get_height(source));

	if (patch.positionX.has_value()) {
		sceneItemTransform.pos.x = static_cast<float>(patch.positionX->value());
		transformChanged = true;
	}
	if (patch.positionY.has_value()) {
		sceneItemTransform.pos.y = static_cast<float>(patch.positionY->value());
		transformChanged = true;
	}
	if (patch.rotation.has_value()) {
		sceneItemTransform.rot = static_cast<float>(patch.rotation->value());
		transformChanged = true;
	}
	if (patch.scaleX.has_value()) {
		float scaleX = static_cast<float>(*patch.scaleX);
		float finalWidth = scaleX * sourceWidth;
		if (!(finalWidth > -90001.0f && finalWidth < 90001.0f))
			return RpcError{RequestStatus::RequestFieldOutOfRange,
					"The field `scaleX` is too small or large for the current source resolution."};
		sceneItemTransform.scale.x = scaleX;
		transformChanged = true;
	}
	if (patch.scaleY.has_value()) {
		float scaleY = static_cast<float>(patch.scaleY->value());
		float finalHeight = scaleY * sourceHeight;
		if (!(finalHeight > -90001.0f && finalHeight < 90001.0f))
			return RpcError{RequestStatus::RequestFieldOutOfRange,
					"The field `scaleY` is too small or large for the current source resolution."};
		sceneItemTransform.scale.y = scaleY;
		transformChanged = true;
	}
	if (patch.alignment.has_value()) {
		sceneItemTransform.alignment = *patch.alignment;
		transformChanged = true;
	}
	if (patch.boundsType.has_value()) {
		sceneItemTransform.bounds_type = Utils::Json::FromProtocolBoundsType(*patch.boundsType);
		transformChanged = true;
	}
	if (patch.boundsAlignment.has_value()) {
		sceneItemTransform.bounds_alignment = *patch.boundsAlignment;
		transformChanged = true;
	}
	if (patch.boundsWidth.has_value()) {
		sceneItemTransform.bounds.x = static_cast<float>(patch.boundsWidth->value());
		transformChanged = true;
	}
	if (patch.boundsHeight.has_value()) {
		sceneItemTransform.bounds.y = static_cast<float>(patch.boundsHeight->value());
		transformChanged = true;
	}
	if (patch.cropLeft.has_value()) {
		sceneItemCrop.left = static_cast<int>(patch.cropLeft->value());
		cropChanged = true;
	}
	if (patch.cropRight.has_value()) {
		sceneItemCrop.right = static_cast<int>(patch.cropRight->value());
		cropChanged = true;
	}
	if (patch.cropTop.has_value()) {
		sceneItemCrop.top = static_cast<int>(patch.cropTop->value());
		cropChanged = true;
	}
	if (patch.cropBottom.has_value()) {
		sceneItemCrop.bottom = static_cast<int>(patch.cropBottom->value());
		cropChanged = true;
	}
	if (patch.cropToBounds.has_value()) {
		sceneItemTransform.crop_to_bounds = *patch.cropToBounds;
		transformChanged = true;
	}

	if (!transformChanged && !cropChanged) {
		// Distinguish empty `{}` (RequestFieldEmpty) from non-empty object with no writable fields (CannotAct)
		if (auto probe = rfl::json::read<TransformObjectProbe>(ctx.raw.RequestDataRaw);
		    probe && probe->sceneItemTransform.has_value() && IsRawJsonEmptyObject(probe->sceneItemTransform->str())) {
			return RpcError{RequestStatus::RequestFieldEmpty,
					"The field value of `sceneItemTransform` must not be empty."};
		}
		return RpcError{RequestStatus::CannotAct, "You have not provided any valid transform changes."};
	}

	if (transformChanged)
		obs_sceneitem_set_info2(*sceneItem, &sceneItemTransform);

	if (cropChanged)
		obs_sceneitem_set_crop(*sceneItem, &sceneItemCrop);

	return {};
}

static RpcResult<GetSceneItemEnabledResponse> Handle(Of<GetSceneItemEnabledProc>, const GetSceneItemEnabledRequest &req)
{
	auto sceneItem = TryAcquireSceneItem(req, OBS_WEBSOCKET_SCENE_FILTER_SCENE_OR_GROUP);
	if (!sceneItem)
		return std::move(sceneItem).error();

	return GetSceneItemEnabledResponse{
		.sceneItemEnabled = obs_sceneitem_visible(*sceneItem),
	};
}

static RpcResult<EmptyPayload> Handle(Of<SetSceneItemEnabledProc>, const SetSceneItemEnabledRequest &req)
{
	auto sceneItem = TryAcquireSceneItem(req, OBS_WEBSOCKET_SCENE_FILTER_SCENE_OR_GROUP);
	if (!sceneItem)
		return std::move(sceneItem).error();

	obs_sceneitem_set_visible(*sceneItem, req.sceneItemEnabled);

	return {};
}

static RpcResult<GetSceneItemLockedResponse> Handle(Of<GetSceneItemLockedProc>, const GetSceneItemLockedRequest &req)
{
	auto sceneItem = TryAcquireSceneItem(req, OBS_WEBSOCKET_SCENE_FILTER_SCENE_OR_GROUP);
	if (!sceneItem)
		return std::move(sceneItem).error();

	return GetSceneItemLockedResponse{
		.sceneItemLocked = obs_sceneitem_locked(*sceneItem),
	};
}

static RpcResult<EmptyPayload> Handle(Of<SetSceneItemLockedProc>, const SetSceneItemLockedRequest &req)
{
	auto sceneItem = TryAcquireSceneItem(req, OBS_WEBSOCKET_SCENE_FILTER_SCENE_OR_GROUP);
	if (!sceneItem)
		return std::move(sceneItem).error();

	obs_sceneitem_set_locked(*sceneItem, req.sceneItemLocked);

	return {};
}

static RpcResult<GetSceneItemIndexResponse> Handle(Of<GetSceneItemIndexProc>, const GetSceneItemIndexRequest &req)
{
	auto sceneItem = TryAcquireSceneItem(req, OBS_WEBSOCKET_SCENE_FILTER_SCENE_OR_GROUP);
	if (!sceneItem)
		return std::move(sceneItem).error();

	return GetSceneItemIndexResponse{
		.sceneItemIndex = obs_sceneitem_get_order_position(*sceneItem),
	};
}

static RpcResult<EmptyPayload> Handle(Of<SetSceneItemIndexProc>, const SetSceneItemIndexRequest &req)
{
	auto sceneItem = TryAcquireSceneItem(req, OBS_WEBSOCKET_SCENE_FILTER_SCENE_OR_GROUP);
	if (!sceneItem)
		return std::move(sceneItem).error();

	obs_sceneitem_set_order_position(*sceneItem, static_cast<int>(req.sceneItemIndex.value()));

	return {};
}

static RpcResult<GetSceneItemBlendModeResponse> Handle(Of<GetSceneItemBlendModeProc>, const GetSceneItemBlendModeRequest &req)
{
	auto sceneItem = TryAcquireSceneItem(req, OBS_WEBSOCKET_SCENE_FILTER_SCENE_OR_GROUP);
	if (!sceneItem)
		return std::move(sceneItem).error();

	return GetSceneItemBlendModeResponse{
		.sceneItemBlendMode = Utils::Json::ToProtocolBlendingType(obs_sceneitem_get_blending_mode(*sceneItem)),
	};
}

static RpcResult<EmptyPayload> Handle(Of<SetSceneItemBlendModeProc>, const SetSceneItemBlendModeRequest &req)
{
	auto sceneItem = TryAcquireSceneItem(req, OBS_WEBSOCKET_SCENE_FILTER_SCENE_OR_GROUP);
	if (!sceneItem)
		return std::move(sceneItem).error();

	obs_sceneitem_set_blending_mode(*sceneItem, Utils::Json::FromProtocolBlendingType(req.sceneItemBlendMode));

	return {};
}

static RpcResult<GetSceneItemBlendMethodResponse> Handle(Of<GetSceneItemBlendMethodProc>,
							 const GetSceneItemBlendMethodRequest &req)
{
	auto sceneItem = TryAcquireSceneItem(req, OBS_WEBSOCKET_SCENE_FILTER_SCENE_OR_GROUP);
	if (!sceneItem)
		return std::move(sceneItem).error();

	return GetSceneItemBlendMethodResponse{
		.sceneItemBlendMethod = Utils::Json::ToProtocolBlendingMethod(obs_sceneitem_get_blending_method(*sceneItem)),
	};
}

static RpcResult<EmptyPayload> Handle(Of<SetSceneItemBlendMethodProc>, const SetSceneItemBlendMethodRequest &req)
{
	auto sceneItem = TryAcquireSceneItem(req, OBS_WEBSOCKET_SCENE_FILTER_SCENE_OR_GROUP);
	if (!sceneItem)
		return std::move(sceneItem).error();

	obs_sceneitem_set_blending_method(*sceneItem, Utils::Json::FromProtocolBlendingMethod(req.sceneItemBlendMethod));
	return {};
}

// Intentionally undocumented
static RpcResult<GetSceneItemPrivateSettingsResponse> Handle(Of<GetSceneItemPrivateSettingsProc>,
							     const GetSceneItemPrivateSettingsRequest &req)
{
	auto sceneItem = TryAcquireSceneItem(req, OBS_WEBSOCKET_SCENE_FILTER_SCENE_OR_GROUP);
	if (!sceneItem)
		return std::move(sceneItem).error();

	OBSDataAutoRelease privateSettings = obs_sceneitem_get_private_settings(*sceneItem);

	return GetSceneItemPrivateSettingsResponse{
		.sceneItemSettings = Utils::Json::ObsDataToRawJson(privateSettings),
	};
}

// Intentionally undocumented
static RpcResult<EmptyPayload> Handle(Of<SetSceneItemPrivateSettingsProc>, const SetSceneItemPrivateSettingsRequest &req)
{
	auto sceneItem = TryAcquireSceneItem(req, OBS_WEBSOCKET_SCENE_FILTER_SCENE_OR_GROUP);
	if (!sceneItem)
		return std::move(sceneItem).error();

	OBSDataAutoRelease privateSettings = obs_sceneitem_get_private_settings(*sceneItem);
	OBSDataAutoRelease newSettings = Utils::Json::RawJsonToObsData(req.sceneItemSettings);

	// Always overlays to prevent destroying internal scene item data unintentionally
	obs_data_apply(privateSettings, newSettings);

	return {};
}

OBS_BIND_CATEGORY(SceneItems, SceneItemsRequestProcedures, SceneItemsPrivateRequestProcedures)
