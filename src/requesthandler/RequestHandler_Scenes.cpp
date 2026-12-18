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
#include "rpc/TypedRequest.h"
#include "../protocol/procedures/Scenes.h"
#include "../utils/Obs_ArrayHelper.h"
#include "../utils/Obs_NumberHelper.h"
#include "../utils/Obs_SearchHelper.h"

using namespace ObsWebSocket::Protocol;
using namespace ObsWebSocket::Rpc;

static RequestResult Handle(Of<GetSceneListProc>, const Request &request)
{
	RequestStatus::RequestStatus statusCode;
	std::string comment;
	auto req = ParseRequest<GetSceneListRequest>(request, statusCode, comment);
	if (!req)
		return RequestResult::Error(statusCode, comment);

	OBSCanvasAutoRelease canvas = AcquireCanvas(*req, statusCode, comment);
	if (!canvas)
		return RequestResult::Error(statusCode, comment);

	GetSceneListResponse resp;

	if (obs_canvas_get_flags(canvas) & MAIN) { // Main canvas, which has a program scene, preview scene, and scene order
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
		resp.scenes = Utils::Obs::ArrayHelper::GetCanvasSceneList(canvas);
	}

	return MakeResponse(resp);
}

static RequestResult Handle(Of<GetGroupListProc>, const Request &request)
{
	RequestStatus::RequestStatus statusCode;
	std::string comment;
	auto req = ParseRequest<GetGroupListRequest>(request, statusCode, comment);
	if (!req)
		return RequestResult::Error(statusCode, comment);

	OBSCanvasAutoRelease canvas = AcquireCanvas(*req, statusCode, comment);
	if (!canvas)
		return RequestResult::Error(statusCode, comment);

	GetGroupListResponse resp{
		.groups = Utils::Obs::ArrayHelper::GetCanvasGroupList(canvas),
	};
	return MakeResponse(resp);
}

static RequestResult Handle(Of<GetCurrentProgramSceneProc>, const Request &)
{
	OBSSourceAutoRelease currentProgramScene = obs_frontend_get_current_scene();
	std::string name = obs_source_get_name(currentProgramScene);
	std::string uuid = obs_source_get_uuid(currentProgramScene);

	GetCurrentProgramSceneResponse resp{
		.sceneName = name,
		.sceneUuid = uuid,
		.currentProgramSceneName = std::move(name),
		.currentProgramSceneUuid = std::move(uuid),
	};
	return MakeResponse(resp);
}

static RequestResult Handle(Of<SetCurrentProgramSceneProc>, const Request &request)
{
	RequestStatus::RequestStatus statusCode;
	std::string comment;
	auto req = ParseRequest<SetCurrentProgramSceneRequest>(request, statusCode, comment);
	if (!req)
		return RequestResult::Error(statusCode, comment);

	OBSSourceAutoRelease scene = AcquireScene(*req, statusCode, comment);
	if (!scene)
		return RequestResult::Error(statusCode, comment);

	OBSCanvasAutoRelease canvas = obs_source_get_canvas(scene);
	if (!canvas || !(obs_canvas_get_flags(canvas) & MAIN))
		return RequestResult::Error(
			RequestStatus::InvalidResourceState,
			"The specified scene is not from the main canvas and cannot be set as the program scene.");

	obs_frontend_set_current_scene(scene);

	return RequestResult::Success();
}

static RequestResult Handle(Of<GetCurrentPreviewSceneProc>, const Request &)
{
	if (!obs_frontend_preview_program_mode_active())
		return RequestResult::Error(RequestStatus::StudioModeNotActive);

	OBSSourceAutoRelease currentPreviewScene = obs_frontend_get_current_preview_scene();
	std::string name = obs_source_get_name(currentPreviewScene);
	std::string uuid = obs_source_get_uuid(currentPreviewScene);

	GetCurrentPreviewSceneResponse resp{
		.sceneName = name,
		.sceneUuid = uuid,
		.currentPreviewSceneName = std::move(name),
		.currentPreviewSceneUuid = std::move(uuid),
	};
	return MakeResponse(resp);
}

static RequestResult Handle(Of<SetCurrentPreviewSceneProc>, const Request &request)
{
	if (!obs_frontend_preview_program_mode_active())
		return RequestResult::Error(RequestStatus::StudioModeNotActive);

	RequestStatus::RequestStatus statusCode;
	std::string comment;
	auto req = ParseRequest<SetCurrentPreviewSceneRequest>(request, statusCode, comment);
	if (!req)
		return RequestResult::Error(statusCode, comment);

	OBSSourceAutoRelease scene = AcquireScene(*req, statusCode, comment);
	if (!scene)
		return RequestResult::Error(statusCode, comment);

	OBSCanvasAutoRelease canvas = obs_source_get_canvas(scene);
	if (!canvas || !(obs_canvas_get_flags(canvas) & MAIN))
		return RequestResult::Error(
			RequestStatus::InvalidResourceState,
			"The specified scene is not from the main canvas and cannot be set as the preview scene.");

	obs_frontend_set_current_preview_scene(scene);

	return RequestResult::Success();
}

