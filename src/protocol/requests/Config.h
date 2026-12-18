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

#include "../types/DynamicObject.h"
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

struct SetCurrentSceneCollectionRequest {
	NonEmptyString sceneCollectionName;
};

struct CreateSceneCollectionRequest {
	NonEmptyString sceneCollectionName;
};

struct GetProfileListResponse {
	std::string currentProfileName;
	std::vector<std::string> profiles;
};

struct SetCurrentProfileRequest {
	NonEmptyString profileName;
};

struct CreateProfileRequest {
	NonEmptyString profileName;
};

struct RemoveProfileRequest {
	NonEmptyString profileName;
};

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

} // namespace ObsWebSocket::Protocol
