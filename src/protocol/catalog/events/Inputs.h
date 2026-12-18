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

#include "../../events/Inputs.h"
#include "../CatalogMeta.h"

namespace rfl {

template <>
struct Documentation<ObsWebSocket::Protocol::InputCreatedEventData, ObsWebSocket::Protocol::ObsCatalog> {
	static constexpr std::array<FieldDoc, 7> fields = {{
		{.name = "inputName", .description = "Name of the input"},
		{.name = "inputUuid", .description = "UUID of the input"},
		{.name = "inputKind", .description = "The kind of the input"},
		{.name = "unversionedInputKind", .description = "The unversioned kind of input (aka no `_v2` stuff)"},
		{.name = "inputKindCaps", .description = "Bitflag value for the caps that an input supports. See obs_source_info.output_flags in the libobs docs"},
		{.name = "inputSettings", .description = "The settings configured to the input when it was created"},
		{.name = "defaultInputSettings", .description = "The default settings for the input"},
	}};
};

template <>
struct Documentation<ObsWebSocket::Protocol::InputRemovedEventData, ObsWebSocket::Protocol::ObsCatalog> {
	static constexpr std::array<FieldDoc, 2> fields = {{
		{.name = "inputName", .description = "Name of the input"},
		{.name = "inputUuid", .description = "UUID of the input"},
	}};
};

template <>
struct Documentation<ObsWebSocket::Protocol::InputNameChangedEventData, ObsWebSocket::Protocol::ObsCatalog> {
	static constexpr std::array<FieldDoc, 3> fields = {{
		{.name = "inputUuid", .description = "UUID of the input"},
		{.name = "oldInputName", .description = "Old name of the input"},
		{.name = "inputName", .description = "New name of the input"},
	}};
};

template <>
struct Documentation<ObsWebSocket::Protocol::InputSettingsChangedEventData, ObsWebSocket::Protocol::ObsCatalog> {
	static constexpr std::array<FieldDoc, 3> fields = {{
		{.name = "inputName", .description = "Name of the input"},
		{.name = "inputUuid", .description = "UUID of the input"},
		{.name = "inputSettings", .description = "New settings object of the input"},
	}};
};

template <>
struct Documentation<ObsWebSocket::Protocol::InputActiveStateChangedEventData, ObsWebSocket::Protocol::ObsCatalog> {
	static constexpr std::array<FieldDoc, 3> fields = {{
		{.name = "inputName", .description = "Name of the input"},
		{.name = "inputUuid", .description = "UUID of the input"},
		{.name = "videoActive", .description = "Whether the input is active"},
	}};
};

template <>
struct Documentation<ObsWebSocket::Protocol::InputShowStateChangedEventData, ObsWebSocket::Protocol::ObsCatalog> {
	static constexpr std::array<FieldDoc, 3> fields = {{
		{.name = "inputName", .description = "Name of the input"},
		{.name = "inputUuid", .description = "UUID of the input"},
		{.name = "videoShowing", .description = "Whether the input is showing"},
	}};
};

template <>
struct Documentation<ObsWebSocket::Protocol::InputMuteStateChangedEventData, ObsWebSocket::Protocol::ObsCatalog> {
	static constexpr std::array<FieldDoc, 3> fields = {{
		{.name = "inputName", .description = "Name of the input"},
		{.name = "inputUuid", .description = "UUID of the input"},
		{.name = "inputMuted", .description = "Whether the input is muted"},
	}};
};

template <>
struct Documentation<ObsWebSocket::Protocol::InputVolumeChangedEventData, ObsWebSocket::Protocol::ObsCatalog> {
	static constexpr std::array<FieldDoc, 4> fields = {{
		{.name = "inputName", .description = "Name of the input"},
		{.name = "inputUuid", .description = "UUID of the input"},
		{.name = "inputVolumeMul", .description = "New volume level multiplier"},
		{.name = "inputVolumeDb", .description = "New volume level in dB"},
	}};
};

template <>
struct Documentation<ObsWebSocket::Protocol::InputAudioBalanceChangedEventData, ObsWebSocket::Protocol::ObsCatalog> {
	static constexpr std::array<FieldDoc, 3> fields = {{
		{.name = "inputName", .description = "Name of the input"},
		{.name = "inputUuid", .description = "UUID of the input"},
		{.name = "inputAudioBalance", .description = "New audio balance value of the input"},
	}};
};

template <>
struct Documentation<ObsWebSocket::Protocol::InputAudioSyncOffsetChangedEventData, ObsWebSocket::Protocol::ObsCatalog> {
	static constexpr std::array<FieldDoc, 3> fields = {{
		{.name = "inputName", .description = "Name of the input"},
		{.name = "inputUuid", .description = "UUID of the input"},
		{.name = "inputAudioSyncOffset", .description = "New sync offset in milliseconds"},
	}};
};

template <>
struct Documentation<ObsWebSocket::Protocol::InputAudioTracksChangedEventData, ObsWebSocket::Protocol::ObsCatalog> {
	static constexpr std::array<FieldDoc, 3> fields = {{
		{.name = "inputName", .description = "Name of the input"},
		{.name = "inputUuid", .description = "UUID of the input"},
		{.name = "inputAudioTracks", .description = "Object of audio tracks along with their associated enable states"},
	}};
};

template <>
struct Documentation<ObsWebSocket::Protocol::InputAudioMonitorTypeChangedEventData, ObsWebSocket::Protocol::ObsCatalog> {
	static constexpr std::array<FieldDoc, 3> fields = {{
		{.name = "inputName", .description = "Name of the input"},
		{.name = "inputUuid", .description = "UUID of the input"},
		{.name = "monitorType", .description = "New monitor type of the input"},
	}};
};

template <>
struct Documentation<ObsWebSocket::Protocol::InputVolumeMetersEventData, ObsWebSocket::Protocol::ObsCatalog> {
	static constexpr std::array<FieldDoc, 1> fields = {{
		{.name = "inputs", .description = "Array of active inputs with their associated volume levels"},
	}};
};


template <> struct SchemaName<ObsWebSocket::Protocol::InputCreatedEventData> { static constexpr std::string_view value = "InputCreatedEventData"; };
template <> struct SchemaName<ObsWebSocket::Protocol::InputRemovedEventData> { static constexpr std::string_view value = "InputRemovedEventData"; };
template <> struct SchemaName<ObsWebSocket::Protocol::InputNameChangedEventData> { static constexpr std::string_view value = "InputNameChangedEventData"; };
template <> struct SchemaName<ObsWebSocket::Protocol::InputSettingsChangedEventData> { static constexpr std::string_view value = "InputSettingsChangedEventData"; };
template <> struct SchemaName<ObsWebSocket::Protocol::InputActiveStateChangedEventData> { static constexpr std::string_view value = "InputActiveStateChangedEventData"; };
template <> struct SchemaName<ObsWebSocket::Protocol::InputShowStateChangedEventData> { static constexpr std::string_view value = "InputShowStateChangedEventData"; };
template <> struct SchemaName<ObsWebSocket::Protocol::InputMuteStateChangedEventData> { static constexpr std::string_view value = "InputMuteStateChangedEventData"; };
template <> struct SchemaName<ObsWebSocket::Protocol::InputVolumeChangedEventData> { static constexpr std::string_view value = "InputVolumeChangedEventData"; };
template <> struct SchemaName<ObsWebSocket::Protocol::InputAudioBalanceChangedEventData> { static constexpr std::string_view value = "InputAudioBalanceChangedEventData"; };
template <> struct SchemaName<ObsWebSocket::Protocol::InputAudioSyncOffsetChangedEventData> { static constexpr std::string_view value = "InputAudioSyncOffsetChangedEventData"; };
template <> struct SchemaName<ObsWebSocket::Protocol::InputAudioTracksChangedEventData> { static constexpr std::string_view value = "InputAudioTracksChangedEventData"; };
template <> struct SchemaName<ObsWebSocket::Protocol::InputAudioMonitorTypeChangedEventData> { static constexpr std::string_view value = "InputAudioMonitorTypeChangedEventData"; };
template <> struct SchemaName<ObsWebSocket::Protocol::InputVolumeMetersEventData> { static constexpr std::string_view value = "InputVolumeMetersEventData"; };

} // namespace rfl

