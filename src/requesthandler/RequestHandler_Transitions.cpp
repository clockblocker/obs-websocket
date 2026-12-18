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

#include <cmath>

#include "RequestHandler.h"
#include "rpc/Binding.h"
#include "rpc/TypedRequest.h"
#include "../protocol/procedures/Transitions.h"
#include "../utils/Json.h"
#include "../utils/Obs_ArrayHelper.h"
#include "../utils/Obs_SearchHelper.h"

using namespace ObsWebSocket::Protocol;
using namespace ObsWebSocket::Rpc;

static RequestResult Handle(Of<GetTransitionKindListProc>, const Request &)
{
	GetTransitionKindListResponse resp{
		.transitionKinds = Utils::Obs::ArrayHelper::GetTransitionKindList(),
	};
	return MakeResponse(resp);
}

static RequestResult Handle(Of<GetSceneTransitionListProc>, const Request &)
{
	GetSceneTransitionListResponse resp;

	OBSSourceAutoRelease transition = obs_frontend_get_current_transition();
	if (transition) {
		resp.currentSceneTransitionName = obs_source_get_name(transition);
		resp.currentSceneTransitionUuid = obs_source_get_uuid(transition);
		resp.currentSceneTransitionKind = obs_source_get_id(transition);
	}

	resp.transitions = Utils::Obs::ArrayHelper::GetSceneTransitionList();

	return MakeResponse(resp);
}

static RequestResult Handle(Of<GetCurrentSceneTransitionProc>, const Request &)
{
	OBSSourceAutoRelease transition = obs_frontend_get_current_transition();
	if (!transition)
		return RequestResult::Error(RequestStatus::InvalidResourceState,
					    "OBS does not currently have a scene transition set."); // This should not happen!

	GetCurrentSceneTransitionResponse resp{
		.transitionName = obs_source_get_name(transition),
		.transitionUuid = obs_source_get_uuid(transition),
		.transitionKind = obs_source_get_id(transition),
	};

	if (obs_transition_fixed(transition)) {
		resp.transitionFixed = true;
		resp.transitionDuration = std::nullopt;
	} else {
		resp.transitionFixed = false;
		resp.transitionDuration = static_cast<int64_t>(obs_frontend_get_transition_duration());
	}

	if (obs_source_configurable(transition)) {
		resp.transitionConfigurable = true;
		OBSDataAutoRelease transitionSettings = obs_source_get_settings(transition);
		resp.transitionSettings = Utils::Json::ObsDataToRawJson(transitionSettings);
	} else {
		resp.transitionConfigurable = false;
		resp.transitionSettings = std::nullopt;
	}

	return MakeResponse(resp);
}

static RequestResult Handle(Of<SetCurrentSceneTransitionProc>, const Request &request)
{
	RequestStatus::RequestStatus statusCode;
	std::string comment;
	auto req = ParseRequest<SetCurrentSceneTransitionRequest>(request, statusCode, comment);
	if (!req)
		return RequestResult::Error(statusCode, comment);

	OBSSourceAutoRelease transition = Utils::Obs::SearchHelper::GetSceneTransitionByName(req->transitionName.value());
	if (!transition)
		return RequestResult::Error(RequestStatus::ResourceNotFound, "No scene transition was found by that name.");

	obs_frontend_set_current_transition(transition);

	return RequestResult::Success();
}

static RequestResult Handle(Of<SetCurrentSceneTransitionDurationProc>, const Request &request)
{
	RequestStatus::RequestStatus statusCode;
	std::string comment;
	auto req = ParseRequest<SetCurrentSceneTransitionDurationRequest>(request, statusCode, comment);
	if (!req)
		return RequestResult::Error(statusCode, comment);

	obs_frontend_set_transition_duration(static_cast<int>(req->transitionDuration.value()));

	return RequestResult::Success();
}

static RequestResult Handle(Of<SetCurrentSceneTransitionSettingsProc>, const Request &request)
{
	RequestStatus::RequestStatus statusCode;
	std::string comment;
	auto req = ParseRequest<SetCurrentSceneTransitionSettingsRequest>(request, statusCode, comment);
	if (!req)
		return RequestResult::Error(statusCode, comment);

	OBSSourceAutoRelease transition = obs_frontend_get_current_transition();
	if (!transition)
		return RequestResult::Error(RequestStatus::InvalidResourceState,
					    "OBS does not currently have a scene transition set."); // This should not happen!

	if (!obs_source_configurable(transition))
		return RequestResult::Error(RequestStatus::ResourceNotConfigurable,
					    "The current transition does not support custom settings.");

	const bool overlay = req->overlay.value_or(true);

	OBSDataAutoRelease newSettings = Utils::Json::RawJsonToObsData(req->transitionSettings);
	if (!newSettings)
		return RequestResult::Error(RequestStatus::RequestProcessingFailed,
					    "An internal data conversion operation failed. Please report this!");

	if (overlay)
		obs_source_update(transition, newSettings);
	else
		obs_source_reset_settings(transition, newSettings);

	obs_source_update_properties(transition);

	return RequestResult::Success();
}

static RequestResult Handle(Of<GetCurrentSceneTransitionCursorProc>, const Request &)
{
	OBSSourceAutoRelease transition = obs_frontend_get_current_transition();
	if (!transition)
		return RequestResult::Error(RequestStatus::InvalidResourceState,
					    "OBS does not currently have a scene transition set."); // This should not happen!

	GetCurrentSceneTransitionCursorResponse resp{
		.transitionCursor = obs_transition_get_time(transition),
	};
	return MakeResponse(resp);
}

static RequestResult Handle(Of<TriggerStudioModeTransitionProc>, const Request &)
{
	if (!obs_frontend_preview_program_mode_active())
		return RequestResult::Error(RequestStatus::StudioModeNotActive);

	OBSSourceAutoRelease previewScene = obs_frontend_get_current_preview_scene();

	obs_frontend_set_current_scene(previewScene);

	return RequestResult::Success();
}

static RequestResult Handle(Of<SetTBarPositionProc>, const Request &request)
{
	if (!obs_frontend_preview_program_mode_active())
		return RequestResult::Error(RequestStatus::StudioModeNotActive);

	RequestStatus::RequestStatus statusCode;
	std::string comment;
	auto req = ParseRequest<SetTBarPositionRequest>(request, statusCode, comment);
	if (!req)
		return RequestResult::Error(statusCode, comment);

	OBSSourceAutoRelease transition = obs_frontend_get_current_transition();
	if (!transition)
		return RequestResult::Error(RequestStatus::InvalidResourceState,
					    "OBS does not currently have a scene transition set."); // This should not happen!

	obs_frontend_set_tbar_position(static_cast<int>(std::round(req->position.value() * 1024.0)));

	if (req->release.value_or(true))
		obs_frontend_release_tbar();

	return RequestResult::Success();
}

OBS_BIND_CATEGORY(Transitions, TransitionsRequestProcedures)
