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
#include <optional>
#include <string>
#include <vector>

#include <rfl/Present.hpp>

#include "../ObsProtocolEnums.h"
#include "../types/Audio.h"
#include "../types/DynamicObject.h"
#include "../types/ListProperty.h"
#include "../types/Validation.h"

namespace ObsWebSocket::Protocol {

struct GetInputListRequest {
	std::optional<NonEmptyString> inputKind;
};

struct GetInputListResponse {
	std::vector<InputEntry> inputs;
};

struct GetInputKindListRequest {
	std::optional<bool> unversioned;
};

struct GetInputKindListResponse {
	std::vector<std::string> inputKinds;
};

struct GetSpecialInputsResponse {
	rfl::Present<std::optional<std::string>> desktop1;
	rfl::Present<std::optional<std::string>> desktop2;
	rfl::Present<std::optional<std::string>> mic1;
	rfl::Present<std::optional<std::string>> mic2;
	rfl::Present<std::optional<std::string>> mic3;
	rfl::Present<std::optional<std::string>> mic4;
};

struct CreateInputRequest {
	std::optional<NonEmptyString> canvasUuid;
	std::optional<NonEmptyString> sceneName;
	std::optional<NonEmptyString> sceneUuid;
	NonEmptyString inputName;
	NonEmptyString inputKind;
	std::optional<RawJsonObject> inputSettings;
	std::optional<bool> sceneItemEnabled;
};

struct CreateInputResponse {
	std::string inputUuid;
	int64_t sceneItemId = 0;
};

struct RemoveInputRequest {
	std::optional<NonEmptyString> inputName;
	std::optional<NonEmptyString> inputUuid;
};

struct SetInputNameRequest {
	std::optional<NonEmptyString> inputName;
	std::optional<NonEmptyString> inputUuid;
	NonEmptyString newInputName;
};

struct GetInputDefaultSettingsRequest {
	NonEmptyString inputKind;
};

struct GetInputDefaultSettingsResponse {
	RawJsonObject defaultInputSettings = MakeEmptyRawJsonObject();
};

struct GetInputSettingsRequest {
	std::optional<NonEmptyString> inputName;
	std::optional<NonEmptyString> inputUuid;
};

struct GetInputSettingsResponse {
	RawJsonObject inputSettings = MakeEmptyRawJsonObject();
	std::string inputKind;
};

struct SetInputSettingsRequest {
	std::optional<NonEmptyString> inputName;
	std::optional<NonEmptyString> inputUuid;
	RawJsonObject inputSettings;
	std::optional<bool> overlay;
};

struct GetInputMuteRequest {
	std::optional<NonEmptyString> inputName;
	std::optional<NonEmptyString> inputUuid;
};

struct GetInputMuteResponse {
	bool inputMuted = false;
};

struct SetInputMuteRequest {
	std::optional<NonEmptyString> inputName;
	std::optional<NonEmptyString> inputUuid;
	bool inputMuted = false;
};

struct ToggleInputMuteRequest {
	std::optional<NonEmptyString> inputName;
	std::optional<NonEmptyString> inputUuid;
};

struct ToggleInputMuteResponse {
	bool inputMuted = false;
};

struct GetInputVolumeRequest {
	std::optional<NonEmptyString> inputName;
	std::optional<NonEmptyString> inputUuid;
};

struct GetInputVolumeResponse {
	double inputVolumeMul = 0.0;
	double inputVolumeDb = 0.0;
};

struct SetInputVolumeRequest {
	std::optional<NonEmptyString> inputName;
	std::optional<NonEmptyString> inputUuid;
	std::optional<VolumeMul> inputVolumeMul;
	std::optional<VolumeDb> inputVolumeDb;
};

struct GetInputAudioBalanceRequest {
	std::optional<NonEmptyString> inputName;
	std::optional<NonEmptyString> inputUuid;
};

struct GetInputAudioBalanceResponse {
	double inputAudioBalance = 0.0;
};

struct SetInputAudioBalanceRequest {
	std::optional<NonEmptyString> inputName;
	std::optional<NonEmptyString> inputUuid;
	NormalizedFloat inputAudioBalance;
};

struct GetInputAudioSyncOffsetRequest {
	std::optional<NonEmptyString> inputName;
	std::optional<NonEmptyString> inputUuid;
};

struct GetInputAudioSyncOffsetResponse {
	int64_t inputAudioSyncOffset = 0;
};

struct SetInputAudioSyncOffsetRequest {
	std::optional<NonEmptyString> inputName;
	std::optional<NonEmptyString> inputUuid;
	AudioSyncOffset inputAudioSyncOffset;
};

struct GetInputAudioMonitorTypeRequest {
	std::optional<NonEmptyString> inputName;
	std::optional<NonEmptyString> inputUuid;
};

struct GetInputAudioMonitorTypeResponse {
	ObsMonitoringType monitorType = ObsMonitoringType::OBS_MONITORING_TYPE_NONE;
};

struct SetInputAudioMonitorTypeRequest {
	std::optional<NonEmptyString> inputName;
	std::optional<NonEmptyString> inputUuid;
	ObsMonitoringType monitorType;
};

struct GetInputAudioTracksRequest {
	std::optional<NonEmptyString> inputName;
	std::optional<NonEmptyString> inputUuid;
};

struct GetInputAudioTracksResponse {
	InputAudioTracks inputAudioTracks;
};

struct SetInputAudioTracksRequest {
	std::optional<NonEmptyString> inputName;
	std::optional<NonEmptyString> inputUuid;
	InputAudioTracksPatch inputAudioTracks;
};

struct GetInputDeinterlaceModeRequest {
	std::optional<NonEmptyString> inputName;
	std::optional<NonEmptyString> inputUuid;
};

struct GetInputDeinterlaceModeResponse {
	ObsDeinterlaceMode inputDeinterlaceMode = ObsDeinterlaceMode::OBS_DEINTERLACE_MODE_DISABLE;
};

struct SetInputDeinterlaceModeRequest {
	std::optional<NonEmptyString> inputName;
	std::optional<NonEmptyString> inputUuid;
	ObsDeinterlaceMode inputDeinterlaceMode;
};

struct GetInputDeinterlaceFieldOrderRequest {
	std::optional<NonEmptyString> inputName;
	std::optional<NonEmptyString> inputUuid;
};

struct GetInputDeinterlaceFieldOrderResponse {
	ObsDeinterlaceFieldOrder inputDeinterlaceFieldOrder = ObsDeinterlaceFieldOrder::OBS_DEINTERLACE_FIELD_ORDER_TOP;
};

struct SetInputDeinterlaceFieldOrderRequest {
	std::optional<NonEmptyString> inputName;
	std::optional<NonEmptyString> inputUuid;
	ObsDeinterlaceFieldOrder inputDeinterlaceFieldOrder;
};

struct GetInputPropertiesListPropertyItemsRequest {
	std::optional<NonEmptyString> inputName;
	std::optional<NonEmptyString> inputUuid;
	NonEmptyString propertyName;
};

struct GetInputPropertiesListPropertyItemsResponse {
	std::vector<ListPropertyItem> propertyItems;
};

struct PressInputPropertiesButtonRequest {
	std::optional<NonEmptyString> inputName;
	std::optional<NonEmptyString> inputUuid;
	NonEmptyString propertyName;
};

} // namespace ObsWebSocket::Protocol
