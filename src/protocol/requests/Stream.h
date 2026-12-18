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

struct GetStreamStatusResponse {
	bool outputActive = false;
	bool outputReconnecting = false;
	std::string outputTimecode;
	uint64_t outputDuration = 0;
	float outputCongestion = 0.0f;
	uint64_t outputBytes = 0;
	int outputSkippedFrames = 0;
	int outputTotalFrames = 0;
};

struct ToggleStreamResponse {
	bool outputActive = false;
};

struct SendStreamCaptionRequest {
	std::string captionText;
};

} // namespace ObsWebSocket::Protocol

namespace rfl {

template <>
struct Metadata<ObsWebSocket::Protocol::GetStreamStatusResponse> {
	static constexpr std::array<FieldMeta, 8> fields = {{
		{.name = "outputActive", .description = "Whether the output is active"},
		{.name = "outputReconnecting", .description = "Whether the output is currently reconnecting"},
		{.name = "outputTimecode", .description = "Current formatted timecode string for the output"},
		{.name = "outputDuration", .description = "Current duration in milliseconds for the output"},
		{.name = "outputCongestion", .description = "Congestion of the output"},
		{.name = "outputBytes", .description = "Number of bytes sent by the output"},
		{.name = "outputSkippedFrames", .description = "Number of frames skipped by the output's process"},
		{.name = "outputTotalFrames", .description = "Total number of frames delivered by the output's process"},
	}};
};

template <>
struct Metadata<ObsWebSocket::Protocol::ToggleStreamResponse> {
	static constexpr std::array<FieldMeta, 1> fields = {{
		{.name = "outputActive", .description = "New state of the stream output"},
	}};
};

template <>
struct Metadata<ObsWebSocket::Protocol::SendStreamCaptionRequest> {
	static constexpr std::array<FieldMeta, 1> fields = {{
		{.name = "captionText", .description = "Caption text"},
	}};
};

template <> struct SchemaName<ObsWebSocket::Protocol::GetStreamStatusResponse> { static constexpr std::string_view value = "GetStreamStatusResponse"; };
template <> struct SchemaName<ObsWebSocket::Protocol::ToggleStreamResponse> { static constexpr std::string_view value = "ToggleStreamResponse"; };
template <> struct SchemaName<ObsWebSocket::Protocol::SendStreamCaptionRequest> { static constexpr std::string_view value = "SendStreamCaptionRequest"; };

} // namespace rfl

namespace ObsWebSocket::Protocol {

using GetStreamStatusProc = rfl::rpc::Procedure<"GetStreamStatus", EmptyPayload, GetStreamStatusResponse>;
template <>
struct RequestContract<GetStreamStatusProc> {
	static constexpr RequestContractMeta meta{
		.description = "Gets the status of the stream output.",
		.category = "stream",
		.complexity = 2,
		.initialVersion = "5.0.0",
		.rpcVersion = -1,
	};
};

using ToggleStreamProc = rfl::rpc::Procedure<"ToggleStream", EmptyPayload, ToggleStreamResponse>;
template <>
struct RequestContract<ToggleStreamProc> {
	static constexpr RequestContractMeta meta{
		.description = "Toggles the status of the stream output.",
		.category = "stream",
		.complexity = 1,
		.initialVersion = "5.0.0",
		.rpcVersion = -1,
	};
};

using StartStreamProc = rfl::rpc::Procedure<"StartStream", EmptyPayload, EmptyPayload>;
template <>
struct RequestContract<StartStreamProc> {
	static constexpr RequestContractMeta meta{
		.description = "Starts the stream output.",
		.category = "stream",
		.complexity = 1,
		.initialVersion = "5.0.0",
		.rpcVersion = -1,
	};
};

using StopStreamProc = rfl::rpc::Procedure<"StopStream", EmptyPayload, EmptyPayload>;
template <>
struct RequestContract<StopStreamProc> {
	static constexpr RequestContractMeta meta{
		.description = "Stops the stream output.",
		.category = "stream",
		.complexity = 1,
		.initialVersion = "5.0.0",
		.rpcVersion = -1,
	};
};

using SendStreamCaptionProc = rfl::rpc::Procedure<"SendStreamCaption", SendStreamCaptionRequest, EmptyPayload>;
template <>
struct RequestContract<SendStreamCaptionProc> {
	static constexpr RequestContractMeta meta{
		.description = "Sends CEA-608 caption text over the stream output.",
		.category = "stream",
		.complexity = 2,
		.initialVersion = "5.0.0",
		.rpcVersion = -1,
	};
};

using StreamRequestProcedures = rfl::rpc::Group<
	GetStreamStatusProc,
	ToggleStreamProc,
	StartStreamProc,
	StopStreamProc,
	SendStreamCaptionProc
>;

} // namespace ObsWebSocket::Protocol
