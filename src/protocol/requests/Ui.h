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

#include "../types/Literals.h"
#include "../types/Ui.h"
#include "../types/Validation.h"

namespace ObsWebSocket::Protocol {

struct GetStudioModeEnabledResponse {
	bool studioModeEnabled = false;
};

struct SetStudioModeEnabledRequest {
	bool studioModeEnabled = false;
};

struct OpenInputPropertiesDialogRequest {
	std::optional<NonEmptyString> inputName;
	std::optional<NonEmptyString> inputUuid;
};

struct OpenInputFiltersDialogRequest {
	std::optional<NonEmptyString> inputName;
	std::optional<NonEmptyString> inputUuid;
};

struct OpenInputInteractDialogRequest {
	std::optional<NonEmptyString> inputName;
	std::optional<NonEmptyString> inputUuid;
};

struct GetMonitorListResponse {
	std::vector<MonitorEntry> monitors;
};

struct OpenVideoMixProjectorRequest {
	VideoMixType videoMixType;
	std::optional<MonitorIndex> monitorIndex;
	std::optional<NonEmptyString> projectorGeometry;
};

struct OpenSourceProjectorRequest {
	std::optional<NonEmptyString> canvasUuid;
	std::optional<NonEmptyString> sourceName;
	std::optional<NonEmptyString> sourceUuid;
	std::optional<MonitorIndex> monitorIndex;
	std::optional<NonEmptyString> projectorGeometry;
};

} // namespace ObsWebSocket::Protocol
