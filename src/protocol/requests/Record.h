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

struct GetRecordStatusResponse {
	bool outputActive = false;
	bool outputPaused = false;
	std::string outputTimecode;
	uint64_t outputDuration = 0;
	uint64_t outputBytes = 0;
};

struct ToggleRecordResponse {
	bool outputActive = false;
};

struct StopRecordResponse {
	std::string outputPath;
};

struct ToggleRecordPauseResponse {
	bool outputPaused = false;
};

struct CreateRecordChapterRequest {
	std::optional<NonEmptyString> chapterName;
};

} // namespace ObsWebSocket::Protocol

namespace rfl {

template <>
struct Metadata<ObsWebSocket::Protocol::GetRecordStatusResponse> {
	static constexpr std::array<FieldMeta, 5> fields = {{
		{.name = "outputActive", .description = "Whether the output is active"},
		{.name = "outputPaused", .description = "Whether the output is paused"},
		{.name = "outputTimecode", .description = "Current formatted timecode string for the output"},
		{.name = "outputDuration", .description = "Current duration in milliseconds for the output"},
		{.name = "outputBytes", .description = "Number of bytes sent by the output"},
	}};
};

template <>
struct Metadata<ObsWebSocket::Protocol::ToggleRecordResponse> {
	static constexpr std::array<FieldMeta, 1> fields = {{
		{.name = "outputActive", .description = "The new active state of the output"},
	}};
};

template <>
struct Metadata<ObsWebSocket::Protocol::StopRecordResponse> {
	static constexpr std::array<FieldMeta, 1> fields = {{
		{.name = "outputPath", .description = "File name for the saved recording"},
	}};
};

template <>
struct Metadata<ObsWebSocket::Protocol::ToggleRecordPauseResponse> {
	static constexpr std::array<FieldMeta, 1> fields = {{
		{.name = "outputPaused", .description = "Whether the recording output is now paused"},
	}};
};

template <>
struct Metadata<ObsWebSocket::Protocol::CreateRecordChapterRequest> {
	static constexpr std::array<FieldMeta, 1> fields = {{
		{.name = "chapterName", .description = "Name of the new chapter"},
	}};
};

template <> struct SchemaName<ObsWebSocket::Protocol::GetRecordStatusResponse> { static constexpr std::string_view value = "GetRecordStatusResponse"; };
template <> struct SchemaName<ObsWebSocket::Protocol::ToggleRecordResponse> { static constexpr std::string_view value = "ToggleRecordResponse"; };
template <> struct SchemaName<ObsWebSocket::Protocol::StopRecordResponse> { static constexpr std::string_view value = "StopRecordResponse"; };
template <> struct SchemaName<ObsWebSocket::Protocol::ToggleRecordPauseResponse> { static constexpr std::string_view value = "ToggleRecordPauseResponse"; };
template <> struct SchemaName<ObsWebSocket::Protocol::CreateRecordChapterRequest> { static constexpr std::string_view value = "CreateRecordChapterRequest"; };

} // namespace rfl

namespace ObsWebSocket::Protocol {

template <>
struct FieldCatalogExtras<ToggleRecordPauseResponse> {
	static constexpr std::array<FieldCatalogExtra, 1> entries = {{
		{.wireName = "outputPaused", .hiddenFromCatalog = true},
	}};
};

using GetRecordStatusProc = rfl::rpc::Procedure<"GetRecordStatus", EmptyPayload, GetRecordStatusResponse>;
template <>
struct RequestContract<GetRecordStatusProc> {
	static constexpr RequestContractMeta meta{
		.description = "Gets the status of the record output.",
		.category = "record",
		.complexity = 2,
		.initialVersion = "5.0.0",
		.rpcVersion = -1,
	};
};

using ToggleRecordProc = rfl::rpc::Procedure<"ToggleRecord", EmptyPayload, ToggleRecordResponse>;
template <>
struct RequestContract<ToggleRecordProc> {
	static constexpr RequestContractMeta meta{
		.description = "Toggles the status of the record output.",
		.category = "record",
		.complexity = 1,
		.initialVersion = "5.0.0",
		.rpcVersion = -1,
	};
};

using StartRecordProc = rfl::rpc::Procedure<"StartRecord", EmptyPayload, EmptyPayload>;
template <>
struct RequestContract<StartRecordProc> {
	static constexpr RequestContractMeta meta{
		.description = "Starts the record output.",
		.category = "record",
		.complexity = 1,
		.initialVersion = "5.0.0",
		.rpcVersion = -1,
	};
};

using StopRecordProc = rfl::rpc::Procedure<"StopRecord", EmptyPayload, StopRecordResponse>;
template <>
struct RequestContract<StopRecordProc> {
	static constexpr RequestContractMeta meta{
		.description = "Stops the record output.",
		.category = "record",
		.complexity = 1,
		.initialVersion = "5.0.0",
		.rpcVersion = -1,
	};
};

using ToggleRecordPauseProc = rfl::rpc::Procedure<"ToggleRecordPause", EmptyPayload, ToggleRecordPauseResponse>;
template <>
struct RequestContract<ToggleRecordPauseProc> {
	static constexpr RequestContractMeta meta{
		.description = "Toggles pause on the record output.",
		.category = "record",
		.complexity = 1,
		.initialVersion = "5.0.0",
		.rpcVersion = -1,
	};
};

using PauseRecordProc = rfl::rpc::Procedure<"PauseRecord", EmptyPayload, EmptyPayload>;
template <>
struct RequestContract<PauseRecordProc> {
	static constexpr RequestContractMeta meta{
		.description = "Pauses the record output.",
		.category = "record",
		.complexity = 1,
		.initialVersion = "5.0.0",
		.rpcVersion = -1,
	};
};

using ResumeRecordProc = rfl::rpc::Procedure<"ResumeRecord", EmptyPayload, EmptyPayload>;
template <>
struct RequestContract<ResumeRecordProc> {
	static constexpr RequestContractMeta meta{
		.description = "Resumes the record output.",
		.category = "record",
		.complexity = 1,
		.initialVersion = "5.0.0",
		.rpcVersion = -1,
	};
};

using SplitRecordFileProc = rfl::rpc::Procedure<"SplitRecordFile", EmptyPayload, EmptyPayload>;
template <>
struct RequestContract<SplitRecordFileProc> {
	static constexpr RequestContractMeta meta{
		.description = "Splits the current file being recorded into a new file.",
		.category = "record",
		.complexity = 2,
		.initialVersion = "5.5.0",
		.rpcVersion = -1,
	};
};

using CreateRecordChapterProc = rfl::rpc::Procedure<"CreateRecordChapter", CreateRecordChapterRequest, EmptyPayload>;
template <>
struct RequestContract<CreateRecordChapterProc> {
	static constexpr RequestContractMeta meta{
		.description = "Adds a new chapter marker to the file currently being recorded.\n\nNote: As of OBS 30.2.0, the only file format supporting this feature is Hybrid MP4.",
		.category = "record",
		.complexity = 2,
		.initialVersion = "5.5.0",
		.rpcVersion = -1,
	};
};

using RecordRequestProcedures = rfl::rpc::Group<
	GetRecordStatusProc,
	ToggleRecordProc,
	StartRecordProc,
	StopRecordProc,
	ToggleRecordPauseProc,
	PauseRecordProc,
	ResumeRecordProc,
	SplitRecordFileProc,
	CreateRecordChapterProc
>;

} // namespace ObsWebSocket::Protocol
