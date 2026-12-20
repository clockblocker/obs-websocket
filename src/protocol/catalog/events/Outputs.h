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

#include "../../events/Outputs.h"
#include "../CatalogMeta.h"

namespace ObsWebSocket::Protocol {

struct OutputsEventDocs {
	static constexpr auto entries = []() consteval {
		constexpr auto d = ObsCategoryBuilder("outputs");
		return rfl::doc_section(
			d.proc<StreamStateChangedEvent>(
				{.description = "The state of the stream output has changed.", .complexity = 2},
				rfl::data_fields({
					{"outputActive", "Whether the output is active"},
					{"outputState", "The specific state of the output"},
				})),
			d.proc<RecordStateChangedEvent>(
				{.description = "The state of the record output has changed.", .complexity = 2},
				rfl::data_fields({
					{"outputActive", "Whether the output is active"},
					{"outputState", "The specific state of the output"},
					{"outputPath", "File name for the saved recording, if record stopped. `null` otherwise"},
				})),
			d.proc<RecordFileChangedEvent>(
				{.description = "The record output has started writing to a new file. For example, when a file split happens.", .complexity = 2, .initialVersion = "5.5.0"},
				rfl::data_fields({
					{"newOutputPath", "File name that the output has begun writing to"},
				})),
			d.proc<ReplayBufferStateChangedEvent>(
				{.description = "The state of the replay buffer output has changed.", .complexity = 2},
				rfl::data_fields({
					{"outputActive", "Whether the output is active"},
					{"outputState", "The specific state of the output"},
				})),
			d.proc<VirtualcamStateChangedEvent>(
				{.description = "The state of the virtualcam output has changed.", .complexity = 2},
				rfl::data_fields({
					{"outputActive", "Whether the output is active"},
					{"outputState", "The specific state of the output"},
				})),
			d.proc<ReplayBufferSavedEvent>(
				{.description = "The replay buffer has been saved.", .complexity = 2},
				rfl::data_fields({
					{"savedReplayPath", "Path of the saved replay file"},
				})));
	}();
};

} // namespace ObsWebSocket::Protocol
