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

#include <cmath>

#include "EventHandler.h"
#include "../protocol/events/Inputs.h"
#include "../utils/Json.h"

using namespace ObsWebSocket::Protocol;

void EventHandler::HandleInputCreated(obs_source_t *source)
{
	std::string inputKind = obs_source_get_id(source);
	OBSDataAutoRelease inputSettings = obs_source_get_settings(source);
	OBSDataAutoRelease defaultInputSettings = obs_get_source_defaults(inputKind.c_str());

	BroadcastTypedEvent<InputCreatedEvent>({
		.inputName = obs_source_get_name(source),
		.inputUuid = obs_source_get_uuid(source),
		.inputKind = std::move(inputKind),
		.unversionedInputKind = obs_source_get_unversioned_id(source),
		.inputKindCaps = obs_source_get_output_flags(source),
		.inputSettings = Utils::Json::ObsDataToRawJson(inputSettings),
		.defaultInputSettings = Utils::Json::ObsDataToRawJson(defaultInputSettings, true),
	});
}

void EventHandler::HandleInputRemoved(obs_source_t *source)
{
	BroadcastTypedEvent<InputRemovedEvent>({
		.inputName = obs_source_get_name(source),
		.inputUuid = obs_source_get_uuid(source),
	});
}

void EventHandler::HandleInputNameChanged(obs_source_t *source, std::string oldInputName, std::string inputName)
{
	BroadcastTypedEvent<InputNameChangedEvent>({
		.inputUuid = obs_source_get_uuid(source),
		.oldInputName = std::move(oldInputName),
		.inputName = std::move(inputName),
	});
}

void EventHandler::HandleInputSettingsChanged(obs_source_t *source)
{
	OBSDataAutoRelease inputSettings = obs_source_get_settings(source);

	BroadcastTypedEvent<InputSettingsChangedEvent>({
		.inputName = obs_source_get_name(source),
		.inputUuid = obs_source_get_uuid(source),
		.inputSettings = Utils::Json::ObsDataToRawJson(inputSettings),
	});
}

void EventHandler::HandleInputActiveStateChanged(void *param, calldata_t *data)
{
	auto eventHandler = static_cast<EventHandler *>(param);

	if (!eventHandler->_inputActiveStateChangedRef.load())
		return;

	obs_source_t *source = GetCalldataPointer<obs_source_t>(data, "source");
	if (!source)
		return;

	if (obs_source_get_type(source) != OBS_SOURCE_TYPE_INPUT)
		return;

	eventHandler->BroadcastTypedEvent<InputActiveStateChangedEvent>({
		.inputName = obs_source_get_name(source),
		.inputUuid = obs_source_get_uuid(source),
		.videoActive = obs_source_active(source),
	});
}

void EventHandler::HandleInputShowStateChanged(void *param, calldata_t *data)
{
	auto eventHandler = static_cast<EventHandler *>(param);

	if (!eventHandler->_inputShowStateChangedRef.load())
		return;

	obs_source_t *source = GetCalldataPointer<obs_source_t>(data, "source");
	if (!source)
		return;

	if (obs_source_get_type(source) != OBS_SOURCE_TYPE_INPUT)
		return;

	eventHandler->BroadcastTypedEvent<InputShowStateChangedEvent>({
		.inputName = obs_source_get_name(source),
		.inputUuid = obs_source_get_uuid(source),
		.videoShowing = obs_source_showing(source),
	});
}

void EventHandler::HandleInputMuteStateChanged(void *param, calldata_t *data)
{
	auto eventHandler = static_cast<EventHandler *>(param);

	obs_source_t *source = GetCalldataPointer<obs_source_t>(data, "source");
	if (!source)
		return;

	if (obs_source_get_type(source) != OBS_SOURCE_TYPE_INPUT)
		return;

	eventHandler->BroadcastTypedEvent<InputMuteStateChangedEvent>({
		.inputName = obs_source_get_name(source),
		.inputUuid = obs_source_get_uuid(source),
		.inputMuted = obs_source_muted(source),
	});
}

