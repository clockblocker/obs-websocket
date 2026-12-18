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

#include "../../procedures/Inputs.h"
#include "../CatalogMeta.h"
#include "../SelectorProse.h"

namespace ObsWebSocket::Protocol {

consteval auto DescribeFields(DocFor<GetInputListRequest>)
{
	return rfl::doc({
		{.name = "inputKind", .description = "Restrict the array to only inputs of the specified kind"},
	});
}

consteval auto DescribeFields(DocFor<GetInputListResponse>)
{
	return rfl::doc({
		{.name = "inputs", .description = "Array of inputs"},
	});
}

consteval auto DescribeFields(DocFor<GetInputKindListRequest>)
{
	return rfl::doc({
		{.name = "unversioned", .description = "True == Return all kinds as unversioned, False == Return with version suffixes (if available)"},
	});
}

consteval auto DescribeFields(DocFor<GetInputKindListResponse>)
{
	return rfl::doc({
		{.name = "inputKinds", .description = "Array of input kinds"},
	});
}

consteval auto DescribeFields(DocFor<GetSpecialInputsResponse>)
{
	return rfl::doc({
		{.name = "desktop1", .description = "Name of the Desktop Audio input"},
		{.name = "desktop2", .description = "Name of the Desktop Audio 2 input"},
		{.name = "mic1", .description = "Name of the Mic/Auxiliary Audio input"},
		{.name = "mic2", .description = "Name of the Mic/Auxiliary Audio 2 input"},
		{.name = "mic3", .description = "Name of the Mic/Auxiliary Audio 3 input"},
		{.name = "mic4", .description = "Name of the Mic/Auxiliary Audio 4 input"},
	});
}

consteval auto DescribeFields(DocFor<CreateInputRequest>)
{
	return rfl::doc({
		{.name = "sceneName", .description = "Name of the scene to add the input to as a scene item"},
		{.name = "sceneUuid", .description = "UUID of the scene to add the input to as a scene item"},
		{.name = "inputName", .description = "Name of the new input to created"},
		{.name = "inputKind", .description = "The kind of input to be created"},
		{.name = "inputSettings", .description = "Settings object to initialize the input with"},
		{.name = "sceneItemEnabled", .description = "Whether to set the created scene item to enabled or disabled"},
	});
}

consteval auto DescribeFields(DocFor<CreateInputResponse>)
{
	return rfl::doc({
		{.name = "inputUuid", .description = "UUID of the newly created input"},
		{.name = "sceneItemId", .description = "ID of the newly created scene item"},
	});
}

consteval auto DescribeFields(DocFor<SetInputNameRequest>)
{
	return rfl::doc({
		{.name = "inputName", .description = "Current input name"},
		{.name = "inputUuid", .description = "Current input UUID"},
		{.name = "newInputName", .description = "New name for the input"},
	});
}

consteval auto DescribeFields(DocFor<GetInputDefaultSettingsRequest>)
{
	return rfl::doc({
		{.name = "inputKind", .description = "Input kind to get the default settings for"},
	});
}

consteval auto DescribeFields(DocFor<GetInputDefaultSettingsResponse>)
{
	return rfl::doc({
		{.name = "defaultInputSettings", .description = "Object of default settings for the input kind"},
	});
}

consteval auto DescribeFields(DocFor<GetInputSettingsResponse>)
{
	return rfl::doc({
		{.name = "inputSettings", .description = "Object of settings for the input"},
		{.name = "inputKind", .description = "The kind of the input"},
	});
}

consteval auto DescribeFields(DocFor<SetInputSettingsRequest>)
{
	return rfl::doc({
		{.name = "inputName", .description = "Name of the input to set the settings of"},
		{.name = "inputUuid", .description = "UUID of the input to set the settings of"},
		{.name = "inputSettings", .description = "Object of settings to apply"},
		{.name = "overlay", .description = "True == apply the settings on top of existing ones, False == reset the input to its defaults, then apply settings."},
	});
}

consteval auto DescribeFields(DocFor<GetInputMuteResponse>)
{
	return rfl::doc({
		{.name = "inputMuted", .description = "Whether the input is muted"},
	});
}

consteval auto DescribeFields(DocFor<SetInputMuteRequest>)
{
	return rfl::doc({
		{.name = "inputName", .description = "Name of the input to set the mute state of"},
		{.name = "inputUuid", .description = "UUID of the input to set the mute state of"},
		{.name = "inputMuted", .description = "Whether to mute the input or not"},
	});
}

consteval auto DescribeFields(DocFor<ToggleInputMuteResponse>)
{
	return rfl::doc({
		{.name = "inputMuted", .description = "Whether the input has been muted or unmuted"},
	});
}

consteval auto DescribeFields(DocFor<GetInputVolumeResponse>)
{
	return rfl::doc({
		{.name = "inputVolumeMul", .description = "Volume setting in mul"},
		{.name = "inputVolumeDb", .description = "Volume setting in dB"},
	});
}

consteval auto DescribeFields(DocFor<SetInputVolumeRequest>)
{
	return rfl::doc({
		{.name = "inputName", .description = "Name of the input to set the volume of"},
		{.name = "inputUuid", .description = "UUID of the input to set the volume of"},
		{.name = "inputVolumeMul", .description = "Volume setting in mul"},
		{.name = "inputVolumeDb", .description = "Volume setting in dB"},
	});
}

consteval auto DescribeFields(DocFor<GetInputAudioBalanceResponse>)
{
	return rfl::doc({
		{.name = "inputAudioBalance", .description = "Audio balance value from 0.0-1.0"},
	});
}

consteval auto DescribeFields(DocFor<SetInputAudioBalanceRequest>)
{
	return rfl::doc({
		{.name = "inputName", .description = "Name of the input to set the audio balance of"},
		{.name = "inputUuid", .description = "UUID of the input to set the audio balance of"},
		{.name = "inputAudioBalance", .description = "New audio balance value"},
	});
}

consteval auto DescribeFields(DocFor<GetInputAudioSyncOffsetResponse>)
{
	return rfl::doc({
		{.name = "inputAudioSyncOffset", .description = "Audio sync offset in milliseconds"},
	});
}

consteval auto DescribeFields(DocFor<SetInputAudioSyncOffsetRequest>)
{
	return rfl::doc({
		{.name = "inputName", .description = "Name of the input to set the audio sync offset of"},
		{.name = "inputUuid", .description = "UUID of the input to set the audio sync offset of"},
		{.name = "inputAudioSyncOffset", .description = "New audio sync offset in milliseconds"},
	});
}

consteval auto DescribeFields(DocFor<GetInputAudioMonitorTypeResponse>)
{
	return rfl::doc({
		{.name = "monitorType", .description = "Audio monitor type"},
	});
}

consteval auto DescribeFields(DocFor<SetInputAudioMonitorTypeRequest>)
{
	return rfl::doc({
		{.name = "inputName", .description = "Name of the input to set the audio monitor type of"},
		{.name = "inputUuid", .description = "UUID of the input to set the audio monitor type of"},
		{.name = "monitorType", .description = "Audio monitor type"},
	});
}

consteval auto DescribeFields(DocFor<GetInputAudioTracksResponse>)
{
	return rfl::doc({
		{.name = "inputAudioTracks", .description = "Object of audio tracks and associated enable states"},
	});
}

consteval auto DescribeFields(DocFor<SetInputAudioTracksRequest>)
{
	return rfl::doc({
		{.name = "inputAudioTracks", .description = "Track settings to apply"},
	});
}

consteval auto DescribeFields(DocFor<GetInputDeinterlaceModeResponse>)
{
	return rfl::doc({
		{.name = "inputDeinterlaceMode", .description = "Deinterlace mode of the input"},
	});
}

consteval auto DescribeFields(DocFor<SetInputDeinterlaceModeRequest>)
{
	return rfl::doc({
		{.name = "inputDeinterlaceMode", .description = "Deinterlace mode for the input"},
	});
}

consteval auto DescribeFields(DocFor<GetInputDeinterlaceFieldOrderResponse>)
{
	return rfl::doc({
		{.name = "inputDeinterlaceFieldOrder", .description = "Deinterlace field order of the input"},
	});
}

consteval auto DescribeFields(DocFor<SetInputDeinterlaceFieldOrderRequest>)
{
	return rfl::doc({
		{.name = "inputDeinterlaceFieldOrder", .description = "Deinterlace field order for the input"},
	});
}

consteval auto DescribeFields(DocFor<GetInputPropertiesListPropertyItemsRequest>)
{
	return rfl::doc({
		{.name = "propertyName", .description = "Name of the list property to get the items of"},
	});
}

consteval auto DescribeFields(DocFor<GetInputPropertiesListPropertyItemsResponse>)
{
	return rfl::doc({
		{.name = "propertyItems", .description = "Array of items in the list property"},
	});
}

consteval auto DescribeFields(DocFor<PressInputPropertiesButtonRequest>)
{
	return rfl::doc({
		{.name = "propertyName", .description = "Name of the button property to press"},
	});
}

template <>
struct RequestFieldDocOverrides<RemoveInputProc> {
	static constexpr std::array<rfl::FieldDoc, 2> fields = {{
		{.name = "inputName", .description = "Name of the input to remove"},
		{.name = "inputUuid", .description = "UUID of the input to remove"},
	}};
};

template <>
struct RequestFieldDocOverrides<GetInputSettingsProc> {
	static constexpr std::array<rfl::FieldDoc, 2> fields = {{
		{.name = "inputName", .description = "Name of the input to get the settings of"},
		{.name = "inputUuid", .description = "UUID of the input to get the settings of"},
	}};
};

template <>
struct RequestFieldDocOverrides<GetInputMuteProc> {
	static constexpr std::array<rfl::FieldDoc, 2> fields = {{
		{.name = "inputName", .description = "Name of input to get the mute state of"},
		{.name = "inputUuid", .description = "UUID of input to get the mute state of"},
	}};
};

template <>
struct RequestFieldDocOverrides<ToggleInputMuteProc> {
	static constexpr std::array<rfl::FieldDoc, 2> fields = {{
		{.name = "inputName", .description = "Name of the input to toggle the mute state of"},
		{.name = "inputUuid", .description = "UUID of the input to toggle the mute state of"},
	}};
};

template <>
struct RequestFieldDocOverrides<GetInputVolumeProc> {
	static constexpr std::array<rfl::FieldDoc, 2> fields = {{
		{.name = "inputName", .description = "Name of the input to get the volume of"},
		{.name = "inputUuid", .description = "UUID of the input to get the volume of"},
	}};
};

template <>
struct RequestFieldDocOverrides<GetInputAudioBalanceProc> {
	static constexpr std::array<rfl::FieldDoc, 2> fields = {{
		{.name = "inputName", .description = "Name of the input to get the audio balance of"},
		{.name = "inputUuid", .description = "UUID of the input to get the audio balance of"},
	}};
};

template <>
struct RequestFieldDocOverrides<GetInputAudioSyncOffsetProc> {
	static constexpr std::array<rfl::FieldDoc, 2> fields = {{
		{.name = "inputName", .description = "Name of the input to get the audio sync offset of"},
		{.name = "inputUuid", .description = "UUID of the input to get the audio sync offset of"},
	}};
};

template <>
struct RequestFieldDocOverrides<GetInputAudioMonitorTypeProc> {
	static constexpr std::array<rfl::FieldDoc, 2> fields = {{
		{.name = "inputName", .description = "Name of the input to get the audio monitor type of"},
		{.name = "inputUuid", .description = "UUID of the input to get the audio monitor type of"},
	}};
};

template <>
struct FieldCatalogExtras<GetInputListRequest> {
	static constexpr std::array<FieldCatalogExtra, 1> entries = {{
		{.wireName = "inputKind", .optionalBehavior = "All kinds included"},
	}};
};

template <>
struct FieldCatalogExtras<GetInputKindListRequest> {
	static constexpr std::array<FieldCatalogExtra, 1> entries = {{
		{.wireName = "unversioned", .optionalBehavior = "false"},
	}};
};

template <>
struct FieldCatalogExtras<CreateInputRequest> {
	static constexpr std::array<FieldCatalogExtra, 2> entries = {{
		{.wireName = "inputSettings", .optionalBehavior = "Default settings used"},
		{.wireName = "sceneItemEnabled", .optionalBehavior = "True"},
	}};
};

template <>
struct FieldCatalogExtras<SetInputSettingsRequest> {
	static constexpr std::array<FieldCatalogExtra, 1> entries = {{
		{.wireName = "overlay", .optionalBehavior = "true"},
	}};
};

template <>
struct FieldCatalogExtras<SetInputVolumeRequest> {
	static constexpr std::array<FieldCatalogExtra, 2> entries = {{
		{.wireName = "inputVolumeMul", .optionalBehavior = "`inputVolumeDb` should be specified"},
		{.wireName = "inputVolumeDb", .optionalBehavior = "`inputVolumeMul` should be specified"},
	}};
};

consteval ContractDoc Describe(DocFor<GetInputListProc>)
{
	return {.description = "Gets an array of all inputs in OBS.",
		.category = "inputs", .complexity = 2};
}

consteval ContractDoc Describe(DocFor<GetInputKindListProc>)
{
	return {.description = "Gets an array of all available input kinds in OBS.",
		.category = "inputs", .complexity = 2};
}

consteval ContractDoc Describe(DocFor<GetSpecialInputsProc>)
{
	return {.description = "Gets the names of all special inputs.",
		.category = "inputs", .complexity = 2};
}

consteval ContractDoc Describe(DocFor<CreateInputProc>)
{
	return {.description = "Creates a new input, adding it as a scene item to the specified scene.",
		.category = "inputs", .complexity = 3};
}

consteval ContractDoc Describe(DocFor<RemoveInputProc>)
{
	return {.description = "Removes an existing input.\n\nNote: Will immediately remove all associated scene items.",
		.category = "inputs", .complexity = 2};
}

consteval ContractDoc Describe(DocFor<SetInputNameProc>)
{
	return {.description = "Sets the name of an input (rename).",
		.category = "inputs", .complexity = 2};
}

consteval ContractDoc Describe(DocFor<GetInputDefaultSettingsProc>)
{
	return {.description = "Gets the default settings for an input kind.",
		.category = "inputs", .complexity = 3};
}

consteval ContractDoc Describe(DocFor<GetInputSettingsProc>)
{
	return {.description = "Gets the settings of an input.\n\nNote: Does not include defaults. To create the entire settings object, overlay `inputSettings` over the `defaultInputSettings` provided by `GetInputDefaultSettings`.",
		.category = "inputs", .complexity = 3};
}

consteval ContractDoc Describe(DocFor<SetInputSettingsProc>)
{
	return {.description = "Sets the settings of an input.",
		.category = "inputs", .complexity = 3};
}

consteval ContractDoc Describe(DocFor<GetInputMuteProc>)
{
	return {.description = "Gets the audio mute state of an input.",
		.category = "inputs", .complexity = 2};
}

consteval ContractDoc Describe(DocFor<SetInputMuteProc>)
{
	return {.description = "Sets the audio mute state of an input.",
		.category = "inputs", .complexity = 2};
}

consteval ContractDoc Describe(DocFor<ToggleInputMuteProc>)
{
	return {.description = "Toggles the audio mute state of an input.",
		.category = "inputs", .complexity = 2};
}

consteval ContractDoc Describe(DocFor<GetInputVolumeProc>)
{
	return {.description = "Gets the current volume setting of an input.",
		.category = "inputs", .complexity = 3};
}

consteval ContractDoc Describe(DocFor<SetInputVolumeProc>)
{
	return {.description = "Sets the volume setting of an input.",
		.category = "inputs", .complexity = 3};
}

consteval ContractDoc Describe(DocFor<GetInputAudioBalanceProc>)
{
	return {.description = "Gets the audio balance of an input.",
		.category = "inputs", .complexity = 2};
}

consteval ContractDoc Describe(DocFor<SetInputAudioBalanceProc>)
{
	return {.description = "Sets the audio balance of an input.",
		.category = "inputs", .complexity = 2};
}

consteval ContractDoc Describe(DocFor<GetInputAudioSyncOffsetProc>)
{
	return {.description = "Gets the audio sync offset of an input.\n\nNote: The audio sync offset can be negative too!",
		.category = "inputs", .complexity = 3};
}

consteval ContractDoc Describe(DocFor<SetInputAudioSyncOffsetProc>)
{
	return {.description = "Sets the audio sync offset of an input.",
		.category = "inputs", .complexity = 3};
}

consteval ContractDoc Describe(DocFor<GetInputAudioMonitorTypeProc>)
{
	return {.description = "Gets the audio monitor type of an input.\n\nThe available audio monitor types are:\n\n- `OBS_MONITORING_TYPE_NONE`\n- `OBS_MONITORING_TYPE_MONITOR_ONLY`\n- `OBS_MONITORING_TYPE_MONITOR_AND_OUTPUT`",
		.category = "inputs", .complexity = 2};
}

consteval ContractDoc Describe(DocFor<SetInputAudioMonitorTypeProc>)
{
	return {.description = "Sets the audio monitor type of an input.",
		.category = "inputs", .complexity = 2};
}

consteval ContractDoc Describe(DocFor<GetInputAudioTracksProc>)
{
	return {.description = "Gets the enable state of all audio tracks of an input.",
		.category = "inputs", .complexity = 2};
}

consteval ContractDoc Describe(DocFor<SetInputAudioTracksProc>)
{
	return {.description = "Sets the enable state of audio tracks of an input.",
		.category = "inputs", .complexity = 2};
}

consteval ContractDoc Describe(DocFor<GetInputDeinterlaceModeProc>)
{
	return {.description = "Gets the deinterlace mode of an input.\n\nDeinterlace Modes:\n\n- `OBS_DEINTERLACE_MODE_DISABLE`\n- `OBS_DEINTERLACE_MODE_DISCARD`\n- `OBS_DEINTERLACE_MODE_RETRO`\n- `OBS_DEINTERLACE_MODE_BLEND`\n- `OBS_DEINTERLACE_MODE_BLEND_2X`\n- `OBS_DEINTERLACE_MODE_LINEAR`\n- `OBS_DEINTERLACE_MODE_LINEAR_2X`\n- `OBS_DEINTERLACE_MODE_YADIF`\n- `OBS_DEINTERLACE_MODE_YADIF_2X`\n\nNote: Deinterlacing functionality is restricted to async inputs only.",
		.category = "inputs", .complexity = 2, .initialVersion = "5.6.0"};
}

consteval ContractDoc Describe(DocFor<SetInputDeinterlaceModeProc>)
{
	return {.description = "Sets the deinterlace mode of an input.\n\nNote: Deinterlacing functionality is restricted to async inputs only.",
		.category = "inputs", .complexity = 2, .initialVersion = "5.6.0"};
}

consteval ContractDoc Describe(DocFor<GetInputDeinterlaceFieldOrderProc>)
{
	return {.description = "Gets the deinterlace field order of an input.\n\nDeinterlace Field Orders:\n\n- `OBS_DEINTERLACE_FIELD_ORDER_TOP`\n- `OBS_DEINTERLACE_FIELD_ORDER_BOTTOM`\n\nNote: Deinterlacing functionality is restricted to async inputs only.",
		.category = "inputs", .complexity = 2, .initialVersion = "5.6.0"};
}

consteval ContractDoc Describe(DocFor<SetInputDeinterlaceFieldOrderProc>)
{
	return {.description = "Sets the deinterlace field order of an input.\n\nNote: Deinterlacing functionality is restricted to async inputs only.",
		.category = "inputs", .complexity = 2, .initialVersion = "5.6.0"};
}

consteval ContractDoc Describe(DocFor<GetInputPropertiesListPropertyItemsProc>)
{
	return {.description = "Gets the items of a list property from an input's properties.\n\nNote: Use this in cases where an input provides a dynamic, selectable list of items. For example, display capture, where it provides a list of available displays.",
		.category = "inputs", .complexity = 4};
}

consteval ContractDoc Describe(DocFor<PressInputPropertiesButtonProc>)
{
	return {.description = "Presses a button in the properties of an input.\n\nSome known `propertyName` values are:\n\n- `refreshnocache` - Browser source reload button\n\nNote: Use this in cases where there is a button in the properties of an input that cannot be accessed in any other way. For example, browser sources, where there is a refresh button.",
		.category = "inputs", .complexity = 4};
}

} // namespace ObsWebSocket::Protocol
