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

#include "../../procedures/Ui.h"
#include "../CatalogMeta.h"
#include "../SelectorProse.h"

namespace ObsWebSocket::Protocol {

struct UiRequestDocs {
	static constexpr auto entries = []() consteval {
		constexpr auto d = ObsCategoryBuilder("ui");
		return rfl::doc_section(
			d.proc<GetStudioModeEnabledProc>(
				{.description = "Gets whether studio is enabled."},
				rfl::resp_fields({
					{"studioModeEnabled", "Whether studio mode is enabled"},
				})),
			d.proc<SetStudioModeEnabledProc>(
				{.description = "Enables or disables studio mode"},
				rfl::req_fields({
					{"studioModeEnabled", "True == Enabled, False == Disabled"},
				})),
			d.proc<OpenInputPropertiesDialogProc>(
				{.description = "Opens the properties dialog of an input."},
				rfl::req_overrides({
					{"inputName", "Name of the input to open the dialog of"},
					{"inputUuid", "UUID of the input to open the dialog of"},
				})),
			d.proc<OpenInputFiltersDialogProc>(
				{.description = "Opens the filters dialog of an input."},
				rfl::req_overrides({
					{"inputName", "Name of the input to open the dialog of"},
					{"inputUuid", "UUID of the input to open the dialog of"},
				})),
			d.proc<OpenInputInteractDialogProc>(
				{.description = "Opens the interact dialog of an input."},
				rfl::req_overrides({
					{"inputName", "Name of the input to open the dialog of"},
					{"inputUuid", "UUID of the input to open the dialog of"},
				})),
			d.proc<GetMonitorListProc>(
				{.description = "Gets a list of connected monitors and information about them.", .complexity = 2},
				rfl::resp_fields({
					{"monitors", "a list of detected monitors with some information"},
				})),
			d.proc<OpenVideoMixProjectorProc>(
				{.description = "Opens a projector for a specific output video mix.\n\nMix types:\n\n- `OBS_WEBSOCKET_VIDEO_MIX_TYPE_PREVIEW`\n- `OBS_WEBSOCKET_VIDEO_MIX_TYPE_PROGRAM`\n- `OBS_WEBSOCKET_VIDEO_MIX_TYPE_MULTIVIEW`\n\nNote: This request serves to provide feature parity with 4.x. It is very likely to be changed/deprecated in a future release.", .complexity = 3},
				rfl::req_fields({
					{"videoMixType", "Type of mix to open"},
					{"monitorIndex", "Monitor index, use `GetMonitorList` to obtain index"},
					{"projectorGeometry", "Size/Position data for a windowed projector, in Qt Base64 encoded format. Mutually exclusive with `monitorIndex`"},
				}),
				d.req_extras({
					{.wireName = "monitorIndex", .optionalBehavior = "-1: Opens projector in windowed mode", .hasRestrictionsOverride = true, .restrictionsOverride = ""},
					{.wireName = "projectorGeometry", .optionalBehavior = "N/A"},
				})),
			d.proc<OpenSourceProjectorProc>(
				{.description = "Opens a projector for a source.\n\nNote: This request serves to provide feature parity with 4.x. It is very likely to be changed/deprecated in a future release.", .complexity = 3},
				rfl::req_fields({
					{"sourceName", "Name of the source to open a projector for"},
					{"sourceUuid", "UUID of the source to open a projector for"},
					{"monitorIndex", "Monitor index, use `GetMonitorList` to obtain index"},
					{"projectorGeometry", "Size/Position data for a windowed projector, in Qt Base64 encoded format. Mutually exclusive with `monitorIndex`"},
				}),
				d.req_extras({
					{.wireName = "monitorIndex", .optionalBehavior = "-1: Opens projector in windowed mode", .hasRestrictionsOverride = true, .restrictionsOverride = ""},
					{.wireName = "projectorGeometry", .optionalBehavior = "N/A"},
				})));
	}();
};

} // namespace ObsWebSocket::Protocol
