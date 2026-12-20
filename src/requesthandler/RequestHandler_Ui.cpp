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
#include "../protocol/procedures/Ui.h"

using namespace ObsWebSocket::Protocol;
using namespace ObsWebSocket::Rpc;

static GetStudioModeEnabledResponse Handle(Of<GetStudioModeEnabledProc>)
{
	return GetStudioModeEnabledResponse{
		.studioModeEnabled = obs_frontend_preview_program_mode_active(),
	};
}

static EmptyPayload Handle(Of<SetStudioModeEnabledProc>, const SetStudioModeEnabledRequest &req)
{
	// Avoid queueing tasks if nothing will change
	if (obs_frontend_preview_program_mode_active() != req.studioModeEnabled) {
		// Pass by pointer with wait=true so stack variable remains live
		bool studioModeEnabled = req.studioModeEnabled;
		// Queue the task inside of the UI thread to prevent race conditions
		obs_queue_task(
			OBS_TASK_UI,
			[](void *param) {
				auto *enabled = static_cast<bool *>(param);
				obs_frontend_set_preview_program_mode(*enabled);
			},
			&studioModeEnabled, true);
	}

	return {};
}

static RpcResult<EmptyPayload> Handle(Of<OpenInputPropertiesDialogProc>, const OpenInputPropertiesDialogRequest &req)
{
	auto input = TryAcquireInput(req);
	if (!input)
		return std::move(input).error();

	obs_frontend_open_source_properties(*input);

	return {};
}

static RpcResult<EmptyPayload> Handle(Of<OpenInputFiltersDialogProc>, const OpenInputFiltersDialogRequest &req)
{
	auto input = TryAcquireInput(req);
	if (!input)
		return std::move(input).error();

	obs_frontend_open_source_filters(*input);

	return {};
}

static RpcResult<EmptyPayload> Handle(Of<OpenInputInteractDialogProc>, const OpenInputInteractDialogRequest &req)
{
	auto input = TryAcquireInputWithFlags(req, OBS_SOURCE_INTERACTION, "The specified input does not support interaction.");
	if (!input)
		return std::move(input).error();

	obs_frontend_open_source_interaction(*input);

	return {};
}

static GetMonitorListResponse Handle(Of<GetMonitorListProc>)
{
	GetMonitorListResponse resp;
	QList<QScreen *> screensList = QGuiApplication::screens();
	const int screenCount = static_cast<int>(screensList.size());
	resp.monitors.reserve(static_cast<size_t>(screenCount));

	for (int screenIndex = 0; screenIndex < screenCount; screenIndex++) {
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

	return resp;
}

static RpcResult<EmptyPayload> Handle(Of<OpenVideoMixProjectorProc>, const OpenVideoMixProjectorRequest &req)
{
	const char *projectorType = nullptr;
	const std::string mixStr = req.videoMixType.str();
	if (mixStr == "OBS_WEBSOCKET_VIDEO_MIX_TYPE_PREVIEW")
		projectorType = "Preview";
	else if (mixStr == "OBS_WEBSOCKET_VIDEO_MIX_TYPE_PROGRAM")
		projectorType = "StudioProgram";
	else if (mixStr == "OBS_WEBSOCKET_VIDEO_MIX_TYPE_MULTIVIEW")
		projectorType = "Multiview";

	const int monitorIndex = req.monitorIndex.has_value() ? req.monitorIndex->value() : -1;

	std::string projectorGeometry;
	if (req.projectorGeometry.has_value()) {
		if (monitorIndex != -1)
			return RpcError{RequestStatus::TooManyRequestFields,
					"`monitorIndex` and `projectorGeometry` are mutually exclusive."};
		projectorGeometry = req.projectorGeometry->value();
	}

	obs_frontend_open_projector(projectorType, monitorIndex, projectorGeometry.c_str(), nullptr);

	return {};
}

static RpcResult<EmptyPayload> Handle(Of<OpenSourceProjectorProc>, const OpenSourceProjectorRequest &req)
{
	auto source = TryAcquireSource(req);
	if (!source)
		return std::move(source).error();

	const int monitorIndex = req.monitorIndex.has_value() ? req.monitorIndex->value() : -1;

	std::string projectorGeometry;
	if (req.projectorGeometry.has_value()) {
		if (monitorIndex != -1)
			return RpcError{RequestStatus::TooManyRequestFields,
					"`monitorIndex` and `projectorGeometry` are mutually exclusive."};
		projectorGeometry = req.projectorGeometry->value();
	}

	obs_frontend_open_projector("Source", monitorIndex, projectorGeometry.c_str(), obs_source_get_name(*source));

	return {};
}

OBS_BIND_CATEGORY(Ui, UiRequestProcedures)
