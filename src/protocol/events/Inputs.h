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
#include <cstdint>
#include <optional>
#include <string>
#include <vector>

#include "../CommonTypes.h"
#include "../ContractMeta.h"

namespace ObsWebSocket::Protocol {

struct InputCreatedEventData {
	std::string inputName;
	std::string inputUuid;
	std::string inputKind;
	std::string unversionedInputKind;
	uint32_t inputKindCaps = 0;
	RawJsonObject inputSettings = MakeEmptyRawJsonObject();
	RawJsonObject defaultInputSettings = MakeEmptyRawJsonObject();
};

struct InputRemovedEventData {
	std::string inputName;
	std::string inputUuid;
};

struct InputNameChangedEventData {
	std::string inputUuid;
	std::string oldInputName;
	std::string inputName;
};

struct InputSettingsChangedEventData {
	std::string inputName;
	std::string inputUuid;
	RawJsonObject inputSettings = MakeEmptyRawJsonObject();
};

struct InputActiveStateChangedEventData {
	std::string inputName;
	std::string inputUuid;
	bool videoActive = false;
};

struct InputShowStateChangedEventData {
	std::string inputName;
	std::string inputUuid;
	bool videoShowing = false;
};

struct InputMuteStateChangedEventData {
	std::string inputName;
	std::string inputUuid;
	bool inputMuted = false;
};

struct InputVolumeChangedEventData {
	std::string inputName;
	std::string inputUuid;
	double inputVolumeMul = 0.0;
	double inputVolumeDb = 0.0;
};

struct InputAudioBalanceChangedEventData {
	std::string inputName;
	std::string inputUuid;
	double inputAudioBalance = 0.0;
};

struct InputAudioSyncOffsetChangedEventData {
	std::string inputName;
	std::string inputUuid;
	int64_t inputAudioSyncOffset = 0;
};

struct InputAudioTracksChangedEventData {
	std::string inputName;
	std::string inputUuid;
	InputAudioTracks inputAudioTracks;
};

struct InputAudioMonitorTypeChangedEventData {
	std::string inputName;
	std::string inputUuid;
	ObsMonitoringType monitorType = ObsMonitoringType::OBS_MONITORING_TYPE_NONE;
};

struct InputVolumeMetersEventData {
	std::vector<InputVolumeMeter> inputs;
};

} // namespace ObsWebSocket::Protocol

