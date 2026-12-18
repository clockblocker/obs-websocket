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
#include "rpc/TypedRequest.h"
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

static RequestResult Handle(Of<GetSceneItemListProc>, const Request &request)
{
	RequestStatus::RequestStatus statusCode;
	std::string comment;
	auto req = ParseRequest<GetSceneItemListRequest>(request, statusCode, comment);
	if (!req)
		return RequestResult::Error(statusCode, comment);

	OBSSourceAutoRelease scene = AcquireScene(*req, statusCode, comment);
	if (!scene)
		return RequestResult::Error(statusCode, comment);

	GetSceneItemListResponse resp{
		.sceneItems = Utils::Obs::ArrayHelper::GetSceneItemList(obs_scene_from_source(scene)),
	};
	return MakeResponse(resp);
}

static RequestResult Handle(Of<GetGroupSceneItemListProc>, const Request &request)
{
	RequestStatus::RequestStatus statusCode;
	std::string comment;
	auto req = ParseRequest<GetGroupSceneItemListRequest>(request, statusCode, comment);
	if (!req)
		return RequestResult::Error(statusCode, comment);

	OBSSourceAutoRelease scene = AcquireScene(*req, statusCode, comment, OBS_WEBSOCKET_SCENE_FILTER_GROUP_ONLY);
	if (!scene)
		return RequestResult::Error(statusCode, comment);

	GetGroupSceneItemListResponse resp{
		.sceneItems = Utils::Obs::ArrayHelper::GetSceneItemList(obs_group_from_source(scene)),
	};
	return MakeResponse(resp);
}

static RequestResult Handle(Of<GetSceneItemIdProc>, const Request &request)
{
	RequestStatus::RequestStatus statusCode;
	std::string comment;
	auto req = ParseRequest<GetSceneItemIdRequest>(request, statusCode, comment);
	if (!req)
		return RequestResult::Error(statusCode, comment);

	OBSSceneAutoRelease scene = AcquireScene2(*req, statusCode, comment, OBS_WEBSOCKET_SCENE_FILTER_SCENE_OR_GROUP);
	if (!scene)
		return RequestResult::Error(statusCode, comment);

	const int offset = req->searchOffset.has_value() ? static_cast<int>(req->searchOffset->value()) : 0;

	OBSSceneItemAutoRelease item = Utils::Obs::SearchHelper::GetSceneItemByName(scene, req->sourceName.value(), offset);
	if (!item)
		return RequestResult::Error(RequestStatus::ResourceNotFound,
					    "No scene items were found in the specified scene by that name or offset.");

	GetSceneItemIdResponse resp{
		.sceneItemId = obs_sceneitem_get_id(item),
	};
	return MakeResponse(resp);
}

static RequestResult Handle(Of<GetSceneItemSourceProc>, const Request &request)
{
	RequestStatus::RequestStatus statusCode;
	std::string comment;
	auto req = ParseRequest<GetSceneItemSourceRequest>(request, statusCode, comment);
	if (!req)
		return RequestResult::Error(statusCode, comment);

	OBSSceneItemAutoRelease sceneItem = AcquireSceneItem(*req, statusCode, comment);
	if (!sceneItem)
		return RequestResult::Error(statusCode, comment);

	OBSSource source = obs_sceneitem_get_source(sceneItem);

	GetSceneItemSourceResponse resp{
		.sourceName = obs_source_get_name(source),
		.sourceUuid = obs_source_get_uuid(source),
	};
	return MakeResponse(resp);
}

static RequestResult Handle(Of<CreateSceneItemProc>, const Request &request)
{
	RequestStatus::RequestStatus statusCode;
	std::string comment;
	auto req = ParseRequest<CreateSceneItemRequest>(request, statusCode, comment);
	if (!req)
		return RequestResult::Error(statusCode, comment);

	OBSSourceAutoRelease sceneSource = AcquireScene(*req, statusCode, comment);
	if (!sceneSource)
		return RequestResult::Error(statusCode, comment);

	OBSScene scene = obs_scene_from_source(sceneSource);

	OBSSourceAutoRelease source = AcquireSource(*req, statusCode, comment);
	if (!source)
		return RequestResult::Error(statusCode, comment);

	if (sceneSource == source)
		return RequestResult::Error(RequestStatus::CannotAct, "You cannot create scene item of a scene within itself.");

	const bool sceneItemEnabled = req->sceneItemEnabled.value_or(true);

	OBSSceneItemAutoRelease sceneItem = Utils::Obs::ActionHelper::CreateSceneItem(source, scene, sceneItemEnabled);
	if (!sceneItem)
		return RequestResult::Error(RequestStatus::ResourceCreationFailed, "Failed to create the scene item.");

	CreateSceneItemResponse resp{
		.sceneItemId = obs_sceneitem_get_id(sceneItem),
	};
	return MakeResponse(resp);
}

