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

#include "../../procedures/Outputs.h"
#include "../CatalogMeta.h"

namespace rfl {

template <>
struct Documentation<ObsWebSocket::Protocol::GetVirtualCamStatusResponse, ObsWebSocket::Protocol::ObsCatalog> {
	static constexpr std::array<FieldDoc, 1> fields = {{
		{.name = "outputActive", .description = "Whether the output is active"},
	}};
};

template <>
struct Documentation<ObsWebSocket::Protocol::ToggleVirtualCamResponse, ObsWebSocket::Protocol::ObsCatalog> {
	static constexpr std::array<FieldDoc, 1> fields = {{
		{.name = "outputActive", .description = "Whether the output is active"},
	}};
};

template <>
struct Documentation<ObsWebSocket::Protocol::GetReplayBufferStatusResponse, ObsWebSocket::Protocol::ObsCatalog> {
	static constexpr std::array<FieldDoc, 1> fields = {{
		{.name = "outputActive", .description = "Whether the output is active"},
	}};
};

template <>
struct Documentation<ObsWebSocket::Protocol::ToggleReplayBufferResponse, ObsWebSocket::Protocol::ObsCatalog> {
	static constexpr std::array<FieldDoc, 1> fields = {{
		{.name = "outputActive", .description = "Whether the output is active"},
	}};
};

template <>
struct Documentation<ObsWebSocket::Protocol::GetLastReplayBufferReplayResponse, ObsWebSocket::Protocol::ObsCatalog> {
	static constexpr std::array<FieldDoc, 1> fields = {{
		{.name = "savedReplayPath", .description = "File path"},
	}};
};

template <>
struct Documentation<ObsWebSocket::Protocol::GetOutputListResponse, ObsWebSocket::Protocol::ObsCatalog> {
	static constexpr std::array<FieldDoc, 1> fields = {{
		{.name = "outputs", .description = "Array of outputs"},
	}};
};

template <>
struct Documentation<ObsWebSocket::Protocol::GetOutputStatusRequest, ObsWebSocket::Protocol::ObsCatalog> {
	static constexpr std::array<FieldDoc, 1> fields = {{
		{.name = "outputName", .description = "Output name"},
	}};
};

template <>
struct Documentation<ObsWebSocket::Protocol::GetOutputStatusResponse, ObsWebSocket::Protocol::ObsCatalog> {
	static constexpr std::array<FieldDoc, 8> fields = {{
		{.name = "outputActive", .description = "Whether the output is active"},
		{.name = "outputReconnecting", .description = "Whether the output is reconnecting"},
		{.name = "outputTimecode", .description = "Current formatted timecode string for the output"},
		{.name = "outputDuration", .description = "Current duration in milliseconds for the output"},
		{.name = "outputCongestion", .description = "Congestion of the output"},
		{.name = "outputBytes", .description = "Number of bytes sent by the output"},
		{.name = "outputSkippedFrames", .description = "Number of frames skipped by the output's process"},
		{.name = "outputTotalFrames", .description = "Total number of frames delivered by the output's process"},
	}};
};

template <>
struct Documentation<ObsWebSocket::Protocol::ToggleOutputRequest, ObsWebSocket::Protocol::ObsCatalog> {
	static constexpr std::array<FieldDoc, 1> fields = {{
		{.name = "outputName", .description = "Output name"},
	}};
};

template <>
struct Documentation<ObsWebSocket::Protocol::ToggleOutputResponse, ObsWebSocket::Protocol::ObsCatalog> {
	static constexpr std::array<FieldDoc, 1> fields = {{
		{.name = "outputActive", .description = "Whether the output is active"},
	}};
};

template <>
struct Documentation<ObsWebSocket::Protocol::StartOutputRequest, ObsWebSocket::Protocol::ObsCatalog> {
	static constexpr std::array<FieldDoc, 1> fields = {{
		{.name = "outputName", .description = "Output name"},
	}};
};

template <>
struct Documentation<ObsWebSocket::Protocol::StopOutputRequest, ObsWebSocket::Protocol::ObsCatalog> {
	static constexpr std::array<FieldDoc, 1> fields = {{
		{.name = "outputName", .description = "Output name"},
	}};
};

template <>
struct Documentation<ObsWebSocket::Protocol::GetOutputSettingsRequest, ObsWebSocket::Protocol::ObsCatalog> {
	static constexpr std::array<FieldDoc, 1> fields = {{
		{.name = "outputName", .description = "Output name"},
	}};
};

template <>
struct Documentation<ObsWebSocket::Protocol::GetOutputSettingsResponse, ObsWebSocket::Protocol::ObsCatalog> {
	static constexpr std::array<FieldDoc, 1> fields = {{
		{.name = "outputSettings", .description = "Output settings"},
	}};
};

template <>
struct Documentation<ObsWebSocket::Protocol::SetOutputSettingsRequest, ObsWebSocket::Protocol::ObsCatalog> {
	static constexpr std::array<FieldDoc, 2> fields = {{
		{.name = "outputName", .description = "Output name"},
		{.name = "outputSettings", .description = "Output settings"},
	}};
};


template <> struct SchemaName<ObsWebSocket::Protocol::GetVirtualCamStatusResponse> { static constexpr std::string_view value = "GetVirtualCamStatusResponse"; };
template <> struct SchemaName<ObsWebSocket::Protocol::ToggleVirtualCamResponse> { static constexpr std::string_view value = "ToggleVirtualCamResponse"; };
template <> struct SchemaName<ObsWebSocket::Protocol::GetReplayBufferStatusResponse> { static constexpr std::string_view value = "GetReplayBufferStatusResponse"; };
template <> struct SchemaName<ObsWebSocket::Protocol::ToggleReplayBufferResponse> { static constexpr std::string_view value = "ToggleReplayBufferResponse"; };
template <> struct SchemaName<ObsWebSocket::Protocol::GetLastReplayBufferReplayResponse> { static constexpr std::string_view value = "GetLastReplayBufferReplayResponse"; };
template <> struct SchemaName<ObsWebSocket::Protocol::GetOutputListResponse> { static constexpr std::string_view value = "GetOutputListResponse"; };
template <> struct SchemaName<ObsWebSocket::Protocol::GetOutputStatusRequest> { static constexpr std::string_view value = "GetOutputStatusRequest"; };
template <> struct SchemaName<ObsWebSocket::Protocol::GetOutputStatusResponse> { static constexpr std::string_view value = "GetOutputStatusResponse"; };
template <> struct SchemaName<ObsWebSocket::Protocol::ToggleOutputRequest> { static constexpr std::string_view value = "ToggleOutputRequest"; };
template <> struct SchemaName<ObsWebSocket::Protocol::ToggleOutputResponse> { static constexpr std::string_view value = "ToggleOutputResponse"; };
template <> struct SchemaName<ObsWebSocket::Protocol::StartOutputRequest> { static constexpr std::string_view value = "StartOutputRequest"; };
template <> struct SchemaName<ObsWebSocket::Protocol::StopOutputRequest> { static constexpr std::string_view value = "StopOutputRequest"; };
template <> struct SchemaName<ObsWebSocket::Protocol::GetOutputSettingsRequest> { static constexpr std::string_view value = "GetOutputSettingsRequest"; };
template <> struct SchemaName<ObsWebSocket::Protocol::GetOutputSettingsResponse> { static constexpr std::string_view value = "GetOutputSettingsResponse"; };
template <> struct SchemaName<ObsWebSocket::Protocol::SetOutputSettingsRequest> { static constexpr std::string_view value = "SetOutputSettingsRequest"; };

} // namespace rfl

