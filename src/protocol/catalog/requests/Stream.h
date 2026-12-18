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

#include "../../procedures/Stream.h"
#include "../CatalogMeta.h"

namespace rfl {

template <>
struct Documentation<ObsWebSocket::Protocol::GetStreamStatusResponse, ObsWebSocket::Protocol::ObsCatalog> {
	static constexpr std::array<FieldDoc, 8> fields = {{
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
struct Documentation<ObsWebSocket::Protocol::ToggleStreamResponse, ObsWebSocket::Protocol::ObsCatalog> {
	static constexpr std::array<FieldDoc, 1> fields = {{
		{.name = "outputActive", .description = "New state of the stream output"},
	}};
};

template <>
struct Documentation<ObsWebSocket::Protocol::SendStreamCaptionRequest, ObsWebSocket::Protocol::ObsCatalog> {
	static constexpr std::array<FieldDoc, 1> fields = {{
		{.name = "captionText", .description = "Caption text"},
	}};
};


template <> struct SchemaName<ObsWebSocket::Protocol::GetStreamStatusResponse> { static constexpr std::string_view value = "GetStreamStatusResponse"; };
template <> struct SchemaName<ObsWebSocket::Protocol::ToggleStreamResponse> { static constexpr std::string_view value = "ToggleStreamResponse"; };
template <> struct SchemaName<ObsWebSocket::Protocol::SendStreamCaptionRequest> { static constexpr std::string_view value = "SendStreamCaptionRequest"; };

} // namespace rfl

namespace ObsWebSocket::Protocol {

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

} // namespace ObsWebSocket::Protocol