static RequestResult Handle(Of<CreateSceneProc>, const Request &request)
{
	RequestStatus::RequestStatus statusCode;
	std::string comment;
	auto req = ParseRequest<CreateSceneRequest>(request, statusCode, comment);
	if (!req)
		return RequestResult::Error(statusCode, comment);

	const std::string &sceneName = req->sceneName.value();

	OBSCanvasAutoRelease canvas = AcquireCanvas(*req, statusCode, comment);
	if (!canvas)
		return RequestResult::Error(statusCode, comment);

	OBSSourceAutoRelease scene = obs_canvas_get_source_by_name(canvas, sceneName.c_str());
	if (scene)
		return RequestResult::Error(RequestStatus::ResourceAlreadyExists, "A source already exists by that scene name.");

	OBSSceneAutoRelease createdScene = obs_canvas_scene_create(canvas, sceneName.c_str());
	if (!createdScene)
		return RequestResult::Error(RequestStatus::ResourceCreationFailed, "Failed to create the scene.");

	CreateSceneResponse resp{
		.sceneUuid = obs_source_get_uuid(obs_scene_get_source(createdScene)),
	};
	return MakeResponse(resp);
}

static RequestResult Handle(Of<RemoveSceneProc>, const Request &request)
{
	RequestStatus::RequestStatus statusCode;
	std::string comment;
	auto req = ParseRequest<RemoveSceneRequest>(request, statusCode, comment);
	if (!req)
		return RequestResult::Error(statusCode, comment);

	OBSSourceAutoRelease scene = AcquireScene(*req, statusCode, comment);
	if (!scene)
		return RequestResult::Error(statusCode, comment);

	OBSCanvasAutoRelease canvas = obs_source_get_canvas(scene);
	if (!canvas)
		return RequestResult::Error(RequestStatus::ResourceActionFailed, "Error getting canvas for the specified scene.");

	if ((obs_canvas_get_flags(canvas) & MAIN) && Utils::Obs::NumberHelper::GetCanvasSceneCount(canvas) < 2)
		return RequestResult::Error(RequestStatus::NotEnoughResources,
					    "You cannot remove the last scene in the collection.");

	obs_source_remove(scene);

	return RequestResult::Success();
}

static RequestResult Handle(Of<SetSceneNameProc>, const Request &request)
{
	RequestStatus::RequestStatus statusCode;
	std::string comment;
	auto req = ParseRequest<SetSceneNameRequest>(request, statusCode, comment);
	if (!req)
		return RequestResult::Error(statusCode, comment);

	OBSSourceAutoRelease scene = AcquireScene(*req, statusCode, comment);
	if (!scene)
		return RequestResult::Error(statusCode, comment);

	const std::string &newSceneName = req->newSceneName.value();

	OBSCanvasAutoRelease canvas = obs_source_get_canvas(scene);
	OBSSourceAutoRelease existingSource = obs_canvas_get_source_by_name(canvas, newSceneName.c_str());
	if (existingSource)
		return RequestResult::Error(RequestStatus::ResourceAlreadyExists,
					    "A source already exists by that new scene name.");

	obs_source_set_name(scene, newSceneName.c_str());

	return RequestResult::Success();
}

static RequestResult Handle(Of<GetSceneSceneTransitionOverrideProc>, const Request &request)
{
	RequestStatus::RequestStatus statusCode;
	std::string comment;
	auto req = ParseRequest<GetSceneSceneTransitionOverrideRequest>(request, statusCode, comment);
	if (!req)
		return RequestResult::Error(statusCode, comment);

	OBSSourceAutoRelease scene = AcquireScene(*req, statusCode, comment);
	if (!scene)
		return RequestResult::Error(statusCode, comment);

	OBSDataAutoRelease privateSettings = obs_source_get_private_settings(scene);

	GetSceneSceneTransitionOverrideResponse resp;
	const char *transitionName = obs_data_get_string(privateSettings, "transition");
	if (transitionName && strlen(transitionName))
		resp.transitionName = std::string(transitionName);

	if (obs_data_has_user_value(privateSettings, "transition_duration"))
		resp.transitionDuration = obs_data_get_int(privateSettings, "transition_duration");

	return MakeResponse(resp);
}

static RequestResult Handle(Of<SetSceneSceneTransitionOverrideProc>, const Request &request)
{
	RequestStatus::RequestStatus statusCode;
	std::string comment;
	auto req = ParseRequest<SetSceneSceneTransitionOverrideRequest>(request, statusCode, comment);
	if (!req)
		return RequestResult::Error(statusCode, comment);

	OBSSourceAutoRelease scene = AcquireScene(*req, statusCode, comment);
	if (!scene)
		return RequestResult::Error(statusCode, comment);

	OBSDataAutoRelease privateSettings = obs_source_get_private_settings(scene);

	const bool hasName = req->transitionName.has_value();
	const bool hasDuration = req->transitionDuration.has_value();

	if (hasName && req->transitionName->has_value()) {
		OBSSourceAutoRelease transition =
			Utils::Obs::SearchHelper::GetSceneTransitionByName((*req->transitionName)->value());
		if (!transition)
			return RequestResult::Error(RequestStatus::ResourceNotFound, "No scene transition was found by that name.");
	}

	if (!hasName && !hasDuration)
		return RequestResult::Error(RequestStatus::MissingRequestField,
					    "Your request data must include either `transitionName` or `transitionDuration`.");

	if (hasName) {
		if (!req->transitionName->has_value()) {
			obs_data_erase(privateSettings, "transition");
		} else {
			obs_data_set_string(privateSettings, "transition", (*req->transitionName)->value().c_str());
		}
	}

	if (hasDuration) {
		if (!req->transitionDuration->has_value()) {
			obs_data_erase(privateSettings, "transition_duration");
		} else {
			obs_data_set_int(privateSettings, "transition_duration", (*req->transitionDuration)->value());
		}
	}

	return RequestResult::Success();
}

OBS_BIND_CATEGORY(Scenes, ScenesRequestProcedures)
