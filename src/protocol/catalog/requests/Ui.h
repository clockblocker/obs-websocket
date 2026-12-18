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
#include <string_view>

#include <rfl/SchemaName.hpp>

#include "../../procedures/Ui.h"
#include "../CatalogMeta.h"

namespace rfl {

template <>
struct Documentation<ObsWebSocket::Protocol::GetStudioModeEnabledResponse, ObsWebSocket::Protocol::ObsCatalog> {
	static constexpr std::array<FieldDoc, 1> fields = {{
		{.name = "studioModeEnabled", .description = "Whether studio mode is enabled"},
	}};
};

template <>
struct Documentation<ObsWebSocket::Protocol::SetStudioModeEnabledRequest, ObsWebSocket::Protocol::ObsCatalog> {
	static constexpr std::array<FieldDoc, 1> fields = {{
		{.name = "studioModeEnabled", .description = "True == Enabled, False == Disabled"},
	}};
};

template <>
struct Documentation<ObsWebSocket::Protocol::OpenInputPropertiesDialogRequest, ObsWebSocket::Protocol::ObsCatalog> {
	static constexpr std::array<FieldDoc, 2> fields = {{
		{.name = "inputName", .description = "Name of the input to open the dialog of"},
		{.name = "inputUuid", .description = "UUID of the input to open the dialog of"},
	}};
};

template <>
struct Documentation<ObsWebSocket::Protocol::OpenInputFiltersDialogRequest, ObsWebSocket::Protocol::ObsCatalog> {
	static constexpr std::array<FieldDoc, 2> fields = {{
		{.name = "inputName", .description = "Name of the input to open the dialog of"},
		{.name = "inputUuid", .description = "UUID of the input to open the dialog of"},
	}};
};

template <>
struct Documentation<ObsWebSocket::Protocol::OpenInputInteractDialogRequest, ObsWebSocket::Protocol::ObsCatalog> {
	static constexpr std::array<FieldDoc, 2> fields = {{
		{.name = "inputName", .description = "Name of the input to open the dialog of"},
		{.name = "inputUuid", .description = "UUID of the input to open the dialog of"},
	}};
};

template <>
struct Documentation<ObsWebSocket::Protocol::GetMonitorListResponse, ObsWebSocket::Protocol::ObsCatalog> {
	static constexpr std::array<FieldDoc, 1> fields = {{
		{.name = "monitors", .description = "a list of detected monitors with some information"},
	}};
};

template <>
struct Documentation<ObsWebSocket::Protocol::OpenVideoMixProjectorRequest, ObsWebSocket::Protocol::ObsCatalog> {
	static constexpr std::array<FieldDoc, 3> fields = {{
		{.name = "videoMixType", .description = "Type of mix to open"},
		{.name = "monitorIndex", .description = "Monitor index, use `GetMonitorList` to obtain index"},
		{.name = "projectorGeometry", .description = "Size/Position data for a windowed projector, in Qt Base64 encoded format. Mutually exclusive with `monitorIndex`"},
	}};
};

template <>
struct Documentation<ObsWebSocket::Protocol::OpenSourceProjectorRequest, ObsWebSocket::Protocol::ObsCatalog> {
	static constexpr std::array<FieldDoc, 5> fields = {{
		{.name = "canvasUuid", .description = "UUID of the canvas the source is in, if using the sourceName field"},
		{.name = "sourceName", .description = "Name of the source to open a projector for"},
		{.name = "sourceUuid", .description = "UUID of the source to open a projector for"},
		{.name = "monitorIndex", .description = "Monitor index, use `GetMonitorList` to obtain index"},
		{.name = "projectorGeometry", .description = "Size/Position data for a windowed projector, in Qt Base64 encoded format. Mutually exclusive with `monitorIndex`"},
	}};
};


template <> struct SchemaName<ObsWebSocket::Protocol::GetStudioModeEnabledResponse> { static constexpr std::string_view value = "GetStudioModeEnabledResponse"; };
template <> struct SchemaName<ObsWebSocket::Protocol::SetStudioModeEnabledRequest> { static constexpr std::string_view value = "SetStudioModeEnabledRequest"; };
template <> struct SchemaName<ObsWebSocket::Protocol::OpenInputPropertiesDialogRequest> { static constexpr std::string_view value = "OpenInputPropertiesDialogRequest"; };
template <> struct SchemaName<ObsWebSocket::Protocol::OpenInputFiltersDialogRequest> { static constexpr std::string_view value = "OpenInputFiltersDialogRequest"; };
template <> struct SchemaName<ObsWebSocket::Protocol::OpenInputInteractDialogRequest> { static constexpr std::string_view value = "OpenInputInteractDialogRequest"; };
template <> struct SchemaName<ObsWebSocket::Protocol::GetMonitorListResponse> { static constexpr std::string_view value = "GetMonitorListResponse"; };
template <> struct SchemaName<ObsWebSocket::Protocol::OpenVideoMixProjectorRequest> { static constexpr std::string_view value = "OpenVideoMixProjectorRequest"; };
template <> struct SchemaName<ObsWebSocket::Protocol::OpenSourceProjectorRequest> { static constexpr std::string_view value = "OpenSourceProjectorRequest"; };

} // namespace rfl

