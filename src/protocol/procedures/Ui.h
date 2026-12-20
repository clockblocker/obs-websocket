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

#pragma once

#include <optional>
#include <vector>

#include <rfl/Flatten.hpp>
#include <rfl/rpc/Types.hpp>

#include "../types/EmptyPayload.h"
#include "../types/Literals.h"
#include "../types/Selectors.h"
#include "../types/Ui.h"
#include "../types/Validation.h"

namespace ObsWebSocket::Protocol {

struct GetStudioModeEnabledResponse {
	bool studioModeEnabled = false;
};

struct SetStudioModeEnabledRequest {
	bool studioModeEnabled = false;
};

using OpenInputPropertiesDialogRequest = InputSelector;

using OpenInputFiltersDialogRequest = InputSelector;

using OpenInputInteractDialogRequest = InputSelector;

struct GetMonitorListResponse {
	std::vector<MonitorEntry> monitors;
};

struct OpenVideoMixProjectorRequest {
	VideoMixType videoMixType;
	std::optional<MonitorIndex> monitorIndex;
	std::optional<NonEmptyString> projectorGeometry;
};

struct OpenSourceProjectorRequest {
	rfl::Flatten<SourceSelector> source;
	std::optional<MonitorIndex> monitorIndex;
	std::optional<NonEmptyString> projectorGeometry;
};

using GetStudioModeEnabledProc = rfl::rpc::Procedure<"GetStudioModeEnabled", EmptyPayload, GetStudioModeEnabledResponse>;
using SetStudioModeEnabledProc = rfl::rpc::Procedure<"SetStudioModeEnabled", SetStudioModeEnabledRequest, EmptyPayload>;
using OpenInputPropertiesDialogProc = rfl::rpc::Procedure<"OpenInputPropertiesDialog", OpenInputPropertiesDialogRequest, EmptyPayload>;
using OpenInputFiltersDialogProc = rfl::rpc::Procedure<"OpenInputFiltersDialog", OpenInputFiltersDialogRequest, EmptyPayload>;
using OpenInputInteractDialogProc = rfl::rpc::Procedure<"OpenInputInteractDialog", OpenInputInteractDialogRequest, EmptyPayload>;
using GetMonitorListProc = rfl::rpc::Procedure<"GetMonitorList", EmptyPayload, GetMonitorListResponse>;
using OpenVideoMixProjectorProc = rfl::rpc::Procedure<"OpenVideoMixProjector", OpenVideoMixProjectorRequest, EmptyPayload>;
using OpenSourceProjectorProc = rfl::rpc::Procedure<"OpenSourceProjector", OpenSourceProjectorRequest, EmptyPayload>;

using UiRequestProcedures = rfl::rpc::Group<
	GetStudioModeEnabledProc,
	SetStudioModeEnabledProc,
	OpenInputPropertiesDialogProc,
	OpenInputFiltersDialogProc,
	OpenInputInteractDialogProc,
	GetMonitorListProc,
	OpenVideoMixProjectorProc,
	OpenSourceProjectorProc
>;

} // namespace ObsWebSocket::Protocol