static RequestResult Handle(Of<RemoveSceneItemProc>, const Request &request)
{
	RequestStatus::RequestStatus statusCode;
	std::string comment;
	auto req = ParseRequest<RemoveSceneItemRequest>(request, statusCode, comment);
	if (!req)
		return RequestResult::Error(statusCode, comment);

	OBSSceneItemAutoRelease sceneItem = AcquireSceneItem(*req, statusCode, comment);
	if (!sceneItem)
		return RequestResult::Error(statusCode, comment);

	// Makes the UI log `User Removed source '[source]' from scene '(null)'`. This is not a problem, just a side effect.
	obs_sceneitem_remove(sceneItem);

	return RequestResult::Success();
}

static RequestResult Handle(Of<DuplicateSceneItemProc>, const Request &request)
{
	RequestStatus::RequestStatus statusCode;
	std::string comment;
	auto req = ParseRequest<DuplicateSceneItemRequest>(request, statusCode, comment);
	if (!req)
		return RequestResult::Error(statusCode, comment);

	OBSSceneItemAutoRelease sceneItem = AcquireSceneItem(*req, statusCode, comment);
	if (!sceneItem)
		return RequestResult::Error(statusCode, comment);

	// Get destination scene
	obs_scene_t *destinationScene;
	if (req->destinationSceneName.has_value() || req->destinationSceneUuid.has_value()) {
		OBSSourceAutoRelease destinationSceneSource = Request::AcquireSource(
			OptionalStringPtr(req->destinationCanvasUuid), OptionalStringPtr(req->destinationSceneName),
			OptionalStringPtr(req->destinationSceneUuid), "destinationCanvasUuid", "destinationSceneName",
			"destinationSceneUuid", statusCode, comment);
		if (!destinationSceneSource)
			return RequestResult::Error(statusCode, comment);

		if (obs_source_get_type(destinationSceneSource) != OBS_SOURCE_TYPE_SCENE)
			return RequestResult::Error(RequestStatus::InvalidResourceType, "The specified source is not a scene.");
		if (obs_source_is_group(destinationSceneSource))
			return RequestResult::Error(RequestStatus::InvalidResourceType,
						    "The specified source is not a scene. (Is group)");

		destinationScene = obs_scene_get_ref(obs_scene_from_source(destinationSceneSource));
	} else {
		destinationScene = obs_scene_get_ref(obs_sceneitem_get_scene(sceneItem));
		if (!destinationScene)
			return RequestResult::Error(RequestStatus::RequestProcessingFailed,
						    "Internal error: Failed to get ref for scene of scene item.");
	}

	if (obs_sceneitem_is_group(sceneItem) && obs_sceneitem_get_scene(sceneItem) == destinationScene) {
		obs_scene_release(destinationScene);
		return RequestResult::Error(RequestStatus::ResourceCreationFailed, "Scenes may only have one instance of a group.");
	}

	// Get scene item details
	OBSSource sceneItemSource = obs_sceneitem_get_source(sceneItem);
	bool sceneItemEnabled = obs_sceneitem_visible(sceneItem);
	obs_transform_info sceneItemTransform;
	obs_sceneitem_crop sceneItemCrop;
	obs_sceneitem_get_info2(sceneItem, &sceneItemTransform);
	obs_sceneitem_get_crop(sceneItem, &sceneItemCrop);

	// Create the new item
	OBSSceneItemAutoRelease newSceneItem = Utils::Obs::ActionHelper::CreateSceneItem(
		sceneItemSource, destinationScene, sceneItemEnabled, &sceneItemTransform, &sceneItemCrop);
	obs_scene_release(destinationScene);
	if (!newSceneItem)
		return RequestResult::Error(RequestStatus::ResourceCreationFailed, "Failed to create the scene item.");

	DuplicateSceneItemResponse resp{
		.sceneItemId = obs_sceneitem_get_id(newSceneItem),
	};
	return MakeResponse(resp);
}

