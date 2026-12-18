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

#include <array>

#include "../../procedures/Ui.h"
#include "../CatalogMeta.h"
#include "../SelectorProse.h"

namespace ObsWebSocket::Protocol {

consteval auto DescribeFields(DocFor<GetStudioModeEnabledResponse>)
{
	return rfl::doc({
		{.name = "studioModeEnabled", .description = "Whether studio mode is enabled"},
	});
}

consteval auto DescribeFields(DocFor<SetStudioModeEnabledRequest>)
{
	return rfl::doc({
		{.name = "studioModeEnabled", .description = "True == Enabled, False == Disabled"},
	});
}

consteval auto DescribeFields(DocFor<GetMonitorListResponse>)
{
	return rfl::doc({
		{.name = "monitors", .description = "a list of detected monitors with some information"},
	});
}

consteval auto DescribeFields(DocFor<OpenVideoMixProjectorRequest>)
{
	return rfl::doc({
		{.name = "videoMixType", .description = "Type of mix to open"},
		{.name = "monitorIndex", .description = "Monitor index, use `GetMonitorList` to obtain index"},
		{.name = "projectorGeometry", .description = "Size/Position data for a windowed projector, in Qt Base64 encoded format. Mutually exclusive with `monitorIndex`"},
	});
}

consteval auto DescribeFields(DocFor<OpenSourceProjectorRequest>)
{
	return rfl::doc({
		{.name = "sourceName", .description = "Name of the source to open a projector for"},
		{.name = "sourceUuid", .description = "UUID of the source to open a projector for"},
		{.name = "monitorIndex", .description = "Monitor index, use `GetMonitorList` to obtain index"},
		{.name = "projectorGeometry", .description = "Size/Position data for a windowed projector, in Qt Base64 encoded format. Mutually exclusive with `monitorIndex`"},
	});
}

template <>
struct RequestFieldDocOverrides<OpenInputPropertiesDialogProc> {
	static constexpr std::array<rfl::FieldDoc, 2> fields = {{
		{.name = "inputName", .description = "Name of the input to open the dialog of"},
		{.name = "inputUuid", .description = "UUID of the input to open the dialog of"},
	}};
};

template <>
struct RequestFieldDocOverrides<OpenInputFiltersDialogProc> {
	static constexpr std::array<rfl::FieldDoc, 2> fields = {{
		{.name = "inputName", .description = "Name of the input to open the dialog of"},
		{.name = "inputUuid", .description = "UUID of the input to open the dialog of"},
	}};
};

template <>
struct RequestFieldDocOverrides<OpenInputInteractDialogProc> {
	static constexpr std::array<rfl::FieldDoc, 2> fields = {{
		{.name = "inputName", .description = "Name of the input to open the dialog of"},
		{.name = "inputUuid", .description = "UUID of the input to open the dialog of"},
	}};
};

template <>
struct FieldCatalogExtras<OpenVideoMixProjectorRequest> {
	static constexpr std::array<FieldCatalogExtra, 2> entries = {{
		{.wireName = "monitorIndex", .optionalBehavior = "-1: Opens projector in windowed mode", .hasRestrictionsOverride = true, .restrictionsOverride = ""},
		{.wireName = "projectorGeometry", .optionalBehavior = "N/A"},
	}};
};

template <>
struct FieldCatalogExtras<OpenSourceProjectorRequest> {
	static constexpr std::array<FieldCatalogExtra, 2> entries = {{
		{.wireName = "monitorIndex", .optionalBehavior = "-1: Opens projector in windowed mode", .hasRestrictionsOverride = true, .restrictionsOverride = ""},
		{.wireName = "projectorGeometry", .optionalBehavior = "N/A"},
	}};
};

consteval ContractDoc Describe(DocFor<GetStudioModeEnabledProc>)
{
	return {.description = "Gets whether studio is enabled.",
		.category = "ui"};
}

consteval ContractDoc Describe(DocFor<SetStudioModeEnabledProc>)
{
	return {.description = "Enables or disables studio mode",
		.category = "ui"};
}

consteval ContractDoc Describe(DocFor<OpenInputPropertiesDialogProc>)
{
	return {.description = "Opens the properties dialog of an input.",
		.category = "ui"};
}

consteval ContractDoc Describe(DocFor<OpenInputFiltersDialogProc>)
{
	return {.description = "Opens the filters dialog of an input.",
		.category = "ui"};
}

consteval ContractDoc Describe(DocFor<OpenInputInteractDialogProc>)
{
	return {.description = "Opens the interact dialog of an input.",
		.category = "ui"};
}

consteval ContractDoc Describe(DocFor<GetMonitorListProc>)
{
	return {.description = "Gets a list of connected monitors and information about them.",
		.category = "ui", .complexity = 2};
}

consteval ContractDoc Describe(DocFor<OpenVideoMixProjectorProc>)
{
	return {.description = "Opens a projector for a specific output video mix.\n\nMix types:\n\n- `OBS_WEBSOCKET_VIDEO_MIX_TYPE_PREVIEW`\n- `OBS_WEBSOCKET_VIDEO_MIX_TYPE_PROGRAM`\n- `OBS_WEBSOCKET_VIDEO_MIX_TYPE_MULTIVIEW`\n\nNote: This request serves to provide feature parity with 4.x. It is very likely to be changed/deprecated in a future release.",
		.category = "ui", .complexity = 3};
}

consteval ContractDoc Describe(DocFor<OpenSourceProjectorProc>)
{
	return {.description = "Opens a projector for a source.\n\nNote: This request serves to provide feature parity with 4.x. It is very likely to be changed/deprecated in a future release.",
		.category = "ui", .complexity = 3};
}

} // namespace ObsWebSocket::Protocol
