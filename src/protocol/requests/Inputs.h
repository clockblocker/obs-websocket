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
#include <span>
#include <string>
#include <vector>

// Interim Qt keyword collision guard (see Envelopes.h; fixed in reflect-cpp #375).
#pragma push_macro("emit")
#undef emit
#include <rfl/rpc/Types.hpp>
#pragma pop_macro("emit")

#include "../CommonTypes.h"
#include "../ContractMeta.h"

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

namespace rfl {

template <>
struct Metadata<ObsWebSocket::Protocol::GetInputListRequest> {
	static constexpr std::array<FieldMeta, 1> fields = {{
		{.name = "inputKind", .description = "Restrict the array to only inputs of the specified kind"},
	}};
};

template <>
struct Metadata<ObsWebSocket::Protocol::GetInputListResponse> {
	static constexpr std::array<FieldMeta, 1> fields = {{
		{.name = "inputs", .description = "Array of inputs"},
	}};
};

template <>
struct Metadata<ObsWebSocket::Protocol::GetInputKindListRequest> {
	static constexpr std::array<FieldMeta, 1> fields = {{
		{.name = "unversioned", .description = "True == Return all kinds as unversioned, False == Return with version suffixes (if available)"},
	}};
};

template <>
struct Metadata<ObsWebSocket::Protocol::GetInputKindListResponse> {
	static constexpr std::array<FieldMeta, 1> fields = {{
		{.name = "inputKinds", .description = "Array of input kinds"},
	}};
};

template <>
struct Metadata<ObsWebSocket::Protocol::GetSpecialInputsResponse> {
	static constexpr std::array<FieldMeta, 6> fields = {{
		{.name = "desktop1", .description = "Name of the Desktop Audio input"},
		{.name = "desktop2", .description = "Name of the Desktop Audio 2 input"},
		{.name = "mic1", .description = "Name of the Mic/Auxiliary Audio input"},
		{.name = "mic2", .description = "Name of the Mic/Auxiliary Audio 2 input"},
		{.name = "mic3", .description = "Name of the Mic/Auxiliary Audio 3 input"},
		{.name = "mic4", .description = "Name of the Mic/Auxiliary Audio 4 input"},
	}};
};

template <>
struct Metadata<ObsWebSocket::Protocol::CreateInputRequest> {
	static constexpr std::array<FieldMeta, 7> fields = {{
		{.name = "canvasUuid", .description = "UUID of the canvas the scene is in, if using the sceneName field"},
		{.name = "sceneName", .description = "Name of the scene to add the input to as a scene item"},
		{.name = "sceneUuid", .description = "UUID of the scene to add the input to as a scene item"},
		{.name = "inputName", .description = "Name of the new input to created"},
		{.name = "inputKind", .description = "The kind of input to be created"},
		{.name = "inputSettings", .description = "Settings object to initialize the input with"},
		{.name = "sceneItemEnabled", .description = "Whether to set the created scene item to enabled or disabled"},
	}};
};

template <>
struct Metadata<ObsWebSocket::Protocol::CreateInputResponse> {
	static constexpr std::array<FieldMeta, 2> fields = {{
		{.name = "inputUuid", .description = "UUID of the newly created input"},
		{.name = "sceneItemId", .description = "ID of the newly created scene item"},
	}};
};

template <>
struct Metadata<ObsWebSocket::Protocol::RemoveInputRequest> {
	static constexpr std::array<FieldMeta, 2> fields = {{
		{.name = "inputName", .description = "Name of the input to remove"},
		{.name = "inputUuid", .description = "UUID of the input to remove"},
	}};
};

template <>
struct Metadata<ObsWebSocket::Protocol::SetInputNameRequest> {
	static constexpr std::array<FieldMeta, 3> fields = {{
		{.name = "inputName", .description = "Current input name"},
		{.name = "inputUuid", .description = "Current input UUID"},
		{.name = "newInputName", .description = "New name for the input"},
	}};
};

template <>
struct Metadata<ObsWebSocket::Protocol::GetInputDefaultSettingsRequest> {
	static constexpr std::array<FieldMeta, 1> fields = {{
		{.name = "inputKind", .description = "Input kind to get the default settings for"},
	}};
};

template <>
struct Metadata<ObsWebSocket::Protocol::GetInputDefaultSettingsResponse> {
	static constexpr std::array<FieldMeta, 1> fields = {{
		{.name = "defaultInputSettings", .description = "Object of default settings for the input kind"},
	}};
};

template <>
struct Metadata<ObsWebSocket::Protocol::GetInputSettingsRequest> {
	static constexpr std::array<FieldMeta, 2> fields = {{
		{.name = "inputName", .description = "Name of the input to get the settings of"},
		{.name = "inputUuid", .description = "UUID of the input to get the settings of"},
	}};
};

template <>
struct Metadata<ObsWebSocket::Protocol::GetInputSettingsResponse> {
	static constexpr std::array<FieldMeta, 2> fields = {{
		{.name = "inputSettings", .description = "Object of settings for the input"},
		{.name = "inputKind", .description = "The kind of the input"},
	}};
};

template <>
struct Metadata<ObsWebSocket::Protocol::SetInputSettingsRequest> {
	static constexpr std::array<FieldMeta, 4> fields = {{
		{.name = "inputName", .description = "Name of the input to set the settings of"},
		{.name = "inputUuid", .description = "UUID of the input to set the settings of"},
		{.name = "inputSettings", .description = "Object of settings to apply"},
		{.name = "overlay", .description = "True == apply the settings on top of existing ones, False == reset the input to its defaults, then apply settings."},
	}};
};

template <>
struct Metadata<ObsWebSocket::Protocol::GetInputMuteRequest> {
	static constexpr std::array<FieldMeta, 2> fields = {{
		{.name = "inputName", .description = "Name of input to get the mute state of"},
		{.name = "inputUuid", .description = "UUID of input to get the mute state of"},
	}};
};

template <>
struct Metadata<ObsWebSocket::Protocol::GetInputMuteResponse> {
	static constexpr std::array<FieldMeta, 1> fields = {{
		{.name = "inputMuted", .description = "Whether the input is muted"},
	}};
};

template <>
struct Metadata<ObsWebSocket::Protocol::SetInputMuteRequest> {
	static constexpr std::array<FieldMeta, 3> fields = {{
		{.name = "inputName", .description = "Name of the input to set the mute state of"},
		{.name = "inputUuid", .description = "UUID of the input to set the mute state of"},
		{.name = "inputMuted", .description = "Whether to mute the input or not"},
	}};
};

template <>
struct Metadata<ObsWebSocket::Protocol::ToggleInputMuteRequest> {
	static constexpr std::array<FieldMeta, 2> fields = {{
		{.name = "inputName", .description = "Name of the input to toggle the mute state of"},
		{.name = "inputUuid", .description = "UUID of the input to toggle the mute state of"},
	}};
};

template <>
struct Metadata<ObsWebSocket::Protocol::ToggleInputMuteResponse> {
	static constexpr std::array<FieldMeta, 1> fields = {{
		{.name = "inputMuted", .description = "Whether the input has been muted or unmuted"},
	}};
};

template <>
struct Metadata<ObsWebSocket::Protocol::GetInputVolumeRequest> {
	static constexpr std::array<FieldMeta, 2> fields = {{
		{.name = "inputName", .description = "Name of the input to get the volume of"},
		{.name = "inputUuid", .description = "UUID of the input to get the volume of"},
	}};
};

template <>
struct Metadata<ObsWebSocket::Protocol::GetInputVolumeResponse> {
	static constexpr std::array<FieldMeta, 2> fields = {{
		{.name = "inputVolumeMul", .description = "Volume setting in mul"},
		{.name = "inputVolumeDb", .description = "Volume setting in dB"},
	}};
};

template <>
struct Metadata<ObsWebSocket::Protocol::SetInputVolumeRequest> {
	static constexpr std::array<FieldMeta, 4> fields = {{
		{.name = "inputName", .description = "Name of the input to set the volume of"},
		{.name = "inputUuid", .description = "UUID of the input to set the volume of"},
		{.name = "inputVolumeMul", .description = "Volume setting in mul"},
		{.name = "inputVolumeDb", .description = "Volume setting in dB"},
	}};
};

template <>
struct Metadata<ObsWebSocket::Protocol::GetInputAudioBalanceRequest> {
	static constexpr std::array<FieldMeta, 2> fields = {{
		{.name = "inputName", .description = "Name of the input to get the audio balance of"},
		{.name = "inputUuid", .description = "UUID of the input to get the audio balance of"},
	}};
};

template <>
struct Metadata<ObsWebSocket::Protocol::GetInputAudioBalanceResponse> {
	static constexpr std::array<FieldMeta, 1> fields = {{
		{.name = "inputAudioBalance", .description = "Audio balance value from 0.0-1.0"},
	}};
};

template <>
struct Metadata<ObsWebSocket::Protocol::SetInputAudioBalanceRequest> {
	static constexpr std::array<FieldMeta, 3> fields = {{
		{.name = "inputName", .description = "Name of the input to set the audio balance of"},
		{.name = "inputUuid", .description = "UUID of the input to set the audio balance of"},
		{.name = "inputAudioBalance", .description = "New audio balance value"},
	}};
};

template <>
struct Metadata<ObsWebSocket::Protocol::GetInputAudioSyncOffsetRequest> {
	static constexpr std::array<FieldMeta, 2> fields = {{
		{.name = "inputName", .description = "Name of the input to get the audio sync offset of"},
		{.name = "inputUuid", .description = "UUID of the input to get the audio sync offset of"},
	}};
};

template <>
struct Metadata<ObsWebSocket::Protocol::GetInputAudioSyncOffsetResponse> {
	static constexpr std::array<FieldMeta, 1> fields = {{
		{.name = "inputAudioSyncOffset", .description = "Audio sync offset in milliseconds"},
	}};
};

template <>
struct Metadata<ObsWebSocket::Protocol::SetInputAudioSyncOffsetRequest> {
	static constexpr std::array<FieldMeta, 3> fields = {{
		{.name = "inputName", .description = "Name of the input to set the audio sync offset of"},
		{.name = "inputUuid", .description = "UUID of the input to set the audio sync offset of"},
		{.name = "inputAudioSyncOffset", .description = "New audio sync offset in milliseconds"},
	}};
};

template <>
struct Metadata<ObsWebSocket::Protocol::GetInputAudioMonitorTypeRequest> {
	static constexpr std::array<FieldMeta, 2> fields = {{
		{.name = "inputName", .description = "Name of the input to get the audio monitor type of"},
		{.name = "inputUuid", .description = "UUID of the input to get the audio monitor type of"},
	}};
};

template <>
struct Metadata<ObsWebSocket::Protocol::GetInputAudioMonitorTypeResponse> {
	static constexpr std::array<FieldMeta, 1> fields = {{
		{.name = "monitorType", .description = "Audio monitor type"},
	}};
};

template <>
struct Metadata<ObsWebSocket::Protocol::SetInputAudioMonitorTypeRequest> {
	static constexpr std::array<FieldMeta, 3> fields = {{
		{.name = "inputName", .description = "Name of the input to set the audio monitor type of"},
		{.name = "inputUuid", .description = "UUID of the input to set the audio monitor type of"},
		{.name = "monitorType", .description = "Audio monitor type"},
	}};
};

template <>
struct Metadata<ObsWebSocket::Protocol::GetInputAudioTracksRequest> {
	static constexpr std::array<FieldMeta, 2> fields = {{
		{.name = "inputName", .description = "Name of the input"},
		{.name = "inputUuid", .description = "UUID of the input"},
	}};
};

template <>
struct Metadata<ObsWebSocket::Protocol::GetInputAudioTracksResponse> {
	static constexpr std::array<FieldMeta, 1> fields = {{
		{.name = "inputAudioTracks", .description = "Object of audio tracks and associated enable states"},
	}};
};

template <>
struct Metadata<ObsWebSocket::Protocol::SetInputAudioTracksRequest> {
	static constexpr std::array<FieldMeta, 3> fields = {{
		{.name = "inputName", .description = "Name of the input"},
		{.name = "inputUuid", .description = "UUID of the input"},
		{.name = "inputAudioTracks", .description = "Track settings to apply"},
	}};
};

template <>
struct Metadata<ObsWebSocket::Protocol::GetInputDeinterlaceModeRequest> {
	static constexpr std::array<FieldMeta, 2> fields = {{
		{.name = "inputName", .description = "Name of the input"},
		{.name = "inputUuid", .description = "UUID of the input"},
	}};
};

template <>
struct Metadata<ObsWebSocket::Protocol::GetInputDeinterlaceModeResponse> {
	static constexpr std::array<FieldMeta, 1> fields = {{
		{.name = "inputDeinterlaceMode", .description = "Deinterlace mode of the input"},
	}};
};

template <>
struct Metadata<ObsWebSocket::Protocol::SetInputDeinterlaceModeRequest> {
	static constexpr std::array<FieldMeta, 3> fields = {{
		{.name = "inputName", .description = "Name of the input"},
		{.name = "inputUuid", .description = "UUID of the input"},
		{.name = "inputDeinterlaceMode", .description = "Deinterlace mode for the input"},
	}};
};

template <>
struct Metadata<ObsWebSocket::Protocol::GetInputDeinterlaceFieldOrderRequest> {
	static constexpr std::array<FieldMeta, 2> fields = {{
		{.name = "inputName", .description = "Name of the input"},
		{.name = "inputUuid", .description = "UUID of the input"},
	}};
};

template <>
struct Metadata<ObsWebSocket::Protocol::GetInputDeinterlaceFieldOrderResponse> {
	static constexpr std::array<FieldMeta, 1> fields = {{
		{.name = "inputDeinterlaceFieldOrder", .description = "Deinterlace field order of the input"},
	}};
};

template <>
struct Metadata<ObsWebSocket::Protocol::SetInputDeinterlaceFieldOrderRequest> {
	static constexpr std::array<FieldMeta, 3> fields = {{
		{.name = "inputName", .description = "Name of the input"},
		{.name = "inputUuid", .description = "UUID of the input"},
		{.name = "inputDeinterlaceFieldOrder", .description = "Deinterlace field order for the input"},
	}};
};

template <>
struct Metadata<ObsWebSocket::Protocol::GetInputPropertiesListPropertyItemsRequest> {
	static constexpr std::array<FieldMeta, 3> fields = {{
		{.name = "inputName", .description = "Name of the input"},
		{.name = "inputUuid", .description = "UUID of the input"},
		{.name = "propertyName", .description = "Name of the list property to get the items of"},
	}};
};

template <>
struct Metadata<ObsWebSocket::Protocol::GetInputPropertiesListPropertyItemsResponse> {
	static constexpr std::array<FieldMeta, 1> fields = {{
		{.name = "propertyItems", .description = "Array of items in the list property"},
	}};
};

template <>
struct Metadata<ObsWebSocket::Protocol::PressInputPropertiesButtonRequest> {
	static constexpr std::array<FieldMeta, 3> fields = {{
		{.name = "inputName", .description = "Name of the input"},
		{.name = "inputUuid", .description = "UUID of the input"},
		{.name = "propertyName", .description = "Name of the button property to press"},
	}};
};

template <> struct SchemaName<ObsWebSocket::Protocol::GetInputListRequest> { static constexpr std::string_view value = "GetInputListRequest"; };
template <> struct SchemaName<ObsWebSocket::Protocol::GetInputListResponse> { static constexpr std::string_view value = "GetInputListResponse"; };
template <> struct SchemaName<ObsWebSocket::Protocol::GetInputKindListRequest> { static constexpr std::string_view value = "GetInputKindListRequest"; };
template <> struct SchemaName<ObsWebSocket::Protocol::GetInputKindListResponse> { static constexpr std::string_view value = "GetInputKindListResponse"; };
template <> struct SchemaName<ObsWebSocket::Protocol::GetSpecialInputsResponse> { static constexpr std::string_view value = "GetSpecialInputsResponse"; };
template <> struct SchemaName<ObsWebSocket::Protocol::CreateInputRequest> { static constexpr std::string_view value = "CreateInputRequest"; };
template <> struct SchemaName<ObsWebSocket::Protocol::CreateInputResponse> { static constexpr std::string_view value = "CreateInputResponse"; };
template <> struct SchemaName<ObsWebSocket::Protocol::RemoveInputRequest> { static constexpr std::string_view value = "RemoveInputRequest"; };
template <> struct SchemaName<ObsWebSocket::Protocol::SetInputNameRequest> { static constexpr std::string_view value = "SetInputNameRequest"; };
template <> struct SchemaName<ObsWebSocket::Protocol::GetInputDefaultSettingsRequest> { static constexpr std::string_view value = "GetInputDefaultSettingsRequest"; };
template <> struct SchemaName<ObsWebSocket::Protocol::GetInputDefaultSettingsResponse> { static constexpr std::string_view value = "GetInputDefaultSettingsResponse"; };
template <> struct SchemaName<ObsWebSocket::Protocol::GetInputSettingsRequest> { static constexpr std::string_view value = "GetInputSettingsRequest"; };
template <> struct SchemaName<ObsWebSocket::Protocol::GetInputSettingsResponse> { static constexpr std::string_view value = "GetInputSettingsResponse"; };
template <> struct SchemaName<ObsWebSocket::Protocol::SetInputSettingsRequest> { static constexpr std::string_view value = "SetInputSettingsRequest"; };
template <> struct SchemaName<ObsWebSocket::Protocol::GetInputMuteRequest> { static constexpr std::string_view value = "GetInputMuteRequest"; };
template <> struct SchemaName<ObsWebSocket::Protocol::GetInputMuteResponse> { static constexpr std::string_view value = "GetInputMuteResponse"; };
template <> struct SchemaName<ObsWebSocket::Protocol::SetInputMuteRequest> { static constexpr std::string_view value = "SetInputMuteRequest"; };
template <> struct SchemaName<ObsWebSocket::Protocol::ToggleInputMuteRequest> { static constexpr std::string_view value = "ToggleInputMuteRequest"; };
template <> struct SchemaName<ObsWebSocket::Protocol::ToggleInputMuteResponse> { static constexpr std::string_view value = "ToggleInputMuteResponse"; };
template <> struct SchemaName<ObsWebSocket::Protocol::GetInputVolumeRequest> { static constexpr std::string_view value = "GetInputVolumeRequest"; };
template <> struct SchemaName<ObsWebSocket::Protocol::GetInputVolumeResponse> { static constexpr std::string_view value = "GetInputVolumeResponse"; };
template <> struct SchemaName<ObsWebSocket::Protocol::SetInputVolumeRequest> { static constexpr std::string_view value = "SetInputVolumeRequest"; };
template <> struct SchemaName<ObsWebSocket::Protocol::GetInputAudioBalanceRequest> { static constexpr std::string_view value = "GetInputAudioBalanceRequest"; };
template <> struct SchemaName<ObsWebSocket::Protocol::GetInputAudioBalanceResponse> { static constexpr std::string_view value = "GetInputAudioBalanceResponse"; };
template <> struct SchemaName<ObsWebSocket::Protocol::SetInputAudioBalanceRequest> { static constexpr std::string_view value = "SetInputAudioBalanceRequest"; };
template <> struct SchemaName<ObsWebSocket::Protocol::GetInputAudioSyncOffsetRequest> { static constexpr std::string_view value = "GetInputAudioSyncOffsetRequest"; };
template <> struct SchemaName<ObsWebSocket::Protocol::GetInputAudioSyncOffsetResponse> { static constexpr std::string_view value = "GetInputAudioSyncOffsetResponse"; };
template <> struct SchemaName<ObsWebSocket::Protocol::SetInputAudioSyncOffsetRequest> { static constexpr std::string_view value = "SetInputAudioSyncOffsetRequest"; };
template <> struct SchemaName<ObsWebSocket::Protocol::GetInputAudioMonitorTypeRequest> { static constexpr std::string_view value = "GetInputAudioMonitorTypeRequest"; };
template <> struct SchemaName<ObsWebSocket::Protocol::GetInputAudioMonitorTypeResponse> { static constexpr std::string_view value = "GetInputAudioMonitorTypeResponse"; };
template <> struct SchemaName<ObsWebSocket::Protocol::SetInputAudioMonitorTypeRequest> { static constexpr std::string_view value = "SetInputAudioMonitorTypeRequest"; };
template <> struct SchemaName<ObsWebSocket::Protocol::GetInputAudioTracksRequest> { static constexpr std::string_view value = "GetInputAudioTracksRequest"; };
template <> struct SchemaName<ObsWebSocket::Protocol::GetInputAudioTracksResponse> { static constexpr std::string_view value = "GetInputAudioTracksResponse"; };
template <> struct SchemaName<ObsWebSocket::Protocol::SetInputAudioTracksRequest> { static constexpr std::string_view value = "SetInputAudioTracksRequest"; };
template <> struct SchemaName<ObsWebSocket::Protocol::GetInputDeinterlaceModeRequest> { static constexpr std::string_view value = "GetInputDeinterlaceModeRequest"; };
template <> struct SchemaName<ObsWebSocket::Protocol::GetInputDeinterlaceModeResponse> { static constexpr std::string_view value = "GetInputDeinterlaceModeResponse"; };
template <> struct SchemaName<ObsWebSocket::Protocol::SetInputDeinterlaceModeRequest> { static constexpr std::string_view value = "SetInputDeinterlaceModeRequest"; };
template <> struct SchemaName<ObsWebSocket::Protocol::GetInputDeinterlaceFieldOrderRequest> { static constexpr std::string_view value = "GetInputDeinterlaceFieldOrderRequest"; };
template <> struct SchemaName<ObsWebSocket::Protocol::GetInputDeinterlaceFieldOrderResponse> { static constexpr std::string_view value = "GetInputDeinterlaceFieldOrderResponse"; };
template <> struct SchemaName<ObsWebSocket::Protocol::SetInputDeinterlaceFieldOrderRequest> { static constexpr std::string_view value = "SetInputDeinterlaceFieldOrderRequest"; };
template <> struct SchemaName<ObsWebSocket::Protocol::GetInputPropertiesListPropertyItemsRequest> { static constexpr std::string_view value = "GetInputPropertiesListPropertyItemsRequest"; };
template <> struct SchemaName<ObsWebSocket::Protocol::GetInputPropertiesListPropertyItemsResponse> { static constexpr std::string_view value = "GetInputPropertiesListPropertyItemsResponse"; };
template <> struct SchemaName<ObsWebSocket::Protocol::PressInputPropertiesButtonRequest> { static constexpr std::string_view value = "PressInputPropertiesButtonRequest"; };

} // namespace rfl