static RequestResult Handle(Of<GetSceneItemTransformProc>, const Request &request)
{
	RequestStatus::RequestStatus statusCode;
	std::string comment;
	auto req = ParseRequest<GetSceneItemTransformRequest>(request, statusCode, comment);
	if (!req)
		return RequestResult::Error(statusCode, comment);

	OBSSceneItemAutoRelease sceneItem =
		AcquireSceneItem(*req, statusCode, comment, OBS_WEBSOCKET_SCENE_FILTER_SCENE_OR_GROUP);
	if (!sceneItem)
		return RequestResult::Error(statusCode, comment);

	GetSceneItemTransformResponse resp{
		.sceneItemTransform = Utils::Obs::ObjectHelper::GetSceneItemTransform(sceneItem),
	};
	return MakeResponse(resp);
}

static RequestResult Handle(Of<SetSceneItemTransformProc>, const Request &request)
{
	RequestStatus::RequestStatus statusCode;
	std::string comment;
	auto req = ParseRequest<SetSceneItemTransformRequest>(request, statusCode, comment);
	if (!req)
		return RequestResult::Error(statusCode, comment);

	OBSSceneItemAutoRelease sceneItem =
		AcquireSceneItem(*req, statusCode, comment, OBS_WEBSOCKET_SCENE_FILTER_SCENE_OR_GROUP);
	if (!sceneItem)
		return RequestResult::Error(statusCode, comment);

	const SceneItemTransformPatch &patch = req->sceneItemTransform;

	bool transformChanged = false;
	bool cropChanged = false;
	obs_transform_info sceneItemTransform;
	obs_sceneitem_crop sceneItemCrop;
	obs_sceneitem_get_info2(sceneItem, &sceneItemTransform);
	obs_sceneitem_get_crop(sceneItem, &sceneItemCrop);

	OBSSource source = obs_sceneitem_get_source(sceneItem);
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
			return RequestResult::Error(RequestStatus::RequestFieldOutOfRange,
						    "The field `scaleX` is too small or large for the current source resolution.");
		sceneItemTransform.scale.x = scaleX;
		transformChanged = true;
	}
	if (patch.scaleY.has_value()) {
		float scaleY = static_cast<float>(patch.scaleY->value());
		float finalHeight = scaleY * sourceHeight;
		if (!(finalHeight > -90001.0f && finalHeight < 90001.0f))
			return RequestResult::Error(RequestStatus::RequestFieldOutOfRange,
						    "The field `scaleY` is too small or large for the current source resolution.");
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
		if (auto probe = rfl::json::read<TransformObjectProbe>(request.RequestDataRaw);
		    probe && probe->sceneItemTransform.has_value() && IsRawJsonEmptyObject(probe->sceneItemTransform->str())) {
			return RequestResult::Error(RequestStatus::RequestFieldEmpty,
						    "The field value of `sceneItemTransform` must not be empty.");
		}
		return RequestResult::Error(RequestStatus::CannotAct, "You have not provided any valid transform changes.");
	}

	if (transformChanged)
		obs_sceneitem_set_info2(sceneItem, &sceneItemTransform);

	if (cropChanged)
		obs_sceneitem_set_crop(sceneItem, &sceneItemCrop);

	return RequestResult::Success();
}

static RequestResult Handle(Of<GetSceneItemEnabledProc>, const Request &request)
{
	RequestStatus::RequestStatus statusCode;
	std::string comment;
	auto req = ParseRequest<GetSceneItemEnabledRequest>(request, statusCode, comment);
	if (!req)
		return RequestResult::Error(statusCode, comment);

	OBSSceneItemAutoRelease sceneItem =
		AcquireSceneItem(*req, statusCode, comment, OBS_WEBSOCKET_SCENE_FILTER_SCENE_OR_GROUP);
	if (!sceneItem)
		return RequestResult::Error(statusCode, comment);

	GetSceneItemEnabledResponse resp{
		.sceneItemEnabled = obs_sceneitem_visible(sceneItem),
	};
	return MakeResponse(resp);
}

static RequestResult Handle(Of<SetSceneItemEnabledProc>, const Request &request)
{
	RequestStatus::RequestStatus statusCode;
	std::string comment;
	auto req = ParseRequest<SetSceneItemEnabledRequest>(request, statusCode, comment);
	if (!req)
		return RequestResult::Error(statusCode, comment);

	OBSSceneItemAutoRelease sceneItem =
		AcquireSceneItem(*req, statusCode, comment, OBS_WEBSOCKET_SCENE_FILTER_SCENE_OR_GROUP);
	if (!sceneItem)
		return RequestResult::Error(statusCode, comment);

	obs_sceneitem_set_visible(sceneItem, req->sceneItemEnabled);

	return RequestResult::Success();
}

