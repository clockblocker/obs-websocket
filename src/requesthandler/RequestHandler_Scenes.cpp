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

#include <cstring>

#include "RequestHandler.h"
#include "rpc/Binding.h"
#include "../protocol/procedures/Scenes.h"
#include "../utils/Obs_ArrayHelper.h"
#include "../utils/Obs_NumberHelper.h"
#include "../utils/Obs_SearchHelper.h"

using namespace ObsWebSocket::Protocol;
using namespace ObsWebSocket::Rpc;

static RpcResult<GetSceneListResponse> Handle(Of<GetSceneListProc>, const GetSceneListRequest &req)
{
	auto canvas = TryAcquireCanvas(req);
	if (!canvas)
		return std::move(canvas).error();

	RpcResult<GetSceneListResponse> result(std::in_place);
	auto &resp = *result;

	if (obs_canvas_get_flags(*canvas) & MAIN) { // Main canvas, which has a program scene, preview scene, and scene order
		OBSSourceAutoRelease currentProgramScene = obs_frontend_get_current_scene();
		if (currentProgramScene) {
			resp.currentProgramSceneName = obs_source_get_name(currentProgramScene);
			resp.currentProgramSceneUuid = obs_source_get_uuid(currentProgramScene);
		}

		OBSSourceAutoRelease currentPreviewScene = obs_frontend_get_current_preview_scene();
		if (currentPreviewScene) {
			resp.currentPreviewSceneName = obs_source_get_name(currentPreviewScene);
			resp.currentPreviewSceneUuid = obs_source_get_uuid(currentPreviewScene);
		}
		resp.scenes = Utils::Obs::ArrayHelper::GetSceneList();
	} else { // Non-main canvas, which only has an unordered array of scenes
		resp.scenes = Utils::Obs::ArrayHelper::GetCanvasSceneList(*canvas);
	}

	return result;
}

static RpcResult<GetGroupListResponse> Handle(Of<GetGroupListProc>, const GetGroupListRequest &req)
{
	auto canvas = TryAcquireCanvas(req);
	if (!canvas)
		return std::move(canvas).error();

	return GetGroupListResponse{
		.groups = Utils::Obs::ArrayHelper::GetCanvasGroupList(*canvas),
	};
}

static GetCurrentProgramSceneResponse Handle(Of<GetCurrentProgramSceneProc>)
{
	OBSSourceAutoRelease currentProgramScene = obs_frontend_get_current_scene();
	std::string name = obs_source_get_name(currentProgramScene);
	std::string uuid = obs_source_get_uuid(currentProgramScene);

	return GetCurrentProgramSceneResponse{
		.sceneName = name,
		.sceneUuid = uuid,
		.currentProgramSceneName = std::move(name),
		.currentProgramSceneUuid = std::move(uuid),
	};
}

static RpcResult<EmptyPayload> Handle(Of<SetCurrentProgramSceneProc>, const SetCurrentProgramSceneRequest &req)
{
	auto scene = TryAcquireScene(req);
	if (!scene)
		return std::move(scene).error();

	OBSCanvasAutoRelease canvas = obs_source_get_canvas(*scene);
	if (!canvas || !(obs_canvas_get_flags(canvas) & MAIN))
		return RpcError{RequestStatus::InvalidResourceState,
				"The specified scene is not from the main canvas and cannot be set as the program scene."};

	obs_frontend_set_current_scene(*scene);

	return {};
}

static RpcResult<GetCurrentPreviewSceneResponse> Handle(Of<GetCurrentPreviewSceneProc>)
{
	if (!obs_frontend_preview_program_mode_active())
		return RpcError{RequestStatus::StudioModeNotActive};

	OBSSourceAutoRelease currentPreviewScene = obs_frontend_get_current_preview_scene();
	std::string name = obs_source_get_name(currentPreviewScene);
	std::string uuid = obs_source_get_uuid(currentPreviewScene);

	return GetCurrentPreviewSceneResponse{
		.sceneName = name,
		.sceneUuid = uuid,
		.currentPreviewSceneName = std::move(name),
		.currentPreviewSceneUuid = std::move(uuid),
	};
}

// Pre-parse Studio Mode guard: StudioModeNotActive (506) must take precedence over
// request payload parsing/validation errors.
static std::optional<RpcError> Handle(PrecheckOf<SetCurrentPreviewSceneProc>)
{
	if (!obs_frontend_preview_program_mode_active())
		return RpcError{RequestStatus::StudioModeNotActive};
	return std::nullopt;
}

static RpcResult<EmptyPayload> Handle(Of<SetCurrentPreviewSceneProc>, const SetCurrentPreviewSceneRequest &req)
{
	auto scene = TryAcquireScene(req);
	if (!scene)
		return std::move(scene).error();

	OBSCanvasAutoRelease canvas = obs_source_get_canvas(*scene);
	if (!canvas || !(obs_canvas_get_flags(canvas) & MAIN))
		return RpcError{RequestStatus::InvalidResourceState,
				"The specified scene is not from the main canvas and cannot be set as the preview scene."};

	obs_frontend_set_current_preview_scene(*scene);

	return {};
}

