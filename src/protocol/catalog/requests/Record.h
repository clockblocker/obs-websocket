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

#include "../../procedures/Record.h"
#include "../CatalogMeta.h"

namespace ObsWebSocket::Protocol {

struct RecordRequestDocs {
	static constexpr auto entries = []() consteval {
		constexpr auto d = ObsCategoryBuilder("record");
		return rfl::doc_section(
			d.proc<GetRecordStatusProc>(
				{.description = "Gets the status of the record output.", .complexity = 2},
				rfl::resp_fields({
					{"outputActive", "Whether the output is active"},
					{"outputPaused", "Whether the output is paused"},
					{"outputTimecode", "Current formatted timecode string for the output"},
					{"outputDuration", "Current duration in milliseconds for the output"},
					{"outputBytes", "Number of bytes sent by the output"},
				})),
			d.proc<ToggleRecordProc>(
				{.description = "Toggles the status of the record output."},
				rfl::resp_fields({
					{"outputActive", "The new active state of the output"},
				})),
			d.proc<StartRecordProc>({.description = "Starts the record output."}),
			d.proc<StopRecordProc>(
				{.description = "Stops the record output."},
				rfl::resp_fields({
					{"outputPath", "File name for the saved recording"},
				})),
			d.proc<ToggleRecordPauseProc>(
				{.description = "Toggles pause on the record output."},
				rfl::resp_fields({
					{"outputPaused", "Whether the recording output is now paused"},
				}),
				d.resp_extras({
					{.wireName = "outputPaused", .hiddenFromCatalog = true},
				})),
			d.proc<PauseRecordProc>({.description = "Pauses the record output."}),
			d.proc<ResumeRecordProc>({.description = "Resumes the record output."}),
			d.proc<SplitRecordFileProc>({.description = "Splits the current file being recorded into a new file.", .complexity = 2, .initialVersion = "5.5.0"}),
			d.proc<CreateRecordChapterProc>(
				{.description = "Adds a new chapter marker to the file currently being recorded.\n\nNote: As of OBS 30.2.0, the only file format supporting this feature is Hybrid MP4.", .complexity = 2, .initialVersion = "5.5.0"},
				rfl::req_fields({
					{"chapterName", "Name of the new chapter"},
				})));
	}();
};

} // namespace ObsWebSocket::Protocol
