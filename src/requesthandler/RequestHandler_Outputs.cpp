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

#include "RequestHandler.h"
#include "rpc/Binding.h"
#include "../protocol/procedures/Outputs.h"
#include "../utils/Json.h"
#include "../utils/Obs_ArrayHelper.h"
#include "../utils/Obs_NumberHelper.h"
#include "../utils/Obs_StringHelper.h"

using namespace ObsWebSocket::Protocol;
using namespace ObsWebSocket::Rpc;

static bool VirtualCamAvailable()
{
	OBSOutputAutoRelease output = obs_frontend_get_virtualcam_output();
	return output != nullptr;
}

static bool ReplayBufferAvailable()
{
	OBSOutputAutoRelease output = obs_frontend_get_replay_buffer_output();
	return output != nullptr;
}

static RpcResult<GetVirtualCamStatusResponse> Handle(Of<GetVirtualCamStatusProc>)
{
	if (!VirtualCamAvailable())
		return RpcError{RequestStatus::InvalidResourceState, "VirtualCam is not available."};

	return GetVirtualCamStatusResponse{
		.outputActive = obs_frontend_virtualcam_active(),
	};
}

static RpcResult<ToggleVirtualCamResponse> Handle(Of<ToggleVirtualCamProc>)
{
	if (!VirtualCamAvailable())
		return RpcError{RequestStatus::InvalidResourceState, "VirtualCam is not available."};

	bool outputActive = obs_frontend_virtualcam_active();
	if (outputActive)
		obs_frontend_stop_virtualcam();
	else
		obs_frontend_start_virtualcam();

	return ToggleVirtualCamResponse{
		.outputActive = !outputActive,
	};
}

static RpcResult<EmptyPayload> Handle(Of<StartVirtualCamProc>)
{
	if (!VirtualCamAvailable())
		return RpcError{RequestStatus::InvalidResourceState, "VirtualCam is not available."};

	if (obs_frontend_virtualcam_active())
		return RpcError{RequestStatus::OutputRunning};

	obs_frontend_start_virtualcam();

	return {};
}

static RpcResult<EmptyPayload> Handle(Of<StopVirtualCamProc>)
{
	if (!VirtualCamAvailable())
		return RpcError{RequestStatus::InvalidResourceState, "VirtualCam is not available."};

	if (!obs_frontend_virtualcam_active())
		return RpcError{RequestStatus::OutputNotRunning};

	obs_frontend_stop_virtualcam();

	return {};
}

static RpcResult<GetReplayBufferStatusResponse> Handle(Of<GetReplayBufferStatusProc>)
{
	if (!ReplayBufferAvailable())
		return RpcError{RequestStatus::InvalidResourceState, "Replay buffer is not available."};

	return GetReplayBufferStatusResponse{
		.outputActive = obs_frontend_replay_buffer_active(),
	};
}

static RpcResult<ToggleReplayBufferResponse> Handle(Of<ToggleReplayBufferProc>)
{
	if (!ReplayBufferAvailable())
		return RpcError{RequestStatus::InvalidResourceState, "Replay buffer is not available."};

	bool outputActive = obs_frontend_replay_buffer_active();
	if (outputActive)
		obs_frontend_replay_buffer_stop();
	else
		obs_frontend_replay_buffer_start();

	return ToggleReplayBufferResponse{
		.outputActive = !outputActive,
	};
}

static RpcResult<EmptyPayload> Handle(Of<StartReplayBufferProc>)
{
	if (!ReplayBufferAvailable())
		return RpcError{RequestStatus::InvalidResourceState, "Replay buffer is not available."};

	if (obs_frontend_replay_buffer_active())
		return RpcError{RequestStatus::OutputRunning};

	obs_frontend_replay_buffer_start();

	return {};
}

static RpcResult<EmptyPayload> Handle(Of<StopReplayBufferProc>)
{
	if (!ReplayBufferAvailable())
		return RpcError{RequestStatus::InvalidResourceState, "Replay buffer is not available."};

	if (!obs_frontend_replay_buffer_active())
		return RpcError{RequestStatus::OutputNotRunning};

	obs_frontend_replay_buffer_stop();

	return {};
}

