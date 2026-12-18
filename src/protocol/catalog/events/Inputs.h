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

template <>
struct EventContract<InputCreatedEvent> {
	static constexpr EventContractMeta meta{
		.eventType = EventRuntimeInfo<InputCreatedEvent>::meta.eventType,
		.description = "An input has been created.",
		.subscription = EventRuntimeInfo<InputCreatedEvent>::meta.subscription,
		.eventSubscriptionName = "Inputs",
		.category = "inputs",
		.complexity = 2,
		.initialVersion = "5.0.0",
		.rpcVersion = -1,
	};
};

template <>
struct EventContract<InputRemovedEvent> {
	static constexpr EventContractMeta meta{
		.eventType = EventRuntimeInfo<InputRemovedEvent>::meta.eventType,
		.description = "An input has been removed.",
		.subscription = EventRuntimeInfo<InputRemovedEvent>::meta.subscription,
		.eventSubscriptionName = "Inputs",
		.category = "inputs",
		.complexity = 2,
		.initialVersion = "5.0.0",
		.rpcVersion = -1,
	};
};

template <>
struct EventContract<InputNameChangedEvent> {
	static constexpr EventContractMeta meta{
		.eventType = EventRuntimeInfo<InputNameChangedEvent>::meta.eventType,
		.description = "The name of an input has changed.",
		.subscription = EventRuntimeInfo<InputNameChangedEvent>::meta.subscription,
		.eventSubscriptionName = "Inputs",
		.category = "inputs",
		.complexity = 2,
		.initialVersion = "5.0.0",
		.rpcVersion = -1,
	};
};

template <>
struct EventContract<InputSettingsChangedEvent> {
	static constexpr EventContractMeta meta{
		.eventType = EventRuntimeInfo<InputSettingsChangedEvent>::meta.eventType,
		.description = "An input's settings have changed (been updated).\n\nNote: On some inputs, changing values in the properties dialog will cause an immediate update. Pressing the \"Cancel\" button will revert the settings, resulting in another event being fired.",
		.subscription = EventRuntimeInfo<InputSettingsChangedEvent>::meta.subscription,
		.eventSubscriptionName = "Inputs",
		.category = "inputs",
		.complexity = 3,
		.initialVersion = "5.4.0",
		.rpcVersion = -1,
	};
};

template <>
struct EventContract<InputActiveStateChangedEvent> {
	static constexpr EventContractMeta meta{
		.eventType = EventRuntimeInfo<InputActiveStateChangedEvent>::meta.eventType,
		.description = "An input's active state has changed.\n\nWhen an input is active, it means it's being shown by the program feed.",
		.subscription = EventRuntimeInfo<InputActiveStateChangedEvent>::meta.subscription,
		.eventSubscriptionName = "InputActiveStateChanged",
		.category = "inputs",
		.complexity = 3,
		.initialVersion = "5.0.0",
		.rpcVersion = -1,
	};
};

template <>
struct EventContract<InputShowStateChangedEvent> {
	static constexpr EventContractMeta meta{
		.eventType = EventRuntimeInfo<InputShowStateChangedEvent>::meta.eventType,
		.description = "An input's show state has changed.\n\nWhen an input is showing, it means it's being shown by the preview or a dialog.",
		.subscription = EventRuntimeInfo<InputShowStateChangedEvent>::meta.subscription,
		.eventSubscriptionName = "InputShowStateChanged",
		.category = "inputs",
		.complexity = 3,
		.initialVersion = "5.0.0",
		.rpcVersion = -1,
	};
};

template <>
struct EventContract<InputMuteStateChangedEvent> {
	static constexpr EventContractMeta meta{
		.eventType = EventRuntimeInfo<InputMuteStateChangedEvent>::meta.eventType,
		.description = "An input's mute state has changed.",
		.subscription = EventRuntimeInfo<InputMuteStateChangedEvent>::meta.subscription,
		.eventSubscriptionName = "Inputs",
		.category = "inputs",
		.complexity = 2,
		.initialVersion = "5.0.0",
		.rpcVersion = -1,
	};
};