namespace ObsWebSocket::Protocol {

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

template <>
struct RequestContract<GetStudioModeEnabledProc> {
	static constexpr RequestContractMeta meta{
		.description = "Gets whether studio is enabled.",
		.category = "ui",
		.complexity = 1,
		.initialVersion = "5.0.0",
		.rpcVersion = -1,
	};
};

template <>
struct RequestContract<SetStudioModeEnabledProc> {
	static constexpr RequestContractMeta meta{
		.description = "Enables or disables studio mode",
		.category = "ui",
		.complexity = 1,
		.initialVersion = "5.0.0",
		.rpcVersion = -1,
	};
};

template <>
struct RequestContract<OpenInputPropertiesDialogProc> {
	static constexpr RequestContractMeta meta{
		.description = "Opens the properties dialog of an input.",
		.category = "ui",
		.complexity = 1,
		.initialVersion = "5.0.0",
		.rpcVersion = -1,
	};
};

template <>
struct RequestContract<OpenInputFiltersDialogProc> {
	static constexpr RequestContractMeta meta{
		.description = "Opens the filters dialog of an input.",
		.category = "ui",
		.complexity = 1,
		.initialVersion = "5.0.0",
		.rpcVersion = -1,
	};
};

template <>
struct RequestContract<OpenInputInteractDialogProc> {
	static constexpr RequestContractMeta meta{
		.description = "Opens the interact dialog of an input.",
		.category = "ui",
		.complexity = 1,
		.initialVersion = "5.0.0",
		.rpcVersion = -1,
	};
};

template <>
struct RequestContract<GetMonitorListProc> {
	static constexpr RequestContractMeta meta{
		.description = "Gets a list of connected monitors and information about them.",
		.category = "ui",
		.complexity = 2,
		.initialVersion = "5.0.0",
		.rpcVersion = -1,
	};
};

template <>
struct RequestContract<OpenVideoMixProjectorProc> {
	static constexpr RequestContractMeta meta{
		.description = "Opens a projector for a specific output video mix.\n\nMix types:\n\n- `OBS_WEBSOCKET_VIDEO_MIX_TYPE_PREVIEW`\n- `OBS_WEBSOCKET_VIDEO_MIX_TYPE_PROGRAM`\n- `OBS_WEBSOCKET_VIDEO_MIX_TYPE_MULTIVIEW`\n\nNote: This request serves to provide feature parity with 4.x. It is very likely to be changed/deprecated in a future release.",
		.category = "ui",
		.complexity = 3,
		.initialVersion = "5.0.0",
		.rpcVersion = -1,
	};
};

template <>
struct RequestContract<OpenSourceProjectorProc> {
	static constexpr RequestContractMeta meta{
		.description = "Opens a projector for a source.\n\nNote: This request serves to provide feature parity with 4.x. It is very likely to be changed/deprecated in a future release.",
		.category = "ui",
		.complexity = 3,
		.initialVersion = "5.0.0",
		.rpcVersion = -1,
	};
};

} // namespace ObsWebSocket::Protocol
