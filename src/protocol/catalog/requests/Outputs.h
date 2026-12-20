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

#include "../../procedures/Outputs.h"
#include "../CatalogMeta.h"
#include "../SelectorProse.h"

namespace ObsWebSocket::Protocol {

struct OutputsRequestDocs {
	static constexpr auto entries = []() consteval {
		constexpr auto d = ObsCategoryBuilder("outputs");
		return rfl::doc_section(
			d.proc<GetVirtualCamStatusProc>(
				{.description = "Gets the status of the virtualcam output."},
				rfl::resp_fields({
					{"outputActive", "Whether the output is active"},
				})),
			d.proc<ToggleVirtualCamProc>(
				{.description = "Toggles the state of the virtualcam output."},
				rfl::resp_fields({
					{"outputActive", "Whether the output is active"},
				})),
			d.proc<StartVirtualCamProc>({.description = "Starts the virtualcam output."}),
			d.proc<StopVirtualCamProc>({.description = "Stops the virtualcam output."}),
			d.proc<GetReplayBufferStatusProc>(
				{.description = "Gets the status of the replay buffer output."},
				rfl::resp_fields({
					{"outputActive", "Whether the output is active"},
				})),
			d.proc<ToggleReplayBufferProc>(
				{.description = "Toggles the state of the replay buffer output."},
				rfl::resp_fields({
					{"outputActive", "Whether the output is active"},
				})),
			d.proc<StartReplayBufferProc>({.description = "Starts the replay buffer output."}),
			d.proc<StopReplayBufferProc>({.description = "Stops the replay buffer output."}),
			d.proc<SaveReplayBufferProc>({.description = "Saves the contents of the replay buffer output."}),
			d.proc<GetLastReplayBufferReplayProc>(
				{.description = "Gets the filename of the last replay buffer save file.", .complexity = 2},
				rfl::resp_fields({
					{"savedReplayPath", "File path"},
				})),
			d.proc<GetOutputListProc>(
				{.description = "Gets the list of available outputs.", .complexity = 4},
				rfl::resp_fields({
					{"outputs", "Array of outputs"},
				})),
			d.proc<GetOutputStatusProc>(
				{.description = "Gets the status of an output.", .complexity = 4},
				rfl::resp_fields({
					{"outputActive", "Whether the output is active"},
					{"outputReconnecting", "Whether the output is reconnecting"},
					{"outputTimecode", "Current formatted timecode string for the output"},
					{"outputDuration", "Current duration in milliseconds for the output"},
					{"outputCongestion", "Congestion of the output"},
					{"outputBytes", "Number of bytes sent by the output"},
					{"outputSkippedFrames", "Number of frames skipped by the output's process"},
					{"outputTotalFrames", "Total number of frames delivered by the output's process"},
				})),
			d.proc<ToggleOutputProc>(
				{.description = "Toggles the status of an output.", .complexity = 4},
				rfl::resp_fields({
					{"outputActive", "Whether the output is active"},
				})),
			d.proc<StartOutputProc>({.description = "Starts an output.", .complexity = 4}),
			d.proc<StopOutputProc>({.description = "Stops an output.", .complexity = 4}),
			d.proc<GetOutputSettingsProc>(
				{.description = "Gets the settings of an output.", .complexity = 4},
				rfl::resp_fields({
					{"outputSettings", "Output settings"},
				})),
			d.proc<SetOutputSettingsProc>(
				{.description = "Sets the settings of an output.", .complexity = 4},
				rfl::req_fields({
					{"outputSettings", "Output settings"},
				})));
	}();
};

} // namespace ObsWebSocket::Protocol
