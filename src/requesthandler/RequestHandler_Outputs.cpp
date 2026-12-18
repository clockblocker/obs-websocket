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
#include "rpc/TypedRequest.h"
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

static RequestResult Handle(Of<GetVirtualCamStatusProc>, const Request &)
{
	if (!VirtualCamAvailable())
		return RequestResult::Error(RequestStatus::InvalidResourceState, "VirtualCam is not available.");

	GetVirtualCamStatusResponse resp{
		.outputActive = obs_frontend_virtualcam_active(),
	};
	return MakeResponse(resp);
}

static RequestResult Handle(Of<ToggleVirtualCamProc>, const Request &)
{
	if (!VirtualCamAvailable())
		return RequestResult::Error(RequestStatus::InvalidResourceState, "VirtualCam is not available.");

	bool outputActive = obs_frontend_virtualcam_active();
	if (outputActive)
		obs_frontend_stop_virtualcam();
	else
		obs_frontend_start_virtualcam();

	ToggleVirtualCamResponse resp{
		.outputActive = !outputActive,
	};
	return MakeResponse(resp);
}

static RequestResult Handle(Of<StartVirtualCamProc>, const Request &)
{
	if (!VirtualCamAvailable())
		return RequestResult::Error(RequestStatus::InvalidResourceState, "VirtualCam is not available.");

	if (obs_frontend_virtualcam_active())
		return RequestResult::Error(RequestStatus::OutputRunning);

	obs_frontend_start_virtualcam();

	return RequestResult::Success();
}

static RequestResult Handle(Of<StopVirtualCamProc>, const Request &)
{
	if (!VirtualCamAvailable())
		return RequestResult::Error(RequestStatus::InvalidResourceState, "VirtualCam is not available.");

	if (!obs_frontend_virtualcam_active())
		return RequestResult::Error(RequestStatus::OutputNotRunning);

	obs_frontend_stop_virtualcam();

	return RequestResult::Success();
}

static RequestResult Handle(Of<GetReplayBufferStatusProc>, const Request &)
{
	if (!ReplayBufferAvailable())
		return RequestResult::Error(RequestStatus::InvalidResourceState, "Replay buffer is not available.");

	GetReplayBufferStatusResponse resp{
		.outputActive = obs_frontend_replay_buffer_active(),
	};
	return MakeResponse(resp);
}

static RequestResult Handle(Of<ToggleReplayBufferProc>, const Request &)
{
	if (!ReplayBufferAvailable())
		return RequestResult::Error(RequestStatus::InvalidResourceState, "Replay buffer is not available.");

	bool outputActive = obs_frontend_replay_buffer_active();
	if (outputActive)
		obs_frontend_replay_buffer_stop();
	else
		obs_frontend_replay_buffer_start();

	ToggleReplayBufferResponse resp{
		.outputActive = !outputActive,
	};
	return MakeResponse(resp);
}

static RequestResult Handle(Of<StartReplayBufferProc>, const Request &)
{
	if (!ReplayBufferAvailable())
		return RequestResult::Error(RequestStatus::InvalidResourceState, "Replay buffer is not available.");

	if (obs_frontend_replay_buffer_active())
		return RequestResult::Error(RequestStatus::OutputRunning);

	obs_frontend_replay_buffer_start();

	return RequestResult::Success();
}

static RequestResult Handle(Of<StopReplayBufferProc>, const Request &)
{
	if (!ReplayBufferAvailable())
		return RequestResult::Error(RequestStatus::InvalidResourceState, "Replay buffer is not available.");

	if (!obs_frontend_replay_buffer_active())
		return RequestResult::Error(RequestStatus::OutputNotRunning);

	obs_frontend_replay_buffer_stop();

	return RequestResult::Success();
}

static RequestResult Handle(Of<SaveReplayBufferProc>, const Request &)
{
	if (!ReplayBufferAvailable())
		return RequestResult::Error(RequestStatus::InvalidResourceState, "Replay buffer is not available.");

	if (!obs_frontend_replay_buffer_active())
		return RequestResult::Error(RequestStatus::OutputNotRunning);

	obs_frontend_replay_buffer_save();

	return RequestResult::Success();
}

static RequestResult Handle(Of<GetLastReplayBufferReplayProc>, const Request &)
{
	if (!ReplayBufferAvailable())
		return RequestResult::Error(RequestStatus::InvalidResourceState, "Replay buffer is not available.");

	if (!obs_frontend_replay_buffer_active())
		return RequestResult::Error(RequestStatus::OutputNotRunning);

	GetLastReplayBufferReplayResponse resp{
		.savedReplayPath = Utils::Obs::StringHelper::GetLastReplayBufferFileName(),
	};
	return MakeResponse(resp);
}

static RequestResult Handle(Of<GetOutputListProc>, const Request &)
{
	GetOutputListResponse resp{
		.outputs = Utils::Obs::ArrayHelper::GetOutputList(),
	};
	return MakeResponse(resp);
}

