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

#include "../requests/Config.h"
#include "../types/EmptyPayload.h"

namespace ObsWebSocket::Protocol {

using GetPersistentDataProc = rfl::rpc::Procedure<"GetPersistentData", GetPersistentDataRequest, GetPersistentDataResponse>;
using SetPersistentDataProc = rfl::rpc::Procedure<"SetPersistentData", SetPersistentDataRequest, EmptyPayload>;
using GetSceneCollectionListProc = rfl::rpc::Procedure<"GetSceneCollectionList", EmptyPayload, GetSceneCollectionListResponse>;
using SetCurrentSceneCollectionProc = rfl::rpc::Procedure<"SetCurrentSceneCollection", SetCurrentSceneCollectionRequest, EmptyPayload>;
using CreateSceneCollectionProc = rfl::rpc::Procedure<"CreateSceneCollection", CreateSceneCollectionRequest, EmptyPayload>;
using GetProfileListProc = rfl::rpc::Procedure<"GetProfileList", EmptyPayload, GetProfileListResponse>;
using SetCurrentProfileProc = rfl::rpc::Procedure<"SetCurrentProfile", SetCurrentProfileRequest, EmptyPayload>;
using CreateProfileProc = rfl::rpc::Procedure<"CreateProfile", CreateProfileRequest, EmptyPayload>;
using RemoveProfileProc = rfl::rpc::Procedure<"RemoveProfile", RemoveProfileRequest, EmptyPayload>;
using GetProfileParameterProc = rfl::rpc::Procedure<"GetProfileParameter", GetProfileParameterRequest, GetProfileParameterResponse>;
using SetProfileParameterProc = rfl::rpc::Procedure<"SetProfileParameter", SetProfileParameterRequest, EmptyPayload>;
using GetVideoSettingsProc = rfl::rpc::Procedure<"GetVideoSettings", EmptyPayload, GetVideoSettingsResponse>;
using SetVideoSettingsProc = rfl::rpc::Procedure<"SetVideoSettings", SetVideoSettingsRequest, EmptyPayload>;
using GetStreamServiceSettingsProc = rfl::rpc::Procedure<"GetStreamServiceSettings", EmptyPayload, GetStreamServiceSettingsResponse>;
using SetStreamServiceSettingsProc = rfl::rpc::Procedure<"SetStreamServiceSettings", SetStreamServiceSettingsRequest, EmptyPayload>;
using GetRecordDirectoryProc = rfl::rpc::Procedure<"GetRecordDirectory", EmptyPayload, GetRecordDirectoryResponse>;
using SetRecordDirectoryProc = rfl::rpc::Procedure<"SetRecordDirectory", SetRecordDirectoryRequest, EmptyPayload>;

using ConfigRequestProcedures = rfl::rpc::Group<
	GetPersistentDataProc,
	SetPersistentDataProc,
	GetSceneCollectionListProc,
	SetCurrentSceneCollectionProc,
	CreateSceneCollectionProc,
	GetProfileListProc,
	SetCurrentProfileProc,
	CreateProfileProc,
	RemoveProfileProc,
	GetProfileParameterProc,
	SetProfileParameterProc,
	GetVideoSettingsProc,
	SetVideoSettingsProc,
	GetStreamServiceSettingsProc,
	SetStreamServiceSettingsProc,
	GetRecordDirectoryProc,
	SetRecordDirectoryProc
>;

} // namespace ObsWebSocket::Protocol