namespace rfl {

template <>
struct Metadata<ObsWebSocket::Protocol::InputCreatedEventData> {
	static constexpr std::array<FieldMeta, 7> fields = {{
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
struct Metadata<ObsWebSocket::Protocol::InputRemovedEventData> {
	static constexpr std::array<FieldMeta, 2> fields = {{
		{.name = "inputName", .description = "Name of the input"},
		{.name = "inputUuid", .description = "UUID of the input"},
	}};
};

template <>
struct Metadata<ObsWebSocket::Protocol::InputNameChangedEventData> {
	static constexpr std::array<FieldMeta, 3> fields = {{
		{.name = "inputUuid", .description = "UUID of the input"},
		{.name = "oldInputName", .description = "Old name of the input"},
		{.name = "inputName", .description = "New name of the input"},
	}};
};

template <>
struct Metadata<ObsWebSocket::Protocol::InputSettingsChangedEventData> {
	static constexpr std::array<FieldMeta, 3> fields = {{
		{.name = "inputName", .description = "Name of the input"},
		{.name = "inputUuid", .description = "UUID of the input"},
		{.name = "inputSettings", .description = "New settings object of the input"},
	}};
};

template <>
struct Metadata<ObsWebSocket::Protocol::InputActiveStateChangedEventData> {
	static constexpr std::array<FieldMeta, 3> fields = {{
		{.name = "inputName", .description = "Name of the input"},
		{.name = "inputUuid", .description = "UUID of the input"},
		{.name = "videoActive", .description = "Whether the input is active"},
	}};
};

template <>
struct Metadata<ObsWebSocket::Protocol::InputShowStateChangedEventData> {
	static constexpr std::array<FieldMeta, 3> fields = {{
		{.name = "inputName", .description = "Name of the input"},
		{.name = "inputUuid", .description = "UUID of the input"},
		{.name = "videoShowing", .description = "Whether the input is showing"},
	}};
};

template <>
struct Metadata<ObsWebSocket::Protocol::InputMuteStateChangedEventData> {
	static constexpr std::array<FieldMeta, 3> fields = {{
		{.name = "inputName", .description = "Name of the input"},
		{.name = "inputUuid", .description = "UUID of the input"},
		{.name = "inputMuted", .description = "Whether the input is muted"},
	}};
};

template <>
struct Metadata<ObsWebSocket::Protocol::InputVolumeChangedEventData> {
	static constexpr std::array<FieldMeta, 4> fields = {{
		{.name = "inputName", .description = "Name of the input"},
		{.name = "inputUuid", .description = "UUID of the input"},
		{.name = "inputVolumeMul", .description = "New volume level multiplier"},
		{.name = "inputVolumeDb", .description = "New volume level in dB"},
	}};
};

template <>
struct Metadata<ObsWebSocket::Protocol::InputAudioBalanceChangedEventData> {
	static constexpr std::array<FieldMeta, 3> fields = {{
		{.name = "inputName", .description = "Name of the input"},
		{.name = "inputUuid", .description = "UUID of the input"},
		{.name = "inputAudioBalance", .description = "New audio balance value of the input"},
	}};
};

template <>
struct Metadata<ObsWebSocket::Protocol::InputAudioSyncOffsetChangedEventData> {
	static constexpr std::array<FieldMeta, 3> fields = {{
		{.name = "inputName", .description = "Name of the input"},
		{.name = "inputUuid", .description = "UUID of the input"},
		{.name = "inputAudioSyncOffset", .description = "New sync offset in milliseconds"},
	}};
};

template <>
struct Metadata<ObsWebSocket::Protocol::InputAudioTracksChangedEventData> {
	static constexpr std::array<FieldMeta, 3> fields = {{
		{.name = "inputName", .description = "Name of the input"},
		{.name = "inputUuid", .description = "UUID of the input"},
		{.name = "inputAudioTracks", .description = "Object of audio tracks along with their associated enable states"},
	}};
};

template <>
struct Metadata<ObsWebSocket::Protocol::InputAudioMonitorTypeChangedEventData> {
	static constexpr std::array<FieldMeta, 3> fields = {{
		{.name = "inputName", .description = "Name of the input"},
		{.name = "inputUuid", .description = "UUID of the input"},
		{.name = "monitorType", .description = "New monitor type of the input"},
	}};
};

template <>
struct Metadata<ObsWebSocket::Protocol::InputVolumeMetersEventData> {
	static constexpr std::array<FieldMeta, 1> fields = {{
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

using InputCreatedEvent = EventProcedure<"InputCreated", InputCreatedEventData>;
template <>
struct EventContract<InputCreatedEvent> {
	static constexpr EventContractMeta meta{
		.eventType = "InputCreated",
		.description = "An input has been created.",
		.subscription = EventSubscription::Inputs,
		.eventSubscriptionName = "Inputs",
		.category = "inputs",
		.complexity = 2,
		.initialVersion = "5.0.0",
		.rpcVersion = -1,
	};
};

using InputRemovedEvent = EventProcedure<"InputRemoved", InputRemovedEventData>;
template <>
struct EventContract<InputRemovedEvent> {
	static constexpr EventContractMeta meta{
		.eventType = "InputRemoved",
		.description = "An input has been removed.",
		.subscription = EventSubscription::Inputs,
		.eventSubscriptionName = "Inputs",
		.category = "inputs",
		.complexity = 2,
		.initialVersion = "5.0.0",
		.rpcVersion = -1,
	};
};

using InputNameChangedEvent = EventProcedure<"InputNameChanged", InputNameChangedEventData>;
template <>
struct EventContract<InputNameChangedEvent> {
	static constexpr EventContractMeta meta{
		.eventType = "InputNameChanged",
		.description = "The name of an input has changed.",
		.subscription = EventSubscription::Inputs,
		.eventSubscriptionName = "Inputs",
		.category = "inputs",
		.complexity = 2,
		.initialVersion = "5.0.0",
		.rpcVersion = -1,
	};
};

using InputSettingsChangedEvent = EventProcedure<"InputSettingsChanged", InputSettingsChangedEventData>;
template <>
struct EventContract<InputSettingsChangedEvent> {
	static constexpr EventContractMeta meta{
		.eventType = "InputSettingsChanged",
		.description = "An input's settings have changed (been updated).\n\nNote: On some inputs, changing values in the properties dialog will cause an immediate update. Pressing the \"Cancel\" button will revert the settings, resulting in another event being fired.",
		.subscription = EventSubscription::Inputs,
		.eventSubscriptionName = "Inputs",
		.category = "inputs",
		.complexity = 3,
		.initialVersion = "5.4.0",
		.rpcVersion = -1,
	};
};

using InputActiveStateChangedEvent = EventProcedure<"InputActiveStateChanged", InputActiveStateChangedEventData>;
template <>
struct EventContract<InputActiveStateChangedEvent> {
	static constexpr EventContractMeta meta{
		.eventType = "InputActiveStateChanged",
		.description = "An input's active state has changed.\n\nWhen an input is active, it means it's being shown by the program feed.",
		.subscription = EventSubscription::InputActiveStateChanged,
		.eventSubscriptionName = "InputActiveStateChanged",
		.category = "inputs",
		.complexity = 3,
		.initialVersion = "5.0.0",
		.rpcVersion = -1,
	};
};

using InputShowStateChangedEvent = EventProcedure<"InputShowStateChanged", InputShowStateChangedEventData>;
template <>
struct EventContract<InputShowStateChangedEvent> {
	static constexpr EventContractMeta meta{
		.eventType = "InputShowStateChanged",
		.description = "An input's show state has changed.\n\nWhen an input is showing, it means it's being shown by the preview or a dialog.",
		.subscription = EventSubscription::InputShowStateChanged,
		.eventSubscriptionName = "InputShowStateChanged",
		.category = "inputs",
		.complexity = 3,
		.initialVersion = "5.0.0",
		.rpcVersion = -1,
	};
};

using InputMuteStateChangedEvent = EventProcedure<"InputMuteStateChanged", InputMuteStateChangedEventData>;
template <>
struct EventContract<InputMuteStateChangedEvent> {
	static constexpr EventContractMeta meta{
		.eventType = "InputMuteStateChanged",
		.description = "An input's mute state has changed.",
		.subscription = EventSubscription::Inputs,
		.eventSubscriptionName = "Inputs",
		.category = "inputs",
		.complexity = 2,
		.initialVersion = "5.0.0",
		.rpcVersion = -1,
	};
};

using InputVolumeChangedEvent = EventProcedure<"InputVolumeChanged", InputVolumeChangedEventData>;
template <>
struct EventContract<InputVolumeChangedEvent> {
	static constexpr EventContractMeta meta{
		.eventType = "InputVolumeChanged",
		.description = "An input's volume level has changed.",
		.subscription = EventSubscription::Inputs,
		.eventSubscriptionName = "Inputs",
		.category = "inputs",
		.complexity = 3,
		.initialVersion = "5.0.0",
		.rpcVersion = -1,
	};
};

using InputAudioBalanceChangedEvent = EventProcedure<"InputAudioBalanceChanged", InputAudioBalanceChangedEventData>;
template <>
struct EventContract<InputAudioBalanceChangedEvent> {
	static constexpr EventContractMeta meta{
		.eventType = "InputAudioBalanceChanged",
		.description = "The audio balance value of an input has changed.",
		.subscription = EventSubscription::Inputs,
		.eventSubscriptionName = "Inputs",
		.category = "inputs",
		.complexity = 2,
		.initialVersion = "5.0.0",
		.rpcVersion = -1,
	};
};

using InputAudioSyncOffsetChangedEvent = EventProcedure<"InputAudioSyncOffsetChanged", InputAudioSyncOffsetChangedEventData>;
template <>
struct EventContract<InputAudioSyncOffsetChangedEvent> {
	static constexpr EventContractMeta meta{
		.eventType = "InputAudioSyncOffsetChanged",
		.description = "The sync offset of an input has changed.",
		.subscription = EventSubscription::Inputs,
		.eventSubscriptionName = "Inputs",
		.category = "inputs",
		.complexity = 3,
		.initialVersion = "5.0.0",
		.rpcVersion = -1,
	};
};

using InputAudioTracksChangedEvent = EventProcedure<"InputAudioTracksChanged", InputAudioTracksChangedEventData>;
template <>
struct EventContract<InputAudioTracksChangedEvent> {
	static constexpr EventContractMeta meta{
		.eventType = "InputAudioTracksChanged",
		.description = "The audio tracks of an input have changed.",
		.subscription = EventSubscription::Inputs,
		.eventSubscriptionName = "Inputs",
		.category = "inputs",
		.complexity = 3,
		.initialVersion = "5.0.0",
		.rpcVersion = -1,
	};
};

using InputAudioMonitorTypeChangedEvent = EventProcedure<"InputAudioMonitorTypeChanged", InputAudioMonitorTypeChangedEventData>;
template <>
struct EventContract<InputAudioMonitorTypeChangedEvent> {
	static constexpr EventContractMeta meta{
		.eventType = "InputAudioMonitorTypeChanged",
		.description = "The monitor type of an input has changed.\n\nAvailable types are:\n\n- `OBS_MONITORING_TYPE_NONE`\n- `OBS_MONITORING_TYPE_MONITOR_ONLY`\n- `OBS_MONITORING_TYPE_MONITOR_AND_OUTPUT`",
		.subscription = EventSubscription::Inputs,
		.eventSubscriptionName = "Inputs",
		.category = "inputs",
		.complexity = 2,
		.initialVersion = "5.0.0",
		.rpcVersion = -1,
	};
};

using InputVolumeMetersEvent = EventProcedure<"InputVolumeMeters", InputVolumeMetersEventData>;
template <>
struct EventContract<InputVolumeMetersEvent> {
	static constexpr EventContractMeta meta{
		.eventType = "InputVolumeMeters",
		.description = "A high-volume event providing volume levels of all active inputs every 50 milliseconds.",
		.subscription = EventSubscription::InputVolumeMeters,
		.eventSubscriptionName = "InputVolumeMeters",
		.category = "inputs",
		.complexity = 4,
		.initialVersion = "5.0.0",
		.rpcVersion = -1,
	};
};

} // namespace ObsWebSocket::Protocol
