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

#include "../../procedures/Stream.h"
#include "../CatalogMeta.h"

namespace ObsWebSocket::Protocol {

struct StreamRequestDocs {
	static constexpr auto entries = []() consteval {
		constexpr auto d = ObsCategoryBuilder("stream");
		return rfl::doc_section(
			d.proc<GetStreamStatusProc>(
				{.description = "Gets the status of the stream output.", .complexity = 2},
				rfl::resp_fields({
					{"outputActive", "Whether the output is active"},
					{"outputReconnecting", "Whether the output is currently reconnecting"},
					{"outputTimecode", "Current formatted timecode string for the output"},
					{"outputDuration", "Current duration in milliseconds for the output"},
					{"outputCongestion", "Congestion of the output"},
					{"outputBytes", "Number of bytes sent by the output"},
					{"outputSkippedFrames", "Number of frames skipped by the output's process"},
					{"outputTotalFrames", "Total number of frames delivered by the output's process"},
				})),
			d.proc<ToggleStreamProc>(
				{.description = "Toggles the status of the stream output."},
				rfl::resp_fields({
					{"outputActive", "New state of the stream output"},
				})),
			d.proc<StartStreamProc>({.description = "Starts the stream output."}),
			d.proc<StopStreamProc>({.description = "Stops the stream output."}),
			d.proc<SendStreamCaptionProc>(
				{.description = "Sends CEA-608 caption text over the stream output.", .complexity = 2},
				rfl::req_fields({
					{"captionText", "Caption text"},
				})));
	}();
};

} // namespace ObsWebSocket::Protocol
