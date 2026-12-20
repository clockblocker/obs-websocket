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
#include "../protocol/procedures/Transitions.h"
#include "../utils/Json.h"
#include "../utils/Obs_ArrayHelper.h"
#include "../utils/Obs_SearchHelper.h"

using namespace ObsWebSocket::Protocol;
using namespace ObsWebSocket::Rpc;

static GetTransitionKindListResponse Handle(Of<GetTransitionKindListProc>)
{
	return GetTransitionKindListResponse{
		.transitionKinds = Utils::Obs::ArrayHelper::GetTransitionKindList(),
	};
}

static GetSceneTransitionListResponse Handle(Of<GetSceneTransitionListProc>)
{
	GetSceneTransitionListResponse resp;

	OBSSourceAutoRelease transition = obs_frontend_get_current_transition();
	if (transition) {
		resp.currentSceneTransitionName = obs_source_get_name(transition);
		resp.currentSceneTransitionUuid = obs_source_get_uuid(transition);
		resp.currentSceneTransitionKind = obs_source_get_id(transition);
	}

	resp.transitions = Utils::Obs::ArrayHelper::GetSceneTransitionList();

	return resp;
}

static RpcResult<GetCurrentSceneTransitionResponse> Handle(Of<GetCurrentSceneTransitionProc>)
{
	OBSSourceAutoRelease transition = obs_frontend_get_current_transition();
	if (!transition)
		return RpcError{RequestStatus::InvalidResourceState,
				"OBS does not currently have a scene transition set."}; // This should not happen!

	RpcResult<GetCurrentSceneTransitionResponse> result(std::in_place);
	auto &resp = *result;
	resp.transitionName = obs_source_get_name(transition);
	resp.transitionUuid = obs_source_get_uuid(transition);
	resp.transitionKind = obs_source_get_id(transition);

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

	return result;
}

static RpcResult<EmptyPayload> Handle(Of<SetCurrentSceneTransitionProc>, const SetCurrentSceneTransitionRequest &req)
{
	OBSSourceAutoRelease transition = Utils::Obs::SearchHelper::GetSceneTransitionByName(req.transitionName.value());
	if (!transition)
		return RpcError{RequestStatus::ResourceNotFound, "No scene transition was found by that name."};

	obs_frontend_set_current_transition(transition);

	return {};
}

static EmptyPayload Handle(Of<SetCurrentSceneTransitionDurationProc>, const SetCurrentSceneTransitionDurationRequest &req)
{
	obs_frontend_set_transition_duration(static_cast<int>(req.transitionDuration.value()));

	return {};
}

static RpcResult<EmptyPayload> Handle(Of<SetCurrentSceneTransitionSettingsProc>,
				      const SetCurrentSceneTransitionSettingsRequest &req)
{
	OBSSourceAutoRelease transition = obs_frontend_get_current_transition();
	if (!transition)
		return RpcError{RequestStatus::InvalidResourceState,
				"OBS does not currently have a scene transition set."}; // This should not happen!

	if (!obs_source_configurable(transition))
		return RpcError{RequestStatus::ResourceNotConfigurable,
				"The current transition does not support custom settings."};

	const bool overlay = req.overlay.value_or(true);

	OBSDataAutoRelease newSettings = Utils::Json::RawJsonToObsData(req.transitionSettings);
	if (!newSettings)
		return RpcError{RequestStatus::RequestProcessingFailed,
				"An internal data conversion operation failed. Please report this!"};

	if (overlay)
		obs_source_update(transition, newSettings);
	else
		obs_source_reset_settings(transition, newSettings);

	obs_source_update_properties(transition);

	return {};
}

static RpcResult<GetCurrentSceneTransitionCursorResponse> Handle(Of<GetCurrentSceneTransitionCursorProc>)
{
	OBSSourceAutoRelease transition = obs_frontend_get_current_transition();
	if (!transition)
		return RpcError{RequestStatus::InvalidResourceState,
				"OBS does not currently have a scene transition set."}; // This should not happen!

	return GetCurrentSceneTransitionCursorResponse{
		.transitionCursor = obs_transition_get_time(transition),
	};
}

static RpcResult<EmptyPayload> Handle(Of<TriggerStudioModeTransitionProc>)
{
	if (!obs_frontend_preview_program_mode_active())
		return RpcError{RequestStatus::StudioModeNotActive};

	OBSSourceAutoRelease previewScene = obs_frontend_get_current_preview_scene();

	obs_frontend_set_current_scene(previewScene);

	return {};
}

static std::optional<RpcError> Handle(PrecheckOf<SetTBarPositionProc>)
{
	if (!obs_frontend_preview_program_mode_active())
		return RpcError{RequestStatus::StudioModeNotActive};
	return std::nullopt;
}

static RpcResult<EmptyPayload> Handle(Of<SetTBarPositionProc>, const SetTBarPositionRequest &req)
{
	OBSSourceAutoRelease transition = obs_frontend_get_current_transition();
	if (!transition)
		return RpcError{RequestStatus::InvalidResourceState,
				"OBS does not currently have a scene transition set."}; // This should not happen!

	obs_frontend_set_tbar_position(static_cast<int>(std::round(req.position.value() * 1024.0)));

	if (req.release.value_or(true))
		obs_frontend_release_tbar();

	return {};
}

OBS_BIND_CATEGORY(Transitions, TransitionsRequestProcedures)
