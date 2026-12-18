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
#include "../protocol/procedures/Stream.h"
#include "../utils/Obs_NumberHelper.h"
#include "../utils/Obs_StringHelper.h"

using namespace ObsWebSocket::Protocol;
using namespace ObsWebSocket::Rpc;

static RequestResult Handle(Of<GetStreamStatusProc>, const Request &)
{
	OBSOutputAutoRelease streamOutput = obs_frontend_get_streaming_output();

	uint64_t outputDuration = Utils::Obs::NumberHelper::GetOutputDuration(streamOutput);

	float outputCongestion = obs_output_get_congestion(streamOutput);
	if (std::isnan(outputCongestion)) // libobs does not handle NaN, so we're handling it here
		outputCongestion = 0.0f;

	GetStreamStatusResponse resp{
		.outputActive = obs_output_active(streamOutput),
		.outputReconnecting = obs_output_reconnecting(streamOutput),
		.outputTimecode = Utils::Obs::StringHelper::DurationToTimecode(outputDuration),
		.outputDuration = outputDuration,
		.outputCongestion = outputCongestion,
		.outputBytes = static_cast<uint64_t>(obs_output_get_total_bytes(streamOutput)),
		.outputSkippedFrames = obs_output_get_frames_dropped(streamOutput),
		.outputTotalFrames = obs_output_get_total_frames(streamOutput),
	};

	return MakeResponse(resp);
}

static RequestResult Handle(Of<ToggleStreamProc>, const Request &)
{
	ToggleStreamResponse resp;
	if (obs_frontend_streaming_active()) {
		obs_frontend_streaming_stop();
		resp.outputActive = false;
	} else {
		obs_frontend_streaming_start();
		resp.outputActive = true;
	}

	return MakeResponse(resp);
}

static RequestResult Handle(Of<StartStreamProc>, const Request &)
{
	if (obs_frontend_streaming_active())
		return RequestResult::Error(RequestStatus::OutputRunning);

	// TODO: Call signal directly to perform blocking wait
	obs_frontend_streaming_start();

	return RequestResult::Success();
}

static RequestResult Handle(Of<StopStreamProc>, const Request &)
{
	if (!obs_frontend_streaming_active())
		return RequestResult::Error(RequestStatus::OutputNotRunning);

	// TODO: Call signal directly to perform blocking wait
	obs_frontend_streaming_stop();

	return RequestResult::Success();
}

static RequestResult Handle(Of<SendStreamCaptionProc>, const Request &request)
{
	RequestStatus::RequestStatus statusCode;
	std::string comment;
	auto req = ParseRequest<SendStreamCaptionRequest>(request, statusCode, comment);
	if (!req)
		return RequestResult::Error(statusCode, comment);

	if (!obs_frontend_streaming_active())
		return RequestResult::Error(RequestStatus::OutputNotRunning);

	OBSOutputAutoRelease output = obs_frontend_get_streaming_output();

	// 0.0 means no delay until the next caption can be sent
	obs_output_output_caption_text2(output, req->captionText.c_str(), 0.0);

	return RequestResult::Success();
}

OBS_BIND_CATEGORY(Stream, StreamRequestProcedures)