static RpcResult<EmptyPayload> Handle(Of<SaveReplayBufferProc>)
{
	if (!ReplayBufferAvailable())
		return RpcError{RequestStatus::InvalidResourceState, "Replay buffer is not available."};

	if (!obs_frontend_replay_buffer_active())
		return RpcError{RequestStatus::OutputNotRunning};

	obs_frontend_replay_buffer_save();

	return {};
}

static RpcResult<GetLastReplayBufferReplayResponse> Handle(Of<GetLastReplayBufferReplayProc>)
{
	if (!ReplayBufferAvailable())
		return RpcError{RequestStatus::InvalidResourceState, "Replay buffer is not available."};

	if (!obs_frontend_replay_buffer_active())
		return RpcError{RequestStatus::OutputNotRunning};

	return GetLastReplayBufferReplayResponse{
		.savedReplayPath = Utils::Obs::StringHelper::GetLastReplayBufferFileName(),
	};
}

static GetOutputListResponse Handle(Of<GetOutputListProc>)
{
	return GetOutputListResponse{
		.outputs = Utils::Obs::ArrayHelper::GetOutputList(),
	};
}

static RpcResult<GetOutputStatusResponse> Handle(Of<GetOutputStatusProc>, const GetOutputStatusRequest &req)
{
	auto output = TryAcquireOutput(req);
	if (!output)
		return std::move(output).error();

	uint64_t outputDuration = Utils::Obs::NumberHelper::GetOutputDuration(*output);

	return GetOutputStatusResponse{
		.outputActive = obs_output_active(*output),
		.outputReconnecting = obs_output_reconnecting(*output),
		.outputTimecode = Utils::Obs::StringHelper::DurationToTimecode(outputDuration),
		.outputDuration = outputDuration,
		.outputCongestion = obs_output_get_congestion(*output),
		.outputBytes = static_cast<uint64_t>(obs_output_get_total_bytes(*output)),
		.outputSkippedFrames = obs_output_get_frames_dropped(*output),
		.outputTotalFrames = obs_output_get_total_frames(*output),
	};
}

static RpcResult<ToggleOutputResponse> Handle(Of<ToggleOutputProc>, const ToggleOutputRequest &req)
{
	auto output = TryAcquireOutput(req);
	if (!output)
		return std::move(output).error();

	bool outputActive = obs_output_active(*output);
	if (outputActive)
		obs_output_stop(*output);
	else
		obs_output_start(*output);

	return ToggleOutputResponse{
		.outputActive = !outputActive,
	};
}

static RpcResult<EmptyPayload> Handle(Of<StartOutputProc>, const StartOutputRequest &req)
{
	auto output = TryAcquireOutput(req);
	if (!output)
		return std::move(output).error();

	if (obs_output_active(*output))
		return RpcError{RequestStatus::OutputRunning};

	obs_output_start(*output);

	return {};
}

static RpcResult<EmptyPayload> Handle(Of<StopOutputProc>, const StopOutputRequest &req)
{
	auto output = TryAcquireOutput(req);
	if (!output)
		return std::move(output).error();

	if (!obs_output_active(*output))
		return RpcError{RequestStatus::OutputNotRunning};

	obs_output_stop(*output);

	return {};
}

static RpcResult<GetOutputSettingsResponse> Handle(Of<GetOutputSettingsProc>, const GetOutputSettingsRequest &req)
{
	auto output = TryAcquireOutput(req);
	if (!output)
		return std::move(output).error();

	OBSDataAutoRelease outputSettings = obs_output_get_settings(*output);

	return GetOutputSettingsResponse{
		.outputSettings = Utils::Json::ObsDataToRawJson(outputSettings),
	};
}

static RpcResult<EmptyPayload> Handle(Of<SetOutputSettingsProc>, const SetOutputSettingsRequest &req)
{
	auto output = TryAcquireOutput(req);
	if (!output)
		return std::move(output).error();

	OBSDataAutoRelease newSettings = Utils::Json::RawJsonToObsData(req.outputSettings);
	if (!newSettings)
		return RpcError{RequestStatus::RequestProcessingFailed,
				"An internal data conversion operation failed. Please report this!"};

	obs_output_update(*output, newSettings);

	return {};
}

OBS_BIND_CATEGORY(Outputs, OutputsRequestProcedures)