static RequestResult Handle(Of<GetSceneItemLockedProc>, const Request &request)
{
	RequestStatus::RequestStatus statusCode;
	std::string comment;
	auto req = ParseRequest<GetSceneItemLockedRequest>(request, statusCode, comment);
	if (!req)
		return RequestResult::Error(statusCode, comment);

	OBSSceneItemAutoRelease sceneItem =
		AcquireSceneItem(*req, statusCode, comment, OBS_WEBSOCKET_SCENE_FILTER_SCENE_OR_GROUP);
	if (!sceneItem)
		return RequestResult::Error(statusCode, comment);

	GetSceneItemLockedResponse resp{
		.sceneItemLocked = obs_sceneitem_locked(sceneItem),
	};
	return MakeResponse(resp);
}

static RequestResult Handle(Of<SetSceneItemLockedProc>, const Request &request)
{
	RequestStatus::RequestStatus statusCode;
	std::string comment;
	auto req = ParseRequest<SetSceneItemLockedRequest>(request, statusCode, comment);
	if (!req)
		return RequestResult::Error(statusCode, comment);

	OBSSceneItemAutoRelease sceneItem =
		AcquireSceneItem(*req, statusCode, comment, OBS_WEBSOCKET_SCENE_FILTER_SCENE_OR_GROUP);
	if (!sceneItem)
		return RequestResult::Error(statusCode, comment);

	obs_sceneitem_set_locked(sceneItem, req->sceneItemLocked);

	return RequestResult::Success();
}

static RequestResult Handle(Of<GetSceneItemIndexProc>, const Request &request)
{
	RequestStatus::RequestStatus statusCode;
	std::string comment;
	auto req = ParseRequest<GetSceneItemIndexRequest>(request, statusCode, comment);
	if (!req)
		return RequestResult::Error(statusCode, comment);

	OBSSceneItemAutoRelease sceneItem =
		AcquireSceneItem(*req, statusCode, comment, OBS_WEBSOCKET_SCENE_FILTER_SCENE_OR_GROUP);
	if (!sceneItem)
		return RequestResult::Error(statusCode, comment);

	GetSceneItemIndexResponse resp{
		.sceneItemIndex = obs_sceneitem_get_order_position(sceneItem),
	};
	return MakeResponse(resp);
}

static RequestResult Handle(Of<SetSceneItemIndexProc>, const Request &request)
{
	RequestStatus::RequestStatus statusCode;
	std::string comment;
	auto req = ParseRequest<SetSceneItemIndexRequest>(request, statusCode, comment);
	if (!req)
		return RequestResult::Error(statusCode, comment);

	OBSSceneItemAutoRelease sceneItem =
		AcquireSceneItem(*req, statusCode, comment, OBS_WEBSOCKET_SCENE_FILTER_SCENE_OR_GROUP);
	if (!sceneItem)
		return RequestResult::Error(statusCode, comment);

	obs_sceneitem_set_order_position(sceneItem, static_cast<int>(req->sceneItemIndex.value()));

	return RequestResult::Success();
}

static RequestResult Handle(Of<GetSceneItemBlendModeProc>, const Request &request)
{
	RequestStatus::RequestStatus statusCode;
	std::string comment;
	auto req = ParseRequest<GetSceneItemBlendModeRequest>(request, statusCode, comment);
	if (!req)
		return RequestResult::Error(statusCode, comment);

	OBSSceneItemAutoRelease sceneItem =
		AcquireSceneItem(*req, statusCode, comment, OBS_WEBSOCKET_SCENE_FILTER_SCENE_OR_GROUP);
	if (!sceneItem)
		return RequestResult::Error(statusCode, comment);

	GetSceneItemBlendModeResponse resp{
		.sceneItemBlendMode = Utils::Json::ToProtocolBlendingType(obs_sceneitem_get_blending_mode(sceneItem)),
	};
	return MakeResponse(resp);
}