namespace ObsWebSocket::Protocol {

template <>
struct RequestContract<GetVirtualCamStatusProc> {
	static constexpr RequestContractMeta meta{
		.description = "Gets the status of the virtualcam output.",
		.category = "outputs",
		.complexity = 1,
		.initialVersion = "5.0.0",
		.rpcVersion = -1,
	};
};

template <>
struct RequestContract<ToggleVirtualCamProc> {
	static constexpr RequestContractMeta meta{
		.description = "Toggles the state of the virtualcam output.",
		.category = "outputs",
		.complexity = 1,
		.initialVersion = "5.0.0",
		.rpcVersion = -1,
	};
};

template <>
struct RequestContract<StartVirtualCamProc> {
	static constexpr RequestContractMeta meta{
		.description = "Starts the virtualcam output.",
		.category = "outputs",
		.complexity = 1,
		.initialVersion = "5.0.0",
		.rpcVersion = -1,
	};
};

template <>
struct RequestContract<StopVirtualCamProc> {
	static constexpr RequestContractMeta meta{
		.description = "Stops the virtualcam output.",
		.category = "outputs",
		.complexity = 1,
		.initialVersion = "5.0.0",
		.rpcVersion = -1,
	};
};

template <>
struct RequestContract<GetReplayBufferStatusProc> {
	static constexpr RequestContractMeta meta{
		.description = "Gets the status of the replay buffer output.",
		.category = "outputs",
		.complexity = 1,
		.initialVersion = "5.0.0",
		.rpcVersion = -1,
	};
};

template <>
struct RequestContract<ToggleReplayBufferProc> {
	static constexpr RequestContractMeta meta{
		.description = "Toggles the state of the replay buffer output.",
		.category = "outputs",
		.complexity = 1,
		.initialVersion = "5.0.0",
		.rpcVersion = -1,
	};
};

template <>
struct RequestContract<StartReplayBufferProc> {
	static constexpr RequestContractMeta meta{
		.description = "Starts the replay buffer output.",
		.category = "outputs",
		.complexity = 1,
		.initialVersion = "5.0.0",
		.rpcVersion = -1,
	};
};

template <>
struct RequestContract<StopReplayBufferProc> {
	static constexpr RequestContractMeta meta{
		.description = "Stops the replay buffer output.",
		.category = "outputs",
		.complexity = 1,
		.initialVersion = "5.0.0",
		.rpcVersion = -1,
	};
};

template <>
struct RequestContract<SaveReplayBufferProc> {
	static constexpr RequestContractMeta meta{
		.description = "Saves the contents of the replay buffer output.",
		.category = "outputs",
		.complexity = 1,
		.initialVersion = "5.0.0",
		.rpcVersion = -1,
	};
};

template <>
struct RequestContract<GetLastReplayBufferReplayProc> {
	static constexpr RequestContractMeta meta{
		.description = "Gets the filename of the last replay buffer save file.",
		.category = "outputs",
		.complexity = 2,
		.initialVersion = "5.0.0",
		.rpcVersion = -1,
	};
};

template <>
struct RequestContract<GetOutputListProc> {
	static constexpr RequestContractMeta meta{
		.description = "Gets the list of available outputs.",
		.category = "outputs",
		.complexity = 4,
		.initialVersion = "5.0.0",
		.rpcVersion = -1,
	};
};

template <>
struct RequestContract<GetOutputStatusProc> {
	static constexpr RequestContractMeta meta{
		.description = "Gets the status of an output.",
		.category = "outputs",
		.complexity = 4,
		.initialVersion = "5.0.0",
		.rpcVersion = -1,
	};
};

template <>
struct RequestContract<ToggleOutputProc> {
	static constexpr RequestContractMeta meta{
		.description = "Toggles the status of an output.",
		.category = "outputs",
		.complexity = 4,
		.initialVersion = "5.0.0",
		.rpcVersion = -1,
	};
};

template <>
struct RequestContract<StartOutputProc> {
	static constexpr RequestContractMeta meta{
		.description = "Starts an output.",
		.category = "outputs",
		.complexity = 4,
		.initialVersion = "5.0.0",
		.rpcVersion = -1,
	};
};

template <>
struct RequestContract<StopOutputProc> {
	static constexpr RequestContractMeta meta{
		.description = "Stops an output.",
		.category = "outputs",
		.complexity = 4,
		.initialVersion = "5.0.0",
		.rpcVersion = -1,
	};
};

template <>
struct RequestContract<GetOutputSettingsProc> {
	static constexpr RequestContractMeta meta{
		.description = "Gets the settings of an output.",
		.category = "outputs",
		.complexity = 4,
		.initialVersion = "5.0.0",
		.rpcVersion = -1,
	};
};

template <>
struct RequestContract<SetOutputSettingsProc> {
	static constexpr RequestContractMeta meta{
		.description = "Sets the settings of an output.",
		.category = "outputs",
		.complexity = 4,
		.initialVersion = "5.0.0",
		.rpcVersion = -1,
	};
};

} // namespace ObsWebSocket::Protocol