static RequestResult Handle(Of<GetOutputStatusProc>, const Request &request)
{
	RequestStatus::RequestStatus statusCode;
	std::string comment;
	auto req = ParseRequest<GetOutputStatusRequest>(request, statusCode, comment);
	if (!req)
		return RequestResult::Error(statusCode, comment);

	OBSOutputAutoRelease output = AcquireOutput(*req, statusCode, comment);
	if (!output)
		return RequestResult::Error(statusCode, comment);

	uint64_t outputDuration = Utils::Obs::NumberHelper::GetOutputDuration(output);

	GetOutputStatusResponse resp{
		.outputActive = obs_output_active(output),
		.outputReconnecting = obs_output_reconnecting(output),
		.outputTimecode = Utils::Obs::StringHelper::DurationToTimecode(outputDuration),
		.outputDuration = outputDuration,
		.outputCongestion = obs_output_get_congestion(output),
		.outputBytes = static_cast<uint64_t>(obs_output_get_total_bytes(output)),
		.outputSkippedFrames = obs_output_get_frames_dropped(output),
		.outputTotalFrames = obs_output_get_total_frames(output),
	};
	return MakeResponse(resp);
}

static RequestResult Handle(Of<ToggleOutputProc>, const Request &request)
{
	RequestStatus::RequestStatus statusCode;
	std::string comment;
	auto req = ParseRequest<ToggleOutputRequest>(request, statusCode, comment);
	if (!req)
		return RequestResult::Error(statusCode, comment);

	OBSOutputAutoRelease output = AcquireOutput(*req, statusCode, comment);
	if (!output)
		return RequestResult::Error(statusCode, comment);

	bool outputActive = obs_output_active(output);
	if (outputActive)
		obs_output_stop(output);
	else
		obs_output_start(output);

	ToggleOutputResponse resp{
		.outputActive = !outputActive,
	};
	return MakeResponse(resp);
}

static RequestResult Handle(Of<StartOutputProc>, const Request &request)
{
	RequestStatus::RequestStatus statusCode;
	std::string comment;
	auto req = ParseRequest<StartOutputRequest>(request, statusCode, comment);
	if (!req)
		return RequestResult::Error(statusCode, comment);

	OBSOutputAutoRelease output = AcquireOutput(*req, statusCode, comment);
	if (!output)
		return RequestResult::Error(statusCode, comment);

	if (obs_output_active(output))
		return RequestResult::Error(RequestStatus::OutputRunning);

	obs_output_start(output);

	return RequestResult::Success();
}

static RequestResult Handle(Of<StopOutputProc>, const Request &request)
{
	RequestStatus::RequestStatus statusCode;
	std::string comment;
	auto req = ParseRequest<StopOutputRequest>(request, statusCode, comment);
	if (!req)
		return RequestResult::Error(statusCode, comment);

	OBSOutputAutoRelease output = AcquireOutput(*req, statusCode, comment);
	if (!output)
		return RequestResult::Error(statusCode, comment);

	if (!obs_output_active(output))
		return RequestResult::Error(RequestStatus::OutputNotRunning);

	obs_output_stop(output);

	return RequestResult::Success();
}

static RequestResult Handle(Of<GetOutputSettingsProc>, const Request &request)
{
	RequestStatus::RequestStatus statusCode;
	std::string comment;
	auto req = ParseRequest<GetOutputSettingsRequest>(request, statusCode, comment);
	if (!req)
		return RequestResult::Error(statusCode, comment);

	OBSOutputAutoRelease output = AcquireOutput(*req, statusCode, comment);
	if (!output)
		return RequestResult::Error(statusCode, comment);

	OBSDataAutoRelease outputSettings = obs_output_get_settings(output);

	GetOutputSettingsResponse resp{
		.outputSettings = Utils::Json::ObsDataToRawJson(outputSettings),
	};
	return MakeResponse(resp);
}

static RequestResult Handle(Of<SetOutputSettingsProc>, const Request &request)
{
	RequestStatus::RequestStatus statusCode;
	std::string comment;
	auto req = ParseRequest<SetOutputSettingsRequest>(request, statusCode, comment);
	if (!req)
		return RequestResult::Error(statusCode, comment);

	OBSOutputAutoRelease output = AcquireOutput(*req, statusCode, comment);
	if (!output)
		return RequestResult::Error(statusCode, comment);

	OBSDataAutoRelease newSettings = Utils::Json::RawJsonToObsData(req->outputSettings);
	if (!newSettings)
		return RequestResult::Error(RequestStatus::RequestProcessingFailed,
					    "An internal data conversion operation failed. Please report this!");

	obs_output_update(output, newSettings);

	return RequestResult::Success();
}

OBS_BIND_CATEGORY(Outputs, OutputsRequestProcedures)