static RpcResult<CreateSceneResponse> Handle(Of<CreateSceneProc>, const CreateSceneRequest &req)
{
	const std::string &sceneName = req.sceneName.value();

	auto canvas = TryAcquireCanvas(req);
	if (!canvas)
		return std::move(canvas).error();

	OBSSourceAutoRelease scene = obs_canvas_get_source_by_name(*canvas, sceneName.c_str());
	if (scene)
		return RpcError{RequestStatus::ResourceAlreadyExists, "A source already exists by that scene name."};

	OBSSceneAutoRelease createdScene = obs_canvas_scene_create(*canvas, sceneName.c_str());
	if (!createdScene)
		return RpcError{RequestStatus::ResourceCreationFailed, "Failed to create the scene."};

	return CreateSceneResponse{
		.sceneUuid = obs_source_get_uuid(obs_scene_get_source(createdScene)),
	};
}

static RpcResult<EmptyPayload> Handle(Of<RemoveSceneProc>, const RemoveSceneRequest &req)
{
	auto scene = TryAcquireScene(req);
	if (!scene)
		return std::move(scene).error();

	OBSCanvasAutoRelease canvas = obs_source_get_canvas(*scene);
	if (!canvas)
		return RpcError{RequestStatus::ResourceActionFailed, "Error getting canvas for the specified scene."};

	if ((obs_canvas_get_flags(canvas) & MAIN) && Utils::Obs::NumberHelper::GetCanvasSceneCount(canvas) < 2)
		return RpcError{RequestStatus::NotEnoughResources, "You cannot remove the last scene in the collection."};

	obs_source_remove(*scene);

	return {};
}

static RpcResult<EmptyPayload> Handle(Of<SetSceneNameProc>, const SetSceneNameRequest &req)
{
	auto scene = TryAcquireScene(req);
	if (!scene)
		return std::move(scene).error();

	const std::string &newSceneName = req.newSceneName.value();

	OBSCanvasAutoRelease canvas = obs_source_get_canvas(*scene);
	OBSSourceAutoRelease existingSource = obs_canvas_get_source_by_name(canvas, newSceneName.c_str());
	if (existingSource)
		return RpcError{RequestStatus::ResourceAlreadyExists, "A source already exists by that new scene name."};

	obs_source_set_name(*scene, newSceneName.c_str());

	return {};
}

static RpcResult<GetSceneSceneTransitionOverrideResponse> Handle(Of<GetSceneSceneTransitionOverrideProc>,
								 const GetSceneSceneTransitionOverrideRequest &req)
{
	auto scene = TryAcquireScene(req);
	if (!scene)
		return std::move(scene).error();

	OBSDataAutoRelease privateSettings = obs_source_get_private_settings(*scene);

	RpcResult<GetSceneSceneTransitionOverrideResponse> result(std::in_place);
	auto &resp = *result;
	const char *transitionName = obs_data_get_string(privateSettings, "transition");
	if (transitionName && strlen(transitionName))
		resp.transitionName = std::string(transitionName);

	if (obs_data_has_user_value(privateSettings, "transition_duration"))
		resp.transitionDuration = obs_data_get_int(privateSettings, "transition_duration");

	return result;
}

static RpcResult<EmptyPayload> Handle(Of<SetSceneSceneTransitionOverrideProc>, const SetSceneSceneTransitionOverrideRequest &req)
{
	auto scene = TryAcquireScene(req);
	if (!scene)
		return std::move(scene).error();

	OBSDataAutoRelease privateSettings = obs_source_get_private_settings(*scene);

	const bool hasName = req.transitionName.has_value();
	const bool hasDuration = req.transitionDuration.has_value();

	if (hasName && req.transitionName->has_value()) {
		OBSSourceAutoRelease transition =
			Utils::Obs::SearchHelper::GetSceneTransitionByName((*req.transitionName)->value());
		if (!transition)
			return RpcError{RequestStatus::ResourceNotFound, "No scene transition was found by that name."};
	}

	if (!hasName && !hasDuration)
		return RpcError{RequestStatus::MissingRequestField,
				"Your request data must include either `transitionName` or `transitionDuration`."};

	if (hasName) {
		if (!req.transitionName->has_value()) {
			obs_data_erase(privateSettings, "transition");
		} else {
			obs_data_set_string(privateSettings, "transition", (*req.transitionName)->value().c_str());
		}
	}

	if (hasDuration) {
		if (!req.transitionDuration->has_value()) {
			obs_data_erase(privateSettings, "transition_duration");
		} else {
			obs_data_set_int(privateSettings, "transition_duration", (*req.transitionDuration)->value());
		}
	}

	return {};
}

OBS_BIND_CATEGORY(Scenes, ScenesRequestProcedures)
