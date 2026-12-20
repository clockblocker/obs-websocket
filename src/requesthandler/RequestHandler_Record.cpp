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
#include "../protocol/procedures/Record.h"
#include "../utils/Obs_NumberHelper.h"
#include "../utils/Obs_StringHelper.h"

using namespace ObsWebSocket::Protocol;
using namespace ObsWebSocket::Rpc;

static GetRecordStatusResponse Handle(Of<GetRecordStatusProc>)
{
	OBSOutputAutoRelease recordOutput = obs_frontend_get_recording_output();

	uint64_t outputDuration = Utils::Obs::NumberHelper::GetOutputDuration(recordOutput);

	return GetRecordStatusResponse{
		.outputActive = obs_output_active(recordOutput),
		.outputPaused = obs_output_paused(recordOutput),
		.outputTimecode = Utils::Obs::StringHelper::DurationToTimecode(outputDuration),
		.outputDuration = outputDuration,
		.outputBytes = static_cast<uint64_t>(obs_output_get_total_bytes(recordOutput)),
	};
}

static ToggleRecordResponse Handle(Of<ToggleRecordProc>)
{
	if (obs_frontend_recording_active()) {
		obs_frontend_recording_stop();
		return ToggleRecordResponse{.outputActive = false};
	}
	obs_frontend_recording_start();
	return ToggleRecordResponse{.outputActive = true};
}

static RpcResult<EmptyPayload> Handle(Of<StartRecordProc>)
{
	if (obs_frontend_recording_active())
		return RpcError{RequestStatus::OutputRunning};

	// TODO: Call signal directly to perform blocking wait
	obs_frontend_recording_start();

	return {};
}

static RpcResult<StopRecordResponse> Handle(Of<StopRecordProc>)
{
	if (!obs_frontend_recording_active())
		return RpcError{RequestStatus::OutputNotRunning};

	// TODO: Call signal directly to perform blocking wait
	obs_frontend_recording_stop();

	return StopRecordResponse{
		.outputPath = Utils::Obs::StringHelper::GetLastRecordFileName(),
	};
}

static ToggleRecordPauseResponse Handle(Of<ToggleRecordPauseProc>)
{
	if (obs_frontend_recording_paused()) {
		obs_frontend_recording_pause(false);
		return ToggleRecordPauseResponse{.outputPaused = false};
	}
	obs_frontend_recording_pause(true);
	return ToggleRecordPauseResponse{.outputPaused = true};
}

static RpcResult<EmptyPayload> Handle(Of<PauseRecordProc>)
{
	if (obs_frontend_recording_paused())
		return RpcError{RequestStatus::OutputPaused};

	// TODO: Call signal directly to perform blocking wait
	obs_frontend_recording_pause(true);

	return {};
}

static RpcResult<EmptyPayload> Handle(Of<ResumeRecordProc>)
{
	if (!obs_frontend_recording_paused())
		return RpcError{RequestStatus::OutputNotPaused};

	// TODO: Call signal directly to perform blocking wait
	obs_frontend_recording_pause(false);

	return {};
}

static RpcResult<EmptyPayload> Handle(Of<SplitRecordFileProc>)
{
	if (!obs_frontend_recording_active())
		return RpcError{RequestStatus::OutputNotRunning};

	if (!obs_frontend_recording_split_file())
		return RpcError{RequestStatus::RequestProcessingFailed,
				"Verify that file splitting is enabled in the output settings."};

	return {};
}

static RpcResult<EmptyPayload> Handle(Of<CreateRecordChapterProc>, const CreateRecordChapterRequest &req)
{
	if (!obs_frontend_recording_active())
		return RpcError{RequestStatus::OutputNotRunning};

	const char *chapterName = req.chapterName.has_value() ? req.chapterName->value().c_str() : nullptr;
	if (!obs_frontend_recording_add_chapter(chapterName))
		return RpcError{RequestStatus::RequestProcessingFailed,
				"Verify that the output being used supports chapter markers."};

	return {};
}

OBS_BIND_CATEGORY(Record, RecordRequestProcedures)