static RequestResult Handle(Of<SetSceneItemBlendModeProc>, const Request &request)
{
	RequestStatus::RequestStatus statusCode;
	std::string comment;
	auto req = ParseRequest<SetSceneItemBlendModeRequest>(request, statusCode, comment);
	if (!req)
		return RequestResult::Error(statusCode, comment);

	OBSSceneItemAutoRelease sceneItem =
		AcquireSceneItem(*req, statusCode, comment, OBS_WEBSOCKET_SCENE_FILTER_SCENE_OR_GROUP);
	if (!sceneItem)
		return RequestResult::Error(statusCode, comment);

	obs_sceneitem_set_blending_mode(sceneItem, Utils::Json::FromProtocolBlendingType(req->sceneItemBlendMode));

	return RequestResult::Success();
}

static RequestResult Handle(Of<GetSceneItemBlendMethodProc>, const Request &request)
{
	RequestStatus::RequestStatus statusCode;
	std::string comment;
	auto req = ParseRequest<GetSceneItemBlendMethodRequest>(request, statusCode, comment);
	if (!req)
		return RequestResult::Error(statusCode, comment);

	OBSSceneItemAutoRelease sceneItem =
		AcquireSceneItem(*req, statusCode, comment, OBS_WEBSOCKET_SCENE_FILTER_SCENE_OR_GROUP);
	if (!sceneItem)
		return RequestResult::Error(statusCode, comment);

	GetSceneItemBlendMethodResponse resp{
		.sceneItemBlendMethod = Utils::Json::ToProtocolBlendingMethod(obs_sceneitem_get_blending_method(sceneItem)),
	};
	return MakeResponse(resp);
}

static RequestResult Handle(Of<SetSceneItemBlendMethodProc>, const Request &request)
{
	RequestStatus::RequestStatus statusCode;
	std::string comment;
	auto req = ParseRequest<SetSceneItemBlendMethodRequest>(request, statusCode, comment);
	if (!req)
		return RequestResult::Error(statusCode, comment);

	OBSSceneItemAutoRelease sceneItem =
		AcquireSceneItem(*req, statusCode, comment, OBS_WEBSOCKET_SCENE_FILTER_SCENE_OR_GROUP);
	if (!sceneItem)
		return RequestResult::Error(statusCode, comment);

	obs_sceneitem_set_blending_method(sceneItem, Utils::Json::FromProtocolBlendingMethod(req->sceneItemBlendMethod));

	return RequestResult::Success();
}

// Intentionally undocumented
static RequestResult Handle(Of<GetSceneItemPrivateSettingsProc>, const Request &request)
{
	RequestStatus::RequestStatus statusCode;
	std::string comment;
	auto req = ParseRequest<GetSceneItemPrivateSettingsRequest>(request, statusCode, comment);
	if (!req)
		return RequestResult::Error(statusCode, comment);

	OBSSceneItemAutoRelease sceneItem =
		AcquireSceneItem(*req, statusCode, comment, OBS_WEBSOCKET_SCENE_FILTER_SCENE_OR_GROUP);
	if (!sceneItem)
		return RequestResult::Error(statusCode, comment);

	OBSDataAutoRelease privateSettings = obs_sceneitem_get_private_settings(sceneItem);

	GetSceneItemPrivateSettingsResponse resp{
		.sceneItemSettings = Utils::Json::ObsDataToRawJson(privateSettings),
	};
	return MakeResponse(resp);
}

// Intentionally undocumented
static RequestResult Handle(Of<SetSceneItemPrivateSettingsProc>, const Request &request)
{
	RequestStatus::RequestStatus statusCode;
	std::string comment;
	auto req = ParseRequest<SetSceneItemPrivateSettingsRequest>(request, statusCode, comment);
	if (!req)
		return RequestResult::Error(statusCode, comment);

	OBSSceneItemAutoRelease sceneItem =
		AcquireSceneItem(*req, statusCode, comment, OBS_WEBSOCKET_SCENE_FILTER_SCENE_OR_GROUP);
	if (!sceneItem)
		return RequestResult::Error(statusCode, comment);

	OBSDataAutoRelease privateSettings = obs_sceneitem_get_private_settings(sceneItem);
	OBSDataAutoRelease newSettings = Utils::Json::RawJsonToObsData(req->sceneItemSettings);

	// Always overlays to prevent destroying internal scene item data unintentionally
	obs_data_apply(privateSettings, newSettings);

	return RequestResult::Success();
}

OBS_BIND_CATEGORY(SceneItems, SceneItemsRequestProcedures, SceneItemsPrivateRequestProcedures)
