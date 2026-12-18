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
#include "../protocol/procedures/Record.h"
#include "../utils/Obs_NumberHelper.h"
#include "../utils/Obs_StringHelper.h"

using namespace ObsWebSocket::Protocol;
using namespace ObsWebSocket::Rpc;

static RequestResult Handle(Of<GetRecordStatusProc>, const Request &)
{
	OBSOutputAutoRelease recordOutput = obs_frontend_get_recording_output();

	uint64_t outputDuration = Utils::Obs::NumberHelper::GetOutputDuration(recordOutput);

	GetRecordStatusResponse resp{
		.outputActive = obs_output_active(recordOutput),
		.outputPaused = obs_output_paused(recordOutput),
		.outputTimecode = Utils::Obs::StringHelper::DurationToTimecode(outputDuration),
		.outputDuration = outputDuration,
		.outputBytes = static_cast<uint64_t>(obs_output_get_total_bytes(recordOutput)),
	};

	return MakeResponse(resp);
}

static RequestResult Handle(Of<ToggleRecordProc>, const Request &)
{
	ToggleRecordResponse resp;
	if (obs_frontend_recording_active()) {
		obs_frontend_recording_stop();
		resp.outputActive = false;
	} else {
		obs_frontend_recording_start();
		resp.outputActive = true;
	}

	return MakeResponse(resp);
}

static RequestResult Handle(Of<StartRecordProc>, const Request &)
{
	if (obs_frontend_recording_active())
		return RequestResult::Error(RequestStatus::OutputRunning);

	// TODO: Call signal directly to perform blocking wait
	obs_frontend_recording_start();

	return RequestResult::Success();
}

static RequestResult Handle(Of<StopRecordProc>, const Request &)
{
	if (!obs_frontend_recording_active())
		return RequestResult::Error(RequestStatus::OutputNotRunning);

	// TODO: Call signal directly to perform blocking wait
	obs_frontend_recording_stop();

	StopRecordResponse resp{
		.outputPath = Utils::Obs::StringHelper::GetLastRecordFileName(),
	};

	return MakeResponse(resp);
}

static RequestResult Handle(Of<ToggleRecordPauseProc>, const Request &)
{
	ToggleRecordPauseResponse resp;
	if (obs_frontend_recording_paused()) {
		obs_frontend_recording_pause(false);
		resp.outputPaused = false;
	} else {
		obs_frontend_recording_pause(true);
		resp.outputPaused = true;
	}

	return MakeResponse(resp);
}

static RequestResult Handle(Of<PauseRecordProc>, const Request &)
{
	if (obs_frontend_recording_paused())
		return RequestResult::Error(RequestStatus::OutputPaused);

	// TODO: Call signal directly to perform blocking wait
	obs_frontend_recording_pause(true);

	return RequestResult::Success();
}

static RequestResult Handle(Of<ResumeRecordProc>, const Request &)
{
	if (!obs_frontend_recording_paused())
		return RequestResult::Error(RequestStatus::OutputNotPaused);

	// TODO: Call signal directly to perform blocking wait
	obs_frontend_recording_pause(false);

	return RequestResult::Success();
}

static RequestResult Handle(Of<SplitRecordFileProc>, const Request &)
{
	if (!obs_frontend_recording_active())
		return RequestResult::Error(RequestStatus::OutputNotRunning);

	if (!obs_frontend_recording_split_file())
		return RequestResult::Error(RequestStatus::RequestProcessingFailed,
					    "Verify that file splitting is enabled in the output settings.");

	return RequestResult::Success();
}

static RequestResult Handle(Of<CreateRecordChapterProc>, const Request &request)
{
	RequestStatus::RequestStatus statusCode;
	std::string comment;
	auto req = ParseRequest<CreateRecordChapterRequest>(request, statusCode, comment);
	if (!req)
		return RequestResult::Error(statusCode, comment);

	if (!obs_frontend_recording_active())
		return RequestResult::Error(RequestStatus::OutputNotRunning);

	const char *chapterName = req->chapterName.has_value() ? req->chapterName->value().c_str() : nullptr;
	if (!obs_frontend_recording_add_chapter(chapterName))
		return RequestResult::Error(RequestStatus::RequestProcessingFailed,
					    "Verify that the output being used supports chapter markers.");

	return RequestResult::Success();
}

OBS_BIND_CATEGORY(Record, RecordRequestProcedures)
