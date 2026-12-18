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

#include <sstream>

#include <QGuiApplication>
#include <QScreen>
#include <QRect>

#include "RequestHandler.h"
#include "rpc/Binding.h"
#include "rpc/TypedRequest.h"
#include "../protocol/procedures/Ui.h"

using namespace ObsWebSocket::Protocol;
using namespace ObsWebSocket::Rpc;

static RequestResult Handle(Of<GetStudioModeEnabledProc>, const Request &)
{
	GetStudioModeEnabledResponse resp{
		.studioModeEnabled = obs_frontend_preview_program_mode_active(),
	};
	return MakeResponse(resp);
}

static RequestResult Handle(Of<SetStudioModeEnabledProc>, const Request &request)
{
	RequestStatus::RequestStatus statusCode;
	std::string comment;
	auto req = ParseRequest<SetStudioModeEnabledRequest>(request, statusCode, comment);
	if (!req)
		return RequestResult::Error(statusCode, comment);

	// Avoid queueing tasks if nothing will change
	if (obs_frontend_preview_program_mode_active() != req->studioModeEnabled) {
		// Pass by pointer with wait=true so stack variable remains live
		bool studioModeEnabled = req->studioModeEnabled;
		// Queue the task inside of the UI thread to prevent race conditions
		obs_queue_task(
			OBS_TASK_UI,
			[](void *param) {
				auto *enabled = static_cast<bool *>(param);
				obs_frontend_set_preview_program_mode(*enabled);
			},
			&studioModeEnabled, true);
	}

	return RequestResult::Success();
}

static RequestResult Handle(Of<OpenInputPropertiesDialogProc>, const Request &request)
{
	RequestStatus::RequestStatus statusCode;
	std::string comment;
	auto req = ParseRequest<OpenInputPropertiesDialogRequest>(request, statusCode, comment);
	if (!req)
		return RequestResult::Error(statusCode, comment);

	OBSSourceAutoRelease input = AcquireInput(*req, statusCode, comment);
	if (!input)
		return RequestResult::Error(statusCode, comment);

	obs_frontend_open_source_properties(input);

	return RequestResult::Success();
}

static RequestResult Handle(Of<OpenInputFiltersDialogProc>, const Request &request)
{
	RequestStatus::RequestStatus statusCode;
	std::string comment;
	auto req = ParseRequest<OpenInputFiltersDialogRequest>(request, statusCode, comment);
	if (!req)
		return RequestResult::Error(statusCode, comment);

	OBSSourceAutoRelease input = AcquireInput(*req, statusCode, comment);
	if (!input)
		return RequestResult::Error(statusCode, comment);

	obs_frontend_open_source_filters(input);

	return RequestResult::Success();
}

static RequestResult Handle(Of<OpenInputInteractDialogProc>, const Request &request)
{
	RequestStatus::RequestStatus statusCode;
	std::string comment;
	auto req = ParseRequest<OpenInputInteractDialogRequest>(request, statusCode, comment);
	if (!req)
		return RequestResult::Error(statusCode, comment);

	OBSSourceAutoRelease input = AcquireInput(*req, statusCode, comment);
	if (!input)
		return RequestResult::Error(statusCode, comment);

	if (!(obs_source_get_output_flags(input) & OBS_SOURCE_INTERACTION))
		return RequestResult::Error(RequestStatus::InvalidResourceState,
					    "The specified input does not support interaction.");

	obs_frontend_open_source_interaction(input);

	return RequestResult::Success();
}

static RequestResult Handle(Of<GetMonitorListProc>, const Request &)
{
	GetMonitorListResponse resp;
	QList<QScreen *> screensList = QGuiApplication::screens();
	resp.monitors.reserve(static_cast<size_t>(screensList.size()));

	for (int screenIndex = 0; screenIndex < screensList.size(); screenIndex++) {
		QScreen const *screen = screensList[screenIndex];
		std::stringstream nameAndIndex;
		nameAndIndex << screen->name().toStdString();
		nameAndIndex << '(' << screenIndex << ')';
		const QRect screenGeometry = screen->geometry();

		resp.monitors.push_back(MonitorEntry{
			.monitorName = nameAndIndex.str(),
			.monitorIndex = screenIndex,
			.monitorWidth = screenGeometry.width(),
			.monitorHeight = screenGeometry.height(),
			.monitorPositionX = screenGeometry.x(),
			.monitorPositionY = screenGeometry.y(),
		});
	}

	return MakeResponse(resp);
}

static RequestResult Handle(Of<OpenVideoMixProjectorProc>, const Request &request)
{
	RequestStatus::RequestStatus statusCode;
	std::string comment;
	auto req = ParseRequest<OpenVideoMixProjectorRequest>(request, statusCode, comment);
	if (!req)
		return RequestResult::Error(statusCode, comment);

	const char *projectorType = nullptr;
	const std::string mixStr = req->videoMixType.str();
	if (mixStr == "OBS_WEBSOCKET_VIDEO_MIX_TYPE_PREVIEW")
		projectorType = "Preview";
	else if (mixStr == "OBS_WEBSOCKET_VIDEO_MIX_TYPE_PROGRAM")
		projectorType = "StudioProgram";
	else if (mixStr == "OBS_WEBSOCKET_VIDEO_MIX_TYPE_MULTIVIEW")
		projectorType = "Multiview";

	const int monitorIndex = req->monitorIndex.has_value() ? req->monitorIndex->value() : -1;

	std::string projectorGeometry;
	if (req->projectorGeometry.has_value()) {
		if (monitorIndex != -1)
			return RequestResult::Error(RequestStatus::TooManyRequestFields,
						    "`monitorIndex` and `projectorGeometry` are mutually exclusive.");
		projectorGeometry = req->projectorGeometry->value();
	}

	obs_frontend_open_projector(projectorType, monitorIndex, projectorGeometry.c_str(), nullptr);

	return RequestResult::Success();
}

static RequestResult Handle(Of<OpenSourceProjectorProc>, const Request &request)
{
	RequestStatus::RequestStatus statusCode;
	std::string comment;
	auto req = ParseRequest<OpenSourceProjectorRequest>(request, statusCode, comment);
	if (!req)
		return RequestResult::Error(statusCode, comment);

	OBSSourceAutoRelease source = AcquireSource(*req, statusCode, comment);
	if (!source)
		return RequestResult::Error(statusCode, comment);

	const int monitorIndex = req->monitorIndex.has_value() ? req->monitorIndex->value() : -1;

	std::string projectorGeometry;
	if (req->projectorGeometry.has_value()) {
		if (monitorIndex != -1)
			return RequestResult::Error(RequestStatus::TooManyRequestFields,
						    "`monitorIndex` and `projectorGeometry` are mutually exclusive.");
		projectorGeometry = req->projectorGeometry->value();
	}

	obs_frontend_open_projector("Source", monitorIndex, projectorGeometry.c_str(), obs_source_get_name(source));

	return RequestResult::Success();
}

OBS_BIND_CATEGORY(Ui, UiRequestProcedures)
