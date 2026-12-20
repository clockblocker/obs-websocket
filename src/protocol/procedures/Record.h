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

#include <cstdint>
#include <optional>
#include <string>

#include <rfl/rpc/Types.hpp>

#include "../types/EmptyPayload.h"
#include "../types/Validation.h"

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

using GetRecordStatusProc = rfl::rpc::Procedure<"GetRecordStatus", EmptyPayload, GetRecordStatusResponse>;
using ToggleRecordProc = rfl::rpc::Procedure<"ToggleRecord", EmptyPayload, ToggleRecordResponse>;
using StartRecordProc = rfl::rpc::Procedure<"StartRecord", EmptyPayload, EmptyPayload>;
using StopRecordProc = rfl::rpc::Procedure<"StopRecord", EmptyPayload, StopRecordResponse>;
using ToggleRecordPauseProc = rfl::rpc::Procedure<"ToggleRecordPause", EmptyPayload, ToggleRecordPauseResponse>;
using PauseRecordProc = rfl::rpc::Procedure<"PauseRecord", EmptyPayload, EmptyPayload>;
using ResumeRecordProc = rfl::rpc::Procedure<"ResumeRecord", EmptyPayload, EmptyPayload>;
using SplitRecordFileProc = rfl::rpc::Procedure<"SplitRecordFile", EmptyPayload, EmptyPayload>;
using CreateRecordChapterProc = rfl::rpc::Procedure<"CreateRecordChapter", CreateRecordChapterRequest, EmptyPayload>;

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
