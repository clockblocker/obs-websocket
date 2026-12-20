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

#include "../../procedures/Inputs.h"
#include "../CatalogMeta.h"
#include "../SelectorProse.h"

namespace ObsWebSocket::Protocol {

struct InputsRequestDocs {
	static constexpr auto entries = []() consteval {
		constexpr auto d = ObsCategoryBuilder("inputs");
		return rfl::doc_section(
			d.proc<GetInputListProc>(
				{.description = "Gets an array of all inputs in OBS.", .complexity = 2},
				rfl::req_fields({
					{"inputKind", "Restrict the array to only inputs of the specified kind"},
				}),
				rfl::resp_fields({
					{"inputs", "Array of inputs"},
				}),
				d.req_extras({
					{.wireName = "inputKind", .optionalBehavior = "All kinds included"},
				})),
			d.proc<GetInputKindListProc>(
				{.description = "Gets an array of all available input kinds in OBS.", .complexity = 2},
				rfl::req_fields({
					{"unversioned", "True == Return all kinds as unversioned, False == Return with version suffixes (if available)"},
				}),
				rfl::resp_fields({
					{"inputKinds", "Array of input kinds"},
				}),
				d.req_extras({
					{.wireName = "unversioned", .optionalBehavior = "false"},
				})),
			d.proc<GetSpecialInputsProc>(
				{.description = "Gets the names of all special inputs.", .complexity = 2},
				rfl::resp_fields({
					{"desktop1", "Name of the Desktop Audio input"},
					{"desktop2", "Name of the Desktop Audio 2 input"},
					{"mic1", "Name of the Mic/Auxiliary Audio input"},
					{"mic2", "Name of the Mic/Auxiliary Audio 2 input"},
					{"mic3", "Name of the Mic/Auxiliary Audio 3 input"},
					{"mic4", "Name of the Mic/Auxiliary Audio 4 input"},
				})),
			d.proc<CreateInputProc>(
				{.description = "Creates a new input, adding it as a scene item to the specified scene.", .complexity = 3},
				rfl::req_fields({
					{"sceneName", "Name of the scene to add the input to as a scene item"},
					{"sceneUuid", "UUID of the scene to add the input to as a scene item"},
					{"inputName", "Name of the new input to created"},
					{"inputKind", "The kind of input to be created"},
					{"inputSettings", "Settings object to initialize the input with"},
					{"sceneItemEnabled", "Whether to set the created scene item to enabled or disabled"},
				}),
				rfl::resp_fields({
					{"inputUuid", "UUID of the newly created input"},
					{"sceneItemId", "ID of the newly created scene item"},
				}),
				d.req_extras({
					{.wireName = "inputSettings", .optionalBehavior = "Default settings used"},
					{.wireName = "sceneItemEnabled", .optionalBehavior = "True"},
				})),
			d.proc<RemoveInputProc>(
				{.description = "Removes an existing input.\n\nNote: Will immediately remove all associated scene items.", .complexity = 2},
				rfl::req_overrides({
					{"inputName", "Name of the input to remove"},
					{"inputUuid", "UUID of the input to remove"},
				})),
			d.proc<SetInputNameProc>(
				{.description = "Sets the name of an input (rename).", .complexity = 2},
				rfl::req_fields({
					{"inputName", "Current input name"},
					{"inputUuid", "Current input UUID"},
					{"newInputName", "New name for the input"},
				})),
			d.proc<GetInputDefaultSettingsProc>(
				{.description = "Gets the default settings for an input kind.", .complexity = 3},
				rfl::req_fields({
					{"inputKind", "Input kind to get the default settings for"},
				}),
				rfl::resp_fields({
					{"defaultInputSettings", "Object of default settings for the input kind"},
				})),
			d.proc<GetInputSettingsProc>(
				{.description = "Gets the settings of an input.\n\nNote: Does not include defaults. To create the entire settings object, overlay `inputSettings` over the `defaultInputSettings` provided by `GetInputDefaultSettings`.", .complexity = 3},
				rfl::resp_fields({
					{"inputSettings", "Object of settings for the input"},
					{"inputKind", "The kind of the input"},
				}),
				rfl::req_overrides({
					{"inputName", "Name of the input to get the settings of"},
					{"inputUuid", "UUID of the input to get the settings of"},
				})),
			d.proc<SetInputSettingsProc>(
				{.description = "Sets the settings of an input.", .complexity = 3},
				rfl::req_fields({
					{"inputName", "Name of the input to set the settings of"},
					{"inputUuid", "UUID of the input to set the settings of"},
					{"inputSettings", "Object of settings to apply"},
					{"overlay", "True == apply the settings on top of existing ones, False == reset the input to its defaults, then apply settings."},
				}),
				d.req_extras({
					{.wireName = "overlay", .optionalBehavior = "true"},
				})),
			d.proc<GetInputMuteProc>(
				{.description = "Gets the audio mute state of an input.", .complexity = 2},
				rfl::resp_fields({
					{"inputMuted", "Whether the input is muted"},
				}),
				rfl::req_overrides({
					{"inputName", "Name of input to get the mute state of"},
					{"inputUuid", "UUID of input to get the mute state of"},
				})),
			d.proc<SetInputMuteProc>(
				{.description = "Sets the audio mute state of an input.", .complexity = 2},
				rfl::req_fields({
					{"inputName", "Name of the input to set the mute state of"},
					{"inputUuid", "UUID of the input to set the mute state of"},
					{"inputMuted", "Whether to mute the input or not"},
				})),
			d.proc<ToggleInputMuteProc>(
				{.description = "Toggles the audio mute state of an input.", .complexity = 2},
				rfl::resp_fields({
					{"inputMuted", "Whether the input has been muted or unmuted"},
				}),
				rfl::req_overrides({
					{"inputName", "Name of the input to toggle the mute state of"},
					{"inputUuid", "UUID of the input to toggle the mute state of"},
				})),
			d.proc<GetInputVolumeProc>(
				{.description = "Gets the current volume setting of an input.", .complexity = 3},
				rfl::resp_fields({
					{"inputVolumeMul", "Volume setting in mul"},
					{"inputVolumeDb", "Volume setting in dB"},
				}),
				rfl::req_overrides({
					{"inputName", "Name of the input to get the volume of"},
					{"inputUuid", "UUID of the input to get the volume of"},
				})),
			d.proc<SetInputVolumeProc>(
				{.description = "Sets the volume setting of an input.", .complexity = 3},
				rfl::req_fields({
					{"inputName", "Name of the input to set the volume of"},
					{"inputUuid", "UUID of the input to set the volume of"},
					{"inputVolumeMul", "Volume setting in mul"},
					{"inputVolumeDb", "Volume setting in dB"},
				}),
				d.req_extras({
					{.wireName = "inputVolumeMul", .optionalBehavior = "`inputVolumeDb` should be specified"},
					{.wireName = "inputVolumeDb", .optionalBehavior = "`inputVolumeMul` should be specified"},
				})),
			d.proc<GetInputAudioBalanceProc>(
				{.description = "Gets the audio balance of an input.", .complexity = 2},
				rfl::resp_fields({
					{"inputAudioBalance", "Audio balance value from 0.0-1.0"},
				}),
				rfl::req_overrides({
					{"inputName", "Name of the input to get the audio balance of"},
					{"inputUuid", "UUID of the input to get the audio balance of"},
				})),
			d.proc<SetInputAudioBalanceProc>(
				{.description = "Sets the audio balance of an input.", .complexity = 2},
				rfl::req_fields({
					{"inputName", "Name of the input to set the audio balance of"},
					{"inputUuid", "UUID of the input to set the audio balance of"},
					{"inputAudioBalance", "New audio balance value"},
				})),
			d.proc<GetInputAudioSyncOffsetProc>(
				{.description = "Gets the audio sync offset of an input.\n\nNote: The audio sync offset can be negative too!", .complexity = 3},
				rfl::resp_fields({
					{"inputAudioSyncOffset", "Audio sync offset in milliseconds"},
				}),
				rfl::req_overrides({
					{"inputName", "Name of the input to get the audio sync offset of"},
					{"inputUuid", "UUID of the input to get the audio sync offset of"},
				})),
			d.proc<SetInputAudioSyncOffsetProc>(
				{.description = "Sets the audio sync offset of an input.", .complexity = 3},
				rfl::req_fields({
					{"inputName", "Name of the input to set the audio sync offset of"},
					{"inputUuid", "UUID of the input to set the audio sync offset of"},
					{"inputAudioSyncOffset", "New audio sync offset in milliseconds"},
				})),
			d.proc<GetInputAudioMonitorTypeProc>(
				{.description = "Gets the audio monitor type of an input.\n\nThe available audio monitor types are:\n\n- `OBS_MONITORING_TYPE_NONE`\n- `OBS_MONITORING_TYPE_MONITOR_ONLY`\n- `OBS_MONITORING_TYPE_MONITOR_AND_OUTPUT`", .complexity = 2},
				rfl::resp_fields({
					{"monitorType", "Audio monitor type"},
				}),
				rfl::req_overrides({
					{"inputName", "Name of the input to get the audio monitor type of"},
					{"inputUuid", "UUID of the input to get the audio monitor type of"},
				})),
			d.proc<SetInputAudioMonitorTypeProc>(
				{.description = "Sets the audio monitor type of an input.", .complexity = 2},
				rfl::req_fields({
					{"inputName", "Name of the input to set the audio monitor type of"},
					{"inputUuid", "UUID of the input to set the audio monitor type of"},
					{"monitorType", "Audio monitor type"},
				})),
			d.proc<GetInputAudioTracksProc>(
				{.description = "Gets the enable state of all audio tracks of an input.", .complexity = 2},
				rfl::resp_fields({
					{"inputAudioTracks", "Object of audio tracks and associated enable states"},
				})),
			d.proc<SetInputAudioTracksProc>(
				{.description = "Sets the enable state of audio tracks of an input.", .complexity = 2},
				rfl::req_fields({
					{"inputAudioTracks", "Track settings to apply"},
				})),
			d.proc<GetInputDeinterlaceModeProc>(
				{.description = "Gets the deinterlace mode of an input.\n\nDeinterlace Modes:\n\n- `OBS_DEINTERLACE_MODE_DISABLE`\n- `OBS_DEINTERLACE_MODE_DISCARD`\n- `OBS_DEINTERLACE_MODE_RETRO`\n- `OBS_DEINTERLACE_MODE_BLEND`\n- `OBS_DEINTERLACE_MODE_BLEND_2X`\n- `OBS_DEINTERLACE_MODE_LINEAR`\n- `OBS_DEINTERLACE_MODE_LINEAR_2X`\n- `OBS_DEINTERLACE_MODE_YADIF`\n- `OBS_DEINTERLACE_MODE_YADIF_2X`\n\nNote: Deinterlacing functionality is restricted to async inputs only.", .complexity = 2, .initialVersion = "5.6.0"},
				rfl::resp_fields({
					{"inputDeinterlaceMode", "Deinterlace mode of the input"},
				})),
			d.proc<SetInputDeinterlaceModeProc>(
				{.description = "Sets the deinterlace mode of an input.\n\nNote: Deinterlacing functionality is restricted to async inputs only.", .complexity = 2, .initialVersion = "5.6.0"},
				rfl::req_fields({
					{"inputDeinterlaceMode", "Deinterlace mode for the input"},
				})),
			d.proc<GetInputDeinterlaceFieldOrderProc>(
				{.description = "Gets the deinterlace field order of an input.\n\nDeinterlace Field Orders:\n\n- `OBS_DEINTERLACE_FIELD_ORDER_TOP`\n- `OBS_DEINTERLACE_FIELD_ORDER_BOTTOM`\n\nNote: Deinterlacing functionality is restricted to async inputs only.", .complexity = 2, .initialVersion = "5.6.0"},
				rfl::resp_fields({
					{"inputDeinterlaceFieldOrder", "Deinterlace field order of the input"},
				})),
			d.proc<SetInputDeinterlaceFieldOrderProc>(
				{.description = "Sets the deinterlace field order of an input.\n\nNote: Deinterlacing functionality is restricted to async inputs only.", .complexity = 2, .initialVersion = "5.6.0"},
				rfl::req_fields({
					{"inputDeinterlaceFieldOrder", "Deinterlace field order for the input"},
				})),
			d.proc<GetInputPropertiesListPropertyItemsProc>(
				{.description = "Gets the items of a list property from an input's properties.\n\nNote: Use this in cases where an input provides a dynamic, selectable list of items. For example, display capture, where it provides a list of available displays.", .complexity = 4},
				rfl::req_fields({
					{"propertyName", "Name of the list property to get the items of"},
				}),
				rfl::resp_fields({
					{"propertyItems", "Array of items in the list property"},
				})),
			d.proc<PressInputPropertiesButtonProc>(
				{.description = "Presses a button in the properties of an input.\n\nSome known `propertyName` values are:\n\n- `refreshnocache` - Browser source reload button\n\nNote: Use this in cases where there is a button in the properties of an input that cannot be accessed in any other way. For example, browser sources, where there is a refresh button.", .complexity = 4},
				rfl::req_fields({
					{"propertyName", "Name of the button property to press"},
				})));
	}();
};

} // namespace ObsWebSocket::Protocol
