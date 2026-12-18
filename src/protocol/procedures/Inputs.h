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

#include <rfl/rpc/Types.hpp>

#include "../requests/Inputs.h"
#include "../types/EmptyPayload.h"

namespace ObsWebSocket::Protocol {

using GetInputListProc = rfl::rpc::Procedure<"GetInputList", GetInputListRequest, GetInputListResponse>;
using GetInputKindListProc = rfl::rpc::Procedure<"GetInputKindList", GetInputKindListRequest, GetInputKindListResponse>;
using GetSpecialInputsProc = rfl::rpc::Procedure<"GetSpecialInputs", EmptyPayload, GetSpecialInputsResponse>;
using CreateInputProc = rfl::rpc::Procedure<"CreateInput", CreateInputRequest, CreateInputResponse>;
using RemoveInputProc = rfl::rpc::Procedure<"RemoveInput", RemoveInputRequest, EmptyPayload>;
using SetInputNameProc = rfl::rpc::Procedure<"SetInputName", SetInputNameRequest, EmptyPayload>;
using GetInputDefaultSettingsProc = rfl::rpc::Procedure<"GetInputDefaultSettings", GetInputDefaultSettingsRequest, GetInputDefaultSettingsResponse>;
using GetInputSettingsProc = rfl::rpc::Procedure<"GetInputSettings", GetInputSettingsRequest, GetInputSettingsResponse>;
using SetInputSettingsProc = rfl::rpc::Procedure<"SetInputSettings", SetInputSettingsRequest, EmptyPayload>;
using GetInputMuteProc = rfl::rpc::Procedure<"GetInputMute", GetInputMuteRequest, GetInputMuteResponse>;
using SetInputMuteProc = rfl::rpc::Procedure<"SetInputMute", SetInputMuteRequest, EmptyPayload>;
using ToggleInputMuteProc = rfl::rpc::Procedure<"ToggleInputMute", ToggleInputMuteRequest, ToggleInputMuteResponse>;
using GetInputVolumeProc = rfl::rpc::Procedure<"GetInputVolume", GetInputVolumeRequest, GetInputVolumeResponse>;
using SetInputVolumeProc = rfl::rpc::Procedure<"SetInputVolume", SetInputVolumeRequest, EmptyPayload>;
using GetInputAudioBalanceProc = rfl::rpc::Procedure<"GetInputAudioBalance", GetInputAudioBalanceRequest, GetInputAudioBalanceResponse>;
using SetInputAudioBalanceProc = rfl::rpc::Procedure<"SetInputAudioBalance", SetInputAudioBalanceRequest, EmptyPayload>;
using GetInputAudioSyncOffsetProc = rfl::rpc::Procedure<"GetInputAudioSyncOffset", GetInputAudioSyncOffsetRequest, GetInputAudioSyncOffsetResponse>;
using SetInputAudioSyncOffsetProc = rfl::rpc::Procedure<"SetInputAudioSyncOffset", SetInputAudioSyncOffsetRequest, EmptyPayload>;
using GetInputAudioMonitorTypeProc = rfl::rpc::Procedure<"GetInputAudioMonitorType", GetInputAudioMonitorTypeRequest, GetInputAudioMonitorTypeResponse>;
using SetInputAudioMonitorTypeProc = rfl::rpc::Procedure<"SetInputAudioMonitorType", SetInputAudioMonitorTypeRequest, EmptyPayload>;
using GetInputAudioTracksProc = rfl::rpc::Procedure<"GetInputAudioTracks", GetInputAudioTracksRequest, GetInputAudioTracksResponse>;
using SetInputAudioTracksProc = rfl::rpc::Procedure<"SetInputAudioTracks", SetInputAudioTracksRequest, EmptyPayload>;
using GetInputDeinterlaceModeProc = rfl::rpc::Procedure<"GetInputDeinterlaceMode", GetInputDeinterlaceModeRequest, GetInputDeinterlaceModeResponse>;
using SetInputDeinterlaceModeProc = rfl::rpc::Procedure<"SetInputDeinterlaceMode", SetInputDeinterlaceModeRequest, EmptyPayload>;
using GetInputDeinterlaceFieldOrderProc = rfl::rpc::Procedure<"GetInputDeinterlaceFieldOrder", GetInputDeinterlaceFieldOrderRequest, GetInputDeinterlaceFieldOrderResponse>;
using SetInputDeinterlaceFieldOrderProc = rfl::rpc::Procedure<"SetInputDeinterlaceFieldOrder", SetInputDeinterlaceFieldOrderRequest, EmptyPayload>;
using GetInputPropertiesListPropertyItemsProc = rfl::rpc::Procedure<"GetInputPropertiesListPropertyItems", GetInputPropertiesListPropertyItemsRequest, GetInputPropertiesListPropertyItemsResponse>;
using PressInputPropertiesButtonProc = rfl::rpc::Procedure<"PressInputPropertiesButton", PressInputPropertiesButtonRequest, EmptyPayload>;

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
