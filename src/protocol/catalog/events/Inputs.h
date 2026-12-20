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

#include "../../events/Inputs.h"
#include "../CatalogMeta.h"

namespace ObsWebSocket::Protocol {

struct InputsEventDocs {
	static constexpr auto entries = []() consteval {
		constexpr auto d = ObsCategoryBuilder("inputs");
		return rfl::doc_section(
			d.proc<InputCreatedEvent>(
				{.description = "An input has been created.", .complexity = 2},
				rfl::data_fields({
					{"inputName", "Name of the input"},
					{"inputUuid", "UUID of the input"},
					{"inputKind", "The kind of the input"},
					{"unversionedInputKind", "The unversioned kind of input (aka no `_v2` stuff)"},
					{"inputKindCaps", "Bitflag value for the caps that an input supports. See obs_source_info.output_flags in the libobs docs"},
					{"inputSettings", "The settings configured to the input when it was created"},
					{"defaultInputSettings", "The default settings for the input"},
				})),
			d.proc<InputRemovedEvent>(
				{.description = "An input has been removed.", .complexity = 2},
				rfl::data_fields({
					{"inputName", "Name of the input"},
					{"inputUuid", "UUID of the input"},
				})),
			d.proc<InputNameChangedEvent>(
				{.description = "The name of an input has changed.", .complexity = 2},
				rfl::data_fields({
					{"inputUuid", "UUID of the input"},
					{"oldInputName", "Old name of the input"},
					{"inputName", "New name of the input"},
				})),
			d.proc<InputSettingsChangedEvent>(
				{.description = "An input's settings have changed (been updated).\n\nNote: On some inputs, changing values in the properties dialog will cause an immediate update. Pressing the \"Cancel\" button will revert the settings, resulting in another event being fired.", .complexity = 3, .initialVersion = "5.4.0"},
				rfl::data_fields({
					{"inputName", "Name of the input"},
					{"inputUuid", "UUID of the input"},
					{"inputSettings", "New settings object of the input"},
				})),
			d.proc<InputActiveStateChangedEvent>(
				{.description = "An input's active state has changed.\n\nWhen an input is active, it means it's being shown by the program feed.", .complexity = 3},
				rfl::data_fields({
					{"inputName", "Name of the input"},
					{"inputUuid", "UUID of the input"},
					{"videoActive", "Whether the input is active"},
				})),
			d.proc<InputShowStateChangedEvent>(
				{.description = "An input's show state has changed.\n\nWhen an input is showing, it means it's being shown by the preview or a dialog.", .complexity = 3},
				rfl::data_fields({
					{"inputName", "Name of the input"},
					{"inputUuid", "UUID of the input"},
					{"videoShowing", "Whether the input is showing"},
				})),
			d.proc<InputMuteStateChangedEvent>(
				{.description = "An input's mute state has changed.", .complexity = 2},
				rfl::data_fields({
					{"inputName", "Name of the input"},
					{"inputUuid", "UUID of the input"},
					{"inputMuted", "Whether the input is muted"},
				})),
			d.proc<InputVolumeChangedEvent>(
				{.description = "An input's volume level has changed.", .complexity = 3},
				rfl::data_fields({
					{"inputName", "Name of the input"},
					{"inputUuid", "UUID of the input"},
					{"inputVolumeMul", "New volume level multiplier"},
					{"inputVolumeDb", "New volume level in dB"},
				})),
			d.proc<InputAudioBalanceChangedEvent>(
				{.description = "The audio balance value of an input has changed.", .complexity = 2},
				rfl::data_fields({
					{"inputName", "Name of the input"},
					{"inputUuid", "UUID of the input"},
					{"inputAudioBalance", "New audio balance value of the input"},
				})),
			d.proc<InputAudioSyncOffsetChangedEvent>(
				{.description = "The sync offset of an input has changed.", .complexity = 3},
				rfl::data_fields({
					{"inputName", "Name of the input"},
					{"inputUuid", "UUID of the input"},
					{"inputAudioSyncOffset", "New sync offset in milliseconds"},
				})),
			d.proc<InputAudioTracksChangedEvent>(
				{.description = "The audio tracks of an input have changed.", .complexity = 3},
				rfl::data_fields({
					{"inputName", "Name of the input"},
					{"inputUuid", "UUID of the input"},
					{"inputAudioTracks", "Object of audio tracks along with their associated enable states"},
				})),
			d.proc<InputAudioMonitorTypeChangedEvent>(
				{.description = "The monitor type of an input has changed.\n\nAvailable types are:\n\n- `OBS_MONITORING_TYPE_NONE`\n- `OBS_MONITORING_TYPE_MONITOR_ONLY`\n- `OBS_MONITORING_TYPE_MONITOR_AND_OUTPUT`", .complexity = 2},
				rfl::data_fields({
					{"inputName", "Name of the input"},
					{"inputUuid", "UUID of the input"},
					{"monitorType", "New monitor type of the input"},
				})),
			d.proc<InputVolumeMetersEvent>(
				{.description = "A high-volume event providing volume levels of all active inputs every 50 milliseconds.", .complexity = 4},
				rfl::data_fields({
					{"inputs", "Array of active inputs with their associated volume levels"},
				})));
	}();
};

} // namespace ObsWebSocket::Protocol
