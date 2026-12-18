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
#include <cstdint>
#include <optional>
#include <span>
#include <string>
#include <vector>

// Interim Qt keyword collision guard (see Envelopes.h; fixed in reflect-cpp #375).
#pragma push_macro("emit")
#undef emit
#include <rfl/rpc/Types.hpp>
#pragma pop_macro("emit")

#include "../CommonTypes.h"
#include "../ContractMeta.h"

namespace ObsWebSocket::Protocol {

struct GetVirtualCamStatusResponse {
	bool outputActive = false;
};

struct ToggleVirtualCamResponse {
	bool outputActive = false;
};

struct GetReplayBufferStatusResponse {
	bool outputActive = false;
};

struct ToggleReplayBufferResponse {
	bool outputActive = false;
};

struct GetLastReplayBufferReplayResponse {
	std::string savedReplayPath;
};

struct GetOutputListResponse {
	std::vector<OutputEntry> outputs;
};

struct GetOutputStatusRequest {
	NonEmptyString outputName;
};

struct GetOutputStatusResponse {
	bool outputActive = false;
	bool outputReconnecting = false;
	std::string outputTimecode;
	uint64_t outputDuration = 0;
	float outputCongestion = 0.0f;
	uint64_t outputBytes = 0;
	int outputSkippedFrames = 0;
	int outputTotalFrames = 0;
};

struct ToggleOutputRequest {
	NonEmptyString outputName;
};

struct ToggleOutputResponse {
	bool outputActive = false;
};

struct StartOutputRequest {
	NonEmptyString outputName;
};

struct StopOutputRequest {
	NonEmptyString outputName;
};

struct GetOutputSettingsRequest {
	NonEmptyString outputName;
};

struct GetOutputSettingsResponse {
	RawJsonObject outputSettings = MakeEmptyRawJsonObject();
};

struct SetOutputSettingsRequest {
	NonEmptyString outputName;
	RawJsonObject outputSettings;
};

} // namespace ObsWebSocket::Protocol

