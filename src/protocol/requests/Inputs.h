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

#include <rfl/Flatten.hpp>
#include <rfl/Present.hpp>

#include "../ObsProtocolEnums.h"
#include "../types/Audio.h"
#include "../types/DynamicObject.h"
#include "../types/ListProperty.h"
#include "../types/Selectors.h"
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
	rfl::Flatten<SceneSelector> scene;
	NonEmptyString inputName;
	NonEmptyString inputKind;
	std::optional<RawJsonObject> inputSettings;
	std::optional<bool> sceneItemEnabled;
};

struct CreateInputResponse {
	std::string inputUuid;
	int64_t sceneItemId = 0;
};

using RemoveInputRequest = InputSelector;

struct SetInputNameRequest {
	rfl::Flatten<InputSelector> input;
	NonEmptyString newInputName;
};

struct GetInputDefaultSettingsRequest {
	NonEmptyString inputKind;
};

struct GetInputDefaultSettingsResponse {
	RawJsonObject defaultInputSettings = MakeEmptyRawJsonObject();
};

using GetInputSettingsRequest = InputSelector;

struct GetInputSettingsResponse {
	RawJsonObject inputSettings = MakeEmptyRawJsonObject();
	std::string inputKind;
};

struct SetInputSettingsRequest {
	rfl::Flatten<InputSelector> input;
	RawJsonObject inputSettings;
	std::optional<bool> overlay;
};

using GetInputMuteRequest = InputSelector;

struct GetInputMuteResponse {
	bool inputMuted = false;
};

struct SetInputMuteRequest {
	rfl::Flatten<InputSelector> input;
	bool inputMuted = false;
};

using ToggleInputMuteRequest = InputSelector;

struct ToggleInputMuteResponse {
	bool inputMuted = false;
};

using GetInputVolumeRequest = InputSelector;

struct GetInputVolumeResponse {
	double inputVolumeMul = 0.0;
	double inputVolumeDb = 0.0;
};

struct SetInputVolumeRequest {
	rfl::Flatten<InputSelector> input;
	std::optional<VolumeMul> inputVolumeMul;
	std::optional<VolumeDb> inputVolumeDb;
};

using GetInputAudioBalanceRequest = InputSelector;

struct GetInputAudioBalanceResponse {
	double inputAudioBalance = 0.0;
};

struct SetInputAudioBalanceRequest {
	rfl::Flatten<InputSelector> input;
	NormalizedFloat inputAudioBalance;
};

using GetInputAudioSyncOffsetRequest = InputSelector;

struct GetInputAudioSyncOffsetResponse {
	int64_t inputAudioSyncOffset = 0;
};

struct SetInputAudioSyncOffsetRequest {
	rfl::Flatten<InputSelector> input;
	AudioSyncOffset inputAudioSyncOffset;
};

using GetInputAudioMonitorTypeRequest = InputSelector;

struct GetInputAudioMonitorTypeResponse {
	ObsMonitoringType monitorType = ObsMonitoringType::OBS_MONITORING_TYPE_NONE;
};

struct SetInputAudioMonitorTypeRequest {
	rfl::Flatten<InputSelector> input;
	ObsMonitoringType monitorType;
};

using GetInputAudioTracksRequest = InputSelector;

struct GetInputAudioTracksResponse {
	InputAudioTracks inputAudioTracks;
};

struct SetInputAudioTracksRequest {
	rfl::Flatten<InputSelector> input;
	InputAudioTracksPatch inputAudioTracks;
};

using GetInputDeinterlaceModeRequest = InputSelector;

struct GetInputDeinterlaceModeResponse {
	ObsDeinterlaceMode inputDeinterlaceMode = ObsDeinterlaceMode::OBS_DEINTERLACE_MODE_DISABLE;
};

struct SetInputDeinterlaceModeRequest {
	rfl::Flatten<InputSelector> input;
	ObsDeinterlaceMode inputDeinterlaceMode;
};

using GetInputDeinterlaceFieldOrderRequest = InputSelector;

struct GetInputDeinterlaceFieldOrderResponse {
	ObsDeinterlaceFieldOrder inputDeinterlaceFieldOrder = ObsDeinterlaceFieldOrder::OBS_DEINTERLACE_FIELD_ORDER_TOP;
};

struct SetInputDeinterlaceFieldOrderRequest {
	rfl::Flatten<InputSelector> input;
	ObsDeinterlaceFieldOrder inputDeinterlaceFieldOrder;
};

struct GetInputPropertiesListPropertyItemsRequest {
	rfl::Flatten<InputSelector> input;
	NonEmptyString propertyName;
};

struct GetInputPropertiesListPropertyItemsResponse {
	std::vector<ListPropertyItem> propertyItems;
};

struct PressInputPropertiesButtonRequest {
	rfl::Flatten<InputSelector> input;
	NonEmptyString propertyName;
};

} // namespace ObsWebSocket::Protocol