void EventHandler::HandleInputVolumeChanged(void *param, calldata_t *data)
{
	auto eventHandler = static_cast<EventHandler *>(param);

	obs_source_t *source = GetCalldataPointer<obs_source_t>(data, "source");
	if (!source)
		return;

	if (obs_source_get_type(source) != OBS_SOURCE_TYPE_INPUT)
		return;

	// Volume must be grabbed from the calldata. Running obs_source_get_volume() will return the previous value.
	double inputVolumeMul = calldata_float(data, "volume");

	double inputVolumeDb = obs_mul_to_db((float)inputVolumeMul);
	if (inputVolumeDb == -INFINITY)
		inputVolumeDb = -100;

	eventHandler->BroadcastTypedEvent<InputVolumeChangedEvent>({
		.inputName = obs_source_get_name(source),
		.inputUuid = obs_source_get_uuid(source),
		.inputVolumeMul = inputVolumeMul,
		.inputVolumeDb = inputVolumeDb,
	});
}

void EventHandler::HandleInputAudioBalanceChanged(void *param, calldata_t *data)
{
	auto eventHandler = static_cast<EventHandler *>(param);

	obs_source_t *source = GetCalldataPointer<obs_source_t>(data, "source");
	if (!source)
		return;

	if (obs_source_get_type(source) != OBS_SOURCE_TYPE_INPUT)
		return;

	float inputAudioBalance = (float)calldata_float(data, "balance");

	eventHandler->BroadcastTypedEvent<InputAudioBalanceChangedEvent>({
		.inputName = obs_source_get_name(source),
		.inputUuid = obs_source_get_uuid(source),
		.inputAudioBalance = inputAudioBalance,
	});
}

void EventHandler::HandleInputAudioSyncOffsetChanged(void *param, calldata_t *data)
{
	auto eventHandler = static_cast<EventHandler *>(param);

	obs_source_t *source = GetCalldataPointer<obs_source_t>(data, "source");
	if (!source)
		return;

	if (obs_source_get_type(source) != OBS_SOURCE_TYPE_INPUT)
		return;

	long long inputAudioSyncOffset = calldata_int(data, "offset");

	eventHandler->BroadcastTypedEvent<InputAudioSyncOffsetChangedEvent>({
		.inputName = obs_source_get_name(source),
		.inputUuid = obs_source_get_uuid(source),
		.inputAudioSyncOffset = inputAudioSyncOffset / 1000000,
	});
}

void EventHandler::HandleInputAudioTracksChanged(void *param, calldata_t *data)
{
	auto eventHandler = static_cast<EventHandler *>(param);

	obs_source_t *source = GetCalldataPointer<obs_source_t>(data, "source");
	if (!source)
		return;

	if (obs_source_get_type(source) != OBS_SOURCE_TYPE_INPUT)
		return;

	long long tracks = calldata_int(data, "mixers");

	static_assert(MAX_AUDIO_MIXES == 6, "InputAudioTracks covers 6 OBS audio tracks");
	InputAudioTracks inputAudioTracks{
		.track1 = (bool)((tracks >> 0) & 1),
		.track2 = (bool)((tracks >> 1) & 1),
		.track3 = (bool)((tracks >> 2) & 1),
		.track4 = (bool)((tracks >> 3) & 1),
		.track5 = (bool)((tracks >> 4) & 1),
		.track6 = (bool)((tracks >> 5) & 1),
	};

	eventHandler->BroadcastTypedEvent<InputAudioTracksChangedEvent>({
		.inputName = obs_source_get_name(source),
		.inputUuid = obs_source_get_uuid(source),
		.inputAudioTracks = inputAudioTracks,
	});
}

void EventHandler::HandleInputAudioMonitorTypeChanged(void *param, calldata_t *data)
{
	auto eventHandler = static_cast<EventHandler *>(param);

	obs_source_t *source = GetCalldataPointer<obs_source_t>(data, "source");
	if (!source)
		return;

	if (obs_source_get_type(source) != OBS_SOURCE_TYPE_INPUT)
		return;

	enum obs_monitoring_type monitorType = (obs_monitoring_type)calldata_int(data, "type");

	eventHandler->BroadcastTypedEvent<InputAudioMonitorTypeChangedEvent>({
		.inputName = obs_source_get_name(source),
		.inputUuid = obs_source_get_uuid(source),
		.monitorType = Utils::Json::ToProtocolMonitoringType(monitorType),
	});
}

void EventHandler::HandleInputVolumeMeters(std::vector<InputVolumeMeter> &inputs)
{
	BroadcastTypedEvent<InputVolumeMetersEvent>({
		.inputs = inputs,
	});
}