namespace rfl {

template <>
struct Metadata<ObsWebSocket::Protocol::GetVirtualCamStatusResponse> {
	static constexpr std::array<FieldMeta, 1> fields = {{
		{.name = "outputActive", .description = "Whether the output is active"},
	}};
};

template <>
struct Metadata<ObsWebSocket::Protocol::ToggleVirtualCamResponse> {
	static constexpr std::array<FieldMeta, 1> fields = {{
		{.name = "outputActive", .description = "Whether the output is active"},
	}};
};

template <>
struct Metadata<ObsWebSocket::Protocol::GetReplayBufferStatusResponse> {
	static constexpr std::array<FieldMeta, 1> fields = {{
		{.name = "outputActive", .description = "Whether the output is active"},
	}};
};

template <>
struct Metadata<ObsWebSocket::Protocol::ToggleReplayBufferResponse> {
	static constexpr std::array<FieldMeta, 1> fields = {{
		{.name = "outputActive", .description = "Whether the output is active"},
	}};
};

template <>
struct Metadata<ObsWebSocket::Protocol::GetLastReplayBufferReplayResponse> {
	static constexpr std::array<FieldMeta, 1> fields = {{
		{.name = "savedReplayPath", .description = "File path"},
	}};
};

template <>
struct Metadata<ObsWebSocket::Protocol::GetOutputListResponse> {
	static constexpr std::array<FieldMeta, 1> fields = {{
		{.name = "outputs", .description = "Array of outputs"},
	}};
};

template <>
struct Metadata<ObsWebSocket::Protocol::GetOutputStatusRequest> {
	static constexpr std::array<FieldMeta, 1> fields = {{
		{.name = "outputName", .description = "Output name"},
	}};
};

template <>
struct Metadata<ObsWebSocket::Protocol::GetOutputStatusResponse> {
	static constexpr std::array<FieldMeta, 8> fields = {{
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
struct Metadata<ObsWebSocket::Protocol::ToggleOutputRequest> {
	static constexpr std::array<FieldMeta, 1> fields = {{
		{.name = "outputName", .description = "Output name"},
	}};
};

template <>
struct Metadata<ObsWebSocket::Protocol::ToggleOutputResponse> {
	static constexpr std::array<FieldMeta, 1> fields = {{
		{.name = "outputActive", .description = "Whether the output is active"},
	}};
};

template <>
struct Metadata<ObsWebSocket::Protocol::StartOutputRequest> {
	static constexpr std::array<FieldMeta, 1> fields = {{
		{.name = "outputName", .description = "Output name"},
	}};
};

template <>
struct Metadata<ObsWebSocket::Protocol::StopOutputRequest> {
	static constexpr std::array<FieldMeta, 1> fields = {{
		{.name = "outputName", .description = "Output name"},
	}};
};

template <>
struct Metadata<ObsWebSocket::Protocol::GetOutputSettingsRequest> {
	static constexpr std::array<FieldMeta, 1> fields = {{
		{.name = "outputName", .description = "Output name"},
	}};
};

template <>
struct Metadata<ObsWebSocket::Protocol::GetOutputSettingsResponse> {
	static constexpr std::array<FieldMeta, 1> fields = {{
		{.name = "outputSettings", .description = "Output settings"},
	}};
};

template <>
struct Metadata<ObsWebSocket::Protocol::SetOutputSettingsRequest> {
	static constexpr std::array<FieldMeta, 2> fields = {{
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

using GetVirtualCamStatusProc = rfl::rpc::Procedure<"GetVirtualCamStatus", EmptyPayload, GetVirtualCamStatusResponse>;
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

using ToggleVirtualCamProc = rfl::rpc::Procedure<"ToggleVirtualCam", EmptyPayload, ToggleVirtualCamResponse>;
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

using StartVirtualCamProc = rfl::rpc::Procedure<"StartVirtualCam", EmptyPayload, EmptyPayload>;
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

using StopVirtualCamProc = rfl::rpc::Procedure<"StopVirtualCam", EmptyPayload, EmptyPayload>;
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

using GetReplayBufferStatusProc = rfl::rpc::Procedure<"GetReplayBufferStatus", EmptyPayload, GetReplayBufferStatusResponse>;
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

using ToggleReplayBufferProc = rfl::rpc::Procedure<"ToggleReplayBuffer", EmptyPayload, ToggleReplayBufferResponse>;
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

using StartReplayBufferProc = rfl::rpc::Procedure<"StartReplayBuffer", EmptyPayload, EmptyPayload>;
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

using StopReplayBufferProc = rfl::rpc::Procedure<"StopReplayBuffer", EmptyPayload, EmptyPayload>;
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

using SaveReplayBufferProc = rfl::rpc::Procedure<"SaveReplayBuffer", EmptyPayload, EmptyPayload>;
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

using GetLastReplayBufferReplayProc = rfl::rpc::Procedure<"GetLastReplayBufferReplay", EmptyPayload, GetLastReplayBufferReplayResponse>;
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

using GetOutputListProc = rfl::rpc::Procedure<"GetOutputList", EmptyPayload, GetOutputListResponse>;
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

using GetOutputStatusProc = rfl::rpc::Procedure<"GetOutputStatus", GetOutputStatusRequest, GetOutputStatusResponse>;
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

using ToggleOutputProc = rfl::rpc::Procedure<"ToggleOutput", ToggleOutputRequest, ToggleOutputResponse>;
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

using StartOutputProc = rfl::rpc::Procedure<"StartOutput", StartOutputRequest, EmptyPayload>;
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

using StopOutputProc = rfl::rpc::Procedure<"StopOutput", StopOutputRequest, EmptyPayload>;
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

using GetOutputSettingsProc = rfl::rpc::Procedure<"GetOutputSettings", GetOutputSettingsRequest, GetOutputSettingsResponse>;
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

using SetOutputSettingsProc = rfl::rpc::Procedure<"SetOutputSettings", SetOutputSettingsRequest, EmptyPayload>;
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

using OutputsRequestProcedures = rfl::rpc::Group<
	GetVirtualCamStatusProc,
	ToggleVirtualCamProc,
	StartVirtualCamProc,
	StopVirtualCamProc,
	GetReplayBufferStatusProc,
	ToggleReplayBufferProc,
	StartReplayBufferProc,
	StopReplayBufferProc,
	SaveReplayBufferProc,
	GetLastReplayBufferReplayProc,
	GetOutputListProc,
	GetOutputStatusProc,
	ToggleOutputProc,
	StartOutputProc,
	StopOutputProc,
	GetOutputSettingsProc,
	SetOutputSettingsProc
>;

} // namespace ObsWebSocket::Protocol
