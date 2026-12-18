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
#include <rfl/json/Raw.hpp>
#include <rfl/rpc/Types.hpp>

#include "../types/DynamicObject.h"
#include "../types/EmptyPayload.h"
#include "../types/Selectors.h"
#include "../types/Validation.h"

namespace ObsWebSocket::Protocol {

struct GetPersistentDataRequest {
	NonEmptyString realm;
	NonEmptyString slotName;
};

struct GetPersistentDataResponse {
	rfl::json::Raw slotValue = rfl::json::Raw::from_trusted_string("null");
};

struct SetPersistentDataRequest {
	NonEmptyString realm;
	NonEmptyString slotName;
	NonNullRawJson slotValue;
};

struct GetSceneCollectionListResponse {
	std::string currentSceneCollectionName;
	std::vector<std::string> sceneCollections;
};

using SetCurrentSceneCollectionRequest = SceneCollectionSelector;

using CreateSceneCollectionRequest = SceneCollectionSelector;

struct GetProfileListResponse {
	std::string currentProfileName;
	std::vector<std::string> profiles;
};

using SetCurrentProfileRequest = ProfileSelector;

using CreateProfileRequest = ProfileSelector;

using RemoveProfileRequest = ProfileSelector;

struct GetProfileParameterRequest {
	NonEmptyString parameterCategory;
	NonEmptyString parameterName;
};

struct GetProfileParameterResponse {
	rfl::Present<std::optional<std::string>> parameterValue;
	rfl::Present<std::optional<std::string>> defaultParameterValue;
};

struct SetProfileParameterRequest {
	NonEmptyString parameterCategory;
	NonEmptyString parameterName;
	std::optional<std::string> parameterValue;
};

struct GetVideoSettingsResponse {
	uint32_t fpsNumerator = 0;
	uint32_t fpsDenominator = 0;
	uint32_t baseWidth = 0;
	uint32_t baseHeight = 0;
	uint32_t outputWidth = 0;
	uint32_t outputHeight = 0;
};

struct SetVideoSettingsRequest {
	std::optional<VideoFpsComponent> fpsNumerator;
	std::optional<VideoFpsComponent> fpsDenominator;
	std::optional<VideoResolution> baseWidth;
	std::optional<VideoResolution> baseHeight;
	std::optional<VideoResolution> outputWidth;
	std::optional<VideoResolution> outputHeight;
};

struct GetStreamServiceSettingsResponse {
	std::string streamServiceType;
	RawJsonObject streamServiceSettings = MakeEmptyRawJsonObject();
};

struct SetStreamServiceSettingsRequest {
	NonEmptyString streamServiceType;
	NonEmptyRawJsonObject streamServiceSettings;
};

struct GetRecordDirectoryResponse {
	std::string recordDirectory;
};

struct SetRecordDirectoryRequest {
	NonEmptyString recordDirectory;
};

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