namespace ObsWebSocket::Protocol {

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

using GetInputListProc = rfl::rpc::Procedure<"GetInputList", GetInputListRequest, GetInputListResponse>;
template <>
struct RequestContract<GetInputListProc> {
	static constexpr RequestContractMeta meta{
		.description = "Gets an array of all inputs in OBS.",
		.category = "inputs",
		.complexity = 2,
		.initialVersion = "5.0.0",
		.rpcVersion = -1,
	};
};

using GetInputKindListProc = rfl::rpc::Procedure<"GetInputKindList", GetInputKindListRequest, GetInputKindListResponse>;
template <>
struct RequestContract<GetInputKindListProc> {
	static constexpr RequestContractMeta meta{
		.description = "Gets an array of all available input kinds in OBS.",
		.category = "inputs",
		.complexity = 2,
		.initialVersion = "5.0.0",
		.rpcVersion = -1,
	};
};

using GetSpecialInputsProc = rfl::rpc::Procedure<"GetSpecialInputs", EmptyPayload, GetSpecialInputsResponse>;
template <>
struct RequestContract<GetSpecialInputsProc> {
	static constexpr RequestContractMeta meta{
		.description = "Gets the names of all special inputs.",
		.category = "inputs",
		.complexity = 2,
		.initialVersion = "5.0.0",
		.rpcVersion = -1,
	};
};

using CreateInputProc = rfl::rpc::Procedure<"CreateInput", CreateInputRequest, CreateInputResponse>;
template <>
struct RequestContract<CreateInputProc> {
	static constexpr RequestContractMeta meta{
		.description = "Creates a new input, adding it as a scene item to the specified scene.",
		.category = "inputs",
		.complexity = 3,
		.initialVersion = "5.0.0",
		.rpcVersion = -1,
	};
};

using RemoveInputProc = rfl::rpc::Procedure<"RemoveInput", RemoveInputRequest, EmptyPayload>;
template <>
struct RequestContract<RemoveInputProc> {
	static constexpr RequestContractMeta meta{
		.description = "Removes an existing input.\n\nNote: Will immediately remove all associated scene items.",
		.category = "inputs",
		.complexity = 2,
		.initialVersion = "5.0.0",
		.rpcVersion = -1,
	};
};

using SetInputNameProc = rfl::rpc::Procedure<"SetInputName", SetInputNameRequest, EmptyPayload>;
template <>
struct RequestContract<SetInputNameProc> {
	static constexpr RequestContractMeta meta{
		.description = "Sets the name of an input (rename).",
		.category = "inputs",
		.complexity = 2,
		.initialVersion = "5.0.0",
		.rpcVersion = -1,
	};
};

using GetInputDefaultSettingsProc = rfl::rpc::Procedure<"GetInputDefaultSettings", GetInputDefaultSettingsRequest, GetInputDefaultSettingsResponse>;
template <>
struct RequestContract<GetInputDefaultSettingsProc> {
	static constexpr RequestContractMeta meta{
		.description = "Gets the default settings for an input kind.",
		.category = "inputs",
		.complexity = 3,
		.initialVersion = "5.0.0",
		.rpcVersion = -1,
	};
};

using GetInputSettingsProc = rfl::rpc::Procedure<"GetInputSettings", GetInputSettingsRequest, GetInputSettingsResponse>;
template <>
struct RequestContract<GetInputSettingsProc> {
	static constexpr RequestContractMeta meta{
		.description = "Gets the settings of an input.\n\nNote: Does not include defaults. To create the entire settings object, overlay `inputSettings` over the `defaultInputSettings` provided by `GetInputDefaultSettings`.",
		.category = "inputs",
		.complexity = 3,
		.initialVersion = "5.0.0",
		.rpcVersion = -1,
	};
};

using SetInputSettingsProc = rfl::rpc::Procedure<"SetInputSettings", SetInputSettingsRequest, EmptyPayload>;
template <>
struct RequestContract<SetInputSettingsProc> {
	static constexpr RequestContractMeta meta{
		.description = "Sets the settings of an input.",
		.category = "inputs",
		.complexity = 3,
		.initialVersion = "5.0.0",
		.rpcVersion = -1,
	};
};

using GetInputMuteProc = rfl::rpc::Procedure<"GetInputMute", GetInputMuteRequest, GetInputMuteResponse>;
template <>
struct RequestContract<GetInputMuteProc> {
	static constexpr RequestContractMeta meta{
		.description = "Gets the audio mute state of an input.",
		.category = "inputs",
		.complexity = 2,
		.initialVersion = "5.0.0",
		.rpcVersion = -1,
	};
};

using SetInputMuteProc = rfl::rpc::Procedure<"SetInputMute", SetInputMuteRequest, EmptyPayload>;
template <>
struct RequestContract<SetInputMuteProc> {
	static constexpr RequestContractMeta meta{
		.description = "Sets the audio mute state of an input.",
		.category = "inputs",
		.complexity = 2,
		.initialVersion = "5.0.0",
		.rpcVersion = -1,
	};
};

using ToggleInputMuteProc = rfl::rpc::Procedure<"ToggleInputMute", ToggleInputMuteRequest, ToggleInputMuteResponse>;
template <>
struct RequestContract<ToggleInputMuteProc> {
	static constexpr RequestContractMeta meta{
		.description = "Toggles the audio mute state of an input.",
		.category = "inputs",
		.complexity = 2,
		.initialVersion = "5.0.0",
		.rpcVersion = -1,
	};
};

using GetInputVolumeProc = rfl::rpc::Procedure<"GetInputVolume", GetInputVolumeRequest, GetInputVolumeResponse>;
template <>
struct RequestContract<GetInputVolumeProc> {
	static constexpr RequestContractMeta meta{
		.description = "Gets the current volume setting of an input.",
		.category = "inputs",
		.complexity = 3,
		.initialVersion = "5.0.0",
		.rpcVersion = -1,
	};
};

using SetInputVolumeProc = rfl::rpc::Procedure<"SetInputVolume", SetInputVolumeRequest, EmptyPayload>;
template <>
struct RequestContract<SetInputVolumeProc> {
	static constexpr RequestContractMeta meta{
		.description = "Sets the volume setting of an input.",
		.category = "inputs",
		.complexity = 3,
		.initialVersion = "5.0.0",
		.rpcVersion = -1,
	};
};

using GetInputAudioBalanceProc = rfl::rpc::Procedure<"GetInputAudioBalance", GetInputAudioBalanceRequest, GetInputAudioBalanceResponse>;
template <>
struct RequestContract<GetInputAudioBalanceProc> {
	static constexpr RequestContractMeta meta{
		.description = "Gets the audio balance of an input.",
		.category = "inputs",
		.complexity = 2,
		.initialVersion = "5.0.0",
		.rpcVersion = -1,
	};
};

using SetInputAudioBalanceProc = rfl::rpc::Procedure<"SetInputAudioBalance", SetInputAudioBalanceRequest, EmptyPayload>;
template <>
struct RequestContract<SetInputAudioBalanceProc> {
	static constexpr RequestContractMeta meta{
		.description = "Sets the audio balance of an input.",
		.category = "inputs",
		.complexity = 2,
		.initialVersion = "5.0.0",
		.rpcVersion = -1,
	};
};

using GetInputAudioSyncOffsetProc = rfl::rpc::Procedure<"GetInputAudioSyncOffset", GetInputAudioSyncOffsetRequest, GetInputAudioSyncOffsetResponse>;
template <>
struct RequestContract<GetInputAudioSyncOffsetProc> {
	static constexpr RequestContractMeta meta{
		.description = "Gets the audio sync offset of an input.\n\nNote: The audio sync offset can be negative too!",
		.category = "inputs",
		.complexity = 3,
		.initialVersion = "5.0.0",
		.rpcVersion = -1,
	};
};

using SetInputAudioSyncOffsetProc = rfl::rpc::Procedure<"SetInputAudioSyncOffset", SetInputAudioSyncOffsetRequest, EmptyPayload>;
template <>
struct RequestContract<SetInputAudioSyncOffsetProc> {
	static constexpr RequestContractMeta meta{
		.description = "Sets the audio sync offset of an input.",
		.category = "inputs",
		.complexity = 3,
		.initialVersion = "5.0.0",
		.rpcVersion = -1,
	};
};

using GetInputAudioMonitorTypeProc = rfl::rpc::Procedure<"GetInputAudioMonitorType", GetInputAudioMonitorTypeRequest, GetInputAudioMonitorTypeResponse>;
template <>
struct RequestContract<GetInputAudioMonitorTypeProc> {
	static constexpr RequestContractMeta meta{
		.description = "Gets the audio monitor type of an input.\n\nThe available audio monitor types are:\n\n- `OBS_MONITORING_TYPE_NONE`\n- `OBS_MONITORING_TYPE_MONITOR_ONLY`\n- `OBS_MONITORING_TYPE_MONITOR_AND_OUTPUT`",
		.category = "inputs",
		.complexity = 2,
		.initialVersion = "5.0.0",
		.rpcVersion = -1,
	};
};

using SetInputAudioMonitorTypeProc = rfl::rpc::Procedure<"SetInputAudioMonitorType", SetInputAudioMonitorTypeRequest, EmptyPayload>;
template <>
struct RequestContract<SetInputAudioMonitorTypeProc> {
	static constexpr RequestContractMeta meta{
		.description = "Sets the audio monitor type of an input.",
		.category = "inputs",
		.complexity = 2,
		.initialVersion = "5.0.0",
		.rpcVersion = -1,
	};
};

using GetInputAudioTracksProc = rfl::rpc::Procedure<"GetInputAudioTracks", GetInputAudioTracksRequest, GetInputAudioTracksResponse>;
template <>
struct RequestContract<GetInputAudioTracksProc> {
	static constexpr RequestContractMeta meta{
		.description = "Gets the enable state of all audio tracks of an input.",
		.category = "inputs",
		.complexity = 2,
		.initialVersion = "5.0.0",
		.rpcVersion = -1,
	};
};

using SetInputAudioTracksProc = rfl::rpc::Procedure<"SetInputAudioTracks", SetInputAudioTracksRequest, EmptyPayload>;
template <>
struct RequestContract<SetInputAudioTracksProc> {
	static constexpr RequestContractMeta meta{
		.description = "Sets the enable state of audio tracks of an input.",
		.category = "inputs",
		.complexity = 2,
		.initialVersion = "5.0.0",
		.rpcVersion = -1,
	};
};

using GetInputDeinterlaceModeProc = rfl::rpc::Procedure<"GetInputDeinterlaceMode", GetInputDeinterlaceModeRequest, GetInputDeinterlaceModeResponse>;
template <>
struct RequestContract<GetInputDeinterlaceModeProc> {
	static constexpr RequestContractMeta meta{
		.description = "Gets the deinterlace mode of an input.\n\nDeinterlace Modes:\n\n- `OBS_DEINTERLACE_MODE_DISABLE`\n- `OBS_DEINTERLACE_MODE_DISCARD`\n- `OBS_DEINTERLACE_MODE_RETRO`\n- `OBS_DEINTERLACE_MODE_BLEND`\n- `OBS_DEINTERLACE_MODE_BLEND_2X`\n- `OBS_DEINTERLACE_MODE_LINEAR`\n- `OBS_DEINTERLACE_MODE_LINEAR_2X`\n- `OBS_DEINTERLACE_MODE_YADIF`\n- `OBS_DEINTERLACE_MODE_YADIF_2X`\n\nNote: Deinterlacing functionality is restricted to async inputs only.",
		.category = "inputs",
		.complexity = 2,
		.initialVersion = "5.6.0",
		.rpcVersion = -1,
	};
};

using SetInputDeinterlaceModeProc = rfl::rpc::Procedure<"SetInputDeinterlaceMode", SetInputDeinterlaceModeRequest, EmptyPayload>;
template <>
struct RequestContract<SetInputDeinterlaceModeProc> {
	static constexpr RequestContractMeta meta{
		.description = "Sets the deinterlace mode of an input.\n\nNote: Deinterlacing functionality is restricted to async inputs only.",
		.category = "inputs",
		.complexity = 2,
		.initialVersion = "5.6.0",
		.rpcVersion = -1,
	};
};

using GetInputDeinterlaceFieldOrderProc = rfl::rpc::Procedure<"GetInputDeinterlaceFieldOrder", GetInputDeinterlaceFieldOrderRequest, GetInputDeinterlaceFieldOrderResponse>;
template <>
struct RequestContract<GetInputDeinterlaceFieldOrderProc> {
	static constexpr RequestContractMeta meta{
		.description = "Gets the deinterlace field order of an input.\n\nDeinterlace Field Orders:\n\n- `OBS_DEINTERLACE_FIELD_ORDER_TOP`\n- `OBS_DEINTERLACE_FIELD_ORDER_BOTTOM`\n\nNote: Deinterlacing functionality is restricted to async inputs only.",
		.category = "inputs",
		.complexity = 2,
		.initialVersion = "5.6.0",
		.rpcVersion = -1,
	};
};

using SetInputDeinterlaceFieldOrderProc = rfl::rpc::Procedure<"SetInputDeinterlaceFieldOrder", SetInputDeinterlaceFieldOrderRequest, EmptyPayload>;
template <>
struct RequestContract<SetInputDeinterlaceFieldOrderProc> {
	static constexpr RequestContractMeta meta{
		.description = "Sets the deinterlace field order of an input.\n\nNote: Deinterlacing functionality is restricted to async inputs only.",
		.category = "inputs",
		.complexity = 2,
		.initialVersion = "5.6.0",
		.rpcVersion = -1,
	};
};

using GetInputPropertiesListPropertyItemsProc = rfl::rpc::Procedure<"GetInputPropertiesListPropertyItems", GetInputPropertiesListPropertyItemsRequest, GetInputPropertiesListPropertyItemsResponse>;
template <>
struct RequestContract<GetInputPropertiesListPropertyItemsProc> {
	static constexpr RequestContractMeta meta{
		.description = "Gets the items of a list property from an input's properties.\n\nNote: Use this in cases where an input provides a dynamic, selectable list of items. For example, display capture, where it provides a list of available displays.",
		.category = "inputs",
		.complexity = 4,
		.initialVersion = "5.0.0",
		.rpcVersion = -1,
	};
};

using PressInputPropertiesButtonProc = rfl::rpc::Procedure<"PressInputPropertiesButton", PressInputPropertiesButtonRequest, EmptyPayload>;
template <>
struct RequestContract<PressInputPropertiesButtonProc> {
	static constexpr RequestContractMeta meta{
		.description = "Presses a button in the properties of an input.\n\nSome known `propertyName` values are:\n\n- `refreshnocache` - Browser source reload button\n\nNote: Use this in cases where there is a button in the properties of an input that cannot be accessed in any other way. For example, browser sources, where there is a refresh button.",
		.category = "inputs",
		.complexity = 4,
		.initialVersion = "5.0.0",
		.rpcVersion = -1,
	};
};

using InputsRequestProcedures = rfl::rpc::Group<
	GetInputListProc,
	GetInputKindListProc,
	GetSpecialInputsProc,
	CreateInputProc,
	RemoveInputProc,
	SetInputNameProc,
	GetInputDefaultSettingsProc,
	GetInputSettingsProc,
	SetInputSettingsProc,
	GetInputMuteProc,
	SetInputMuteProc,
	ToggleInputMuteProc,
	GetInputVolumeProc,
	SetInputVolumeProc,
	GetInputAudioBalanceProc,
	SetInputAudioBalanceProc,
	GetInputAudioSyncOffsetProc,
	SetInputAudioSyncOffsetProc,
	GetInputAudioMonitorTypeProc,
	SetInputAudioMonitorTypeProc,
	GetInputAudioTracksProc,
	SetInputAudioTracksProc,
	GetInputDeinterlaceModeProc,
	SetInputDeinterlaceModeProc,
	GetInputDeinterlaceFieldOrderProc,
	SetInputDeinterlaceFieldOrderProc,
	GetInputPropertiesListPropertyItemsProc,
	PressInputPropertiesButtonProc
>;

} // namespace ObsWebSocket::Protocol
