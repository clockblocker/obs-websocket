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

#include <cstdint>
#include <string>
#include <vector>

#include "../EventRuntime.h"
#include "../ObsProtocolEnums.h"
#include "../types/Audio.h"
#include "../types/DynamicObject.h"
#include "../types/VolumeMeter.h"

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

using InputCreatedEvent = EventProcedure<"InputCreated", InputCreatedEventData>;
template <>
struct EventRuntimeInfo<InputCreatedEvent> {
	static constexpr EventRuntimeMeta meta{
		.eventType = "InputCreated",
		.subscription = EventSubscription::Inputs,
	};
};

using InputRemovedEvent = EventProcedure<"InputRemoved", InputRemovedEventData>;
template <>
struct EventRuntimeInfo<InputRemovedEvent> {
	static constexpr EventRuntimeMeta meta{
		.eventType = "InputRemoved",
		.subscription = EventSubscription::Inputs,
	};
};

using InputNameChangedEvent = EventProcedure<"InputNameChanged", InputNameChangedEventData>;
template <>
struct EventRuntimeInfo<InputNameChangedEvent> {
	static constexpr EventRuntimeMeta meta{
		.eventType = "InputNameChanged",
		.subscription = EventSubscription::Inputs,
	};
};

using InputSettingsChangedEvent = EventProcedure<"InputSettingsChanged", InputSettingsChangedEventData>;
template <>
struct EventRuntimeInfo<InputSettingsChangedEvent> {
	static constexpr EventRuntimeMeta meta{
		.eventType = "InputSettingsChanged",
		.subscription = EventSubscription::Inputs,
	};
};

using InputActiveStateChangedEvent = EventProcedure<"InputActiveStateChanged", InputActiveStateChangedEventData>;
template <>
struct EventRuntimeInfo<InputActiveStateChangedEvent> {
	static constexpr EventRuntimeMeta meta{
		.eventType = "InputActiveStateChanged",
		.subscription = EventSubscription::InputActiveStateChanged,
	};
};

using InputShowStateChangedEvent = EventProcedure<"InputShowStateChanged", InputShowStateChangedEventData>;
template <>
struct EventRuntimeInfo<InputShowStateChangedEvent> {
	static constexpr EventRuntimeMeta meta{
		.eventType = "InputShowStateChanged",
		.subscription = EventSubscription::InputShowStateChanged,
	};
};

using InputMuteStateChangedEvent = EventProcedure<"InputMuteStateChanged", InputMuteStateChangedEventData>;
template <>
struct EventRuntimeInfo<InputMuteStateChangedEvent> {
	static constexpr EventRuntimeMeta meta{
		.eventType = "InputMuteStateChanged",
		.subscription = EventSubscription::Inputs,
	};
};

using InputVolumeChangedEvent = EventProcedure<"InputVolumeChanged", InputVolumeChangedEventData>;
template <>
struct EventRuntimeInfo<InputVolumeChangedEvent> {
	static constexpr EventRuntimeMeta meta{
		.eventType = "InputVolumeChanged",
		.subscription = EventSubscription::Inputs,
	};
};

using InputAudioBalanceChangedEvent = EventProcedure<"InputAudioBalanceChanged", InputAudioBalanceChangedEventData>;
template <>
struct EventRuntimeInfo<InputAudioBalanceChangedEvent> {
	static constexpr EventRuntimeMeta meta{
		.eventType = "InputAudioBalanceChanged",
		.subscription = EventSubscription::Inputs,
	};
};

using InputAudioSyncOffsetChangedEvent = EventProcedure<"InputAudioSyncOffsetChanged", InputAudioSyncOffsetChangedEventData>;
template <>
struct EventRuntimeInfo<InputAudioSyncOffsetChangedEvent> {
	static constexpr EventRuntimeMeta meta{
		.eventType = "InputAudioSyncOffsetChanged",
		.subscription = EventSubscription::Inputs,
	};
};

using InputAudioTracksChangedEvent = EventProcedure<"InputAudioTracksChanged", InputAudioTracksChangedEventData>;
template <>
struct EventRuntimeInfo<InputAudioTracksChangedEvent> {
	static constexpr EventRuntimeMeta meta{
		.eventType = "InputAudioTracksChanged",
		.subscription = EventSubscription::Inputs,
	};
};

using InputAudioMonitorTypeChangedEvent = EventProcedure<"InputAudioMonitorTypeChanged", InputAudioMonitorTypeChangedEventData>;
template <>
struct EventRuntimeInfo<InputAudioMonitorTypeChangedEvent> {
	static constexpr EventRuntimeMeta meta{
		.eventType = "InputAudioMonitorTypeChanged",
		.subscription = EventSubscription::Inputs,
	};
};

using InputVolumeMetersEvent = EventProcedure<"InputVolumeMeters", InputVolumeMetersEventData>;
template <>
struct EventRuntimeInfo<InputVolumeMetersEvent> {
	static constexpr EventRuntimeMeta meta{
		.eventType = "InputVolumeMeters",
		.subscription = EventSubscription::InputVolumeMeters,
	};
};

} // namespace ObsWebSocket::Protocol