namespace ObsWebSocket::Protocol {

consteval ContractDoc Describe(DocFor<InputCreatedEvent>)
{
	return {.description = "An input has been created.",
		.category = "inputs", .complexity = 2};
}

consteval ContractDoc Describe(DocFor<InputRemovedEvent>)
{
	return {.description = "An input has been removed.",
		.category = "inputs", .complexity = 2};
}

consteval ContractDoc Describe(DocFor<InputNameChangedEvent>)
{
	return {.description = "The name of an input has changed.",
		.category = "inputs", .complexity = 2};
}

consteval ContractDoc Describe(DocFor<InputSettingsChangedEvent>)
{
	return {.description = "An input's settings have changed (been updated).\n\nNote: On some inputs, changing values in the properties dialog will cause an immediate update. Pressing the \"Cancel\" button will revert the settings, resulting in another event being fired.",
		.category = "inputs", .complexity = 3, .initialVersion = "5.4.0"};
}

consteval ContractDoc Describe(DocFor<InputActiveStateChangedEvent>)
{
	return {.description = "An input's active state has changed.\n\nWhen an input is active, it means it's being shown by the program feed.",
		.category = "inputs", .complexity = 3};
}

consteval ContractDoc Describe(DocFor<InputShowStateChangedEvent>)
{
	return {.description = "An input's show state has changed.\n\nWhen an input is showing, it means it's being shown by the preview or a dialog.",
		.category = "inputs", .complexity = 3};
}

consteval ContractDoc Describe(DocFor<InputMuteStateChangedEvent>)
{
	return {.description = "An input's mute state has changed.",
		.category = "inputs", .complexity = 2};
}

consteval ContractDoc Describe(DocFor<InputVolumeChangedEvent>)
{
	return {.description = "An input's volume level has changed.",
		.category = "inputs", .complexity = 3};
}

consteval ContractDoc Describe(DocFor<InputAudioBalanceChangedEvent>)
{
	return {.description = "The audio balance value of an input has changed.",
		.category = "inputs", .complexity = 2};
}

consteval ContractDoc Describe(DocFor<InputAudioSyncOffsetChangedEvent>)
{
	return {.description = "The sync offset of an input has changed.",
		.category = "inputs", .complexity = 3};
}

consteval ContractDoc Describe(DocFor<InputAudioTracksChangedEvent>)
{
	return {.description = "The audio tracks of an input have changed.",
		.category = "inputs", .complexity = 3};
}

consteval ContractDoc Describe(DocFor<InputAudioMonitorTypeChangedEvent>)
{
	return {.description = "The monitor type of an input has changed.\n\nAvailable types are:\n\n- `OBS_MONITORING_TYPE_NONE`\n- `OBS_MONITORING_TYPE_MONITOR_ONLY`\n- `OBS_MONITORING_TYPE_MONITOR_AND_OUTPUT`",
		.category = "inputs", .complexity = 2};
}

consteval ContractDoc Describe(DocFor<InputVolumeMetersEvent>)
{
	return {.description = "A high-volume event providing volume levels of all active inputs every 50 milliseconds.",
		.category = "inputs", .complexity = 4};
}

} // namespace ObsWebSocket::Protocol