template <>
struct EventContract<InputVolumeChangedEvent> {
	static constexpr EventContractMeta meta{
		.eventType = EventRuntimeInfo<InputVolumeChangedEvent>::meta.eventType,
		.description = "An input's volume level has changed.",
		.subscription = EventRuntimeInfo<InputVolumeChangedEvent>::meta.subscription,
		.eventSubscriptionName = "Inputs",
		.category = "inputs",
		.complexity = 3,
		.initialVersion = "5.0.0",
		.rpcVersion = -1,
	};
};

template <>
struct EventContract<InputAudioBalanceChangedEvent> {
	static constexpr EventContractMeta meta{
		.eventType = EventRuntimeInfo<InputAudioBalanceChangedEvent>::meta.eventType,
		.description = "The audio balance value of an input has changed.",
		.subscription = EventRuntimeInfo<InputAudioBalanceChangedEvent>::meta.subscription,
		.eventSubscriptionName = "Inputs",
		.category = "inputs",
		.complexity = 2,
		.initialVersion = "5.0.0",
		.rpcVersion = -1,
	};
};

template <>
struct EventContract<InputAudioSyncOffsetChangedEvent> {
	static constexpr EventContractMeta meta{
		.eventType = EventRuntimeInfo<InputAudioSyncOffsetChangedEvent>::meta.eventType,
		.description = "The sync offset of an input has changed.",
		.subscription = EventRuntimeInfo<InputAudioSyncOffsetChangedEvent>::meta.subscription,
		.eventSubscriptionName = "Inputs",
		.category = "inputs",
		.complexity = 3,
		.initialVersion = "5.0.0",
		.rpcVersion = -1,
	};
};

template <>
struct EventContract<InputAudioTracksChangedEvent> {
	static constexpr EventContractMeta meta{
		.eventType = EventRuntimeInfo<InputAudioTracksChangedEvent>::meta.eventType,
		.description = "The audio tracks of an input have changed.",
		.subscription = EventRuntimeInfo<InputAudioTracksChangedEvent>::meta.subscription,
		.eventSubscriptionName = "Inputs",
		.category = "inputs",
		.complexity = 3,
		.initialVersion = "5.0.0",
		.rpcVersion = -1,
	};
};

template <>
struct EventContract<InputAudioMonitorTypeChangedEvent> {
	static constexpr EventContractMeta meta{
		.eventType = EventRuntimeInfo<InputAudioMonitorTypeChangedEvent>::meta.eventType,
		.description = "The monitor type of an input has changed.\n\nAvailable types are:\n\n- `OBS_MONITORING_TYPE_NONE`\n- `OBS_MONITORING_TYPE_MONITOR_ONLY`\n- `OBS_MONITORING_TYPE_MONITOR_AND_OUTPUT`",
		.subscription = EventRuntimeInfo<InputAudioMonitorTypeChangedEvent>::meta.subscription,
		.eventSubscriptionName = "Inputs",
		.category = "inputs",
		.complexity = 2,
		.initialVersion = "5.0.0",
		.rpcVersion = -1,
	};
};

template <>
struct EventContract<InputVolumeMetersEvent> {
	static constexpr EventContractMeta meta{
		.eventType = EventRuntimeInfo<InputVolumeMetersEvent>::meta.eventType,
		.description = "A high-volume event providing volume levels of all active inputs every 50 milliseconds.",
		.subscription = EventRuntimeInfo<InputVolumeMetersEvent>::meta.subscription,
		.eventSubscriptionName = "InputVolumeMeters",
		.category = "inputs",
		.complexity = 4,
		.initialVersion = "5.0.0",
		.rpcVersion = -1,
	};
};

} // namespace ObsWebSocket::Protocol
