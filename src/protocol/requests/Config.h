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

namespace rfl {

template <>
struct Metadata<ObsWebSocket::Protocol::GetPersistentDataRequest> {
	static constexpr std::array<FieldMeta, 2> fields = {{
		{.name = "realm", .description = "The data realm to select. `OBS_WEBSOCKET_DATA_REALM_GLOBAL` or `OBS_WEBSOCKET_DATA_REALM_PROFILE`"},
		{.name = "slotName", .description = "The name of the slot to retrieve data from"},
	}};
};

template <>
struct Metadata<ObsWebSocket::Protocol::GetPersistentDataResponse> {
	static constexpr std::array<FieldMeta, 1> fields = {{
		{.name = "slotValue", .description = "Value associated with the slot. `null` if not set"},
	}};
};

template <>
struct Metadata<ObsWebSocket::Protocol::SetPersistentDataRequest> {
	static constexpr std::array<FieldMeta, 3> fields = {{
		{.name = "realm", .description = "The data realm to select. `OBS_WEBSOCKET_DATA_REALM_GLOBAL` or `OBS_WEBSOCKET_DATA_REALM_PROFILE`"},
		{.name = "slotName", .description = "The name of the slot to retrieve data from"},
		{.name = "slotValue", .description = "The value to apply to the slot"},
	}};
};

template <>
struct Metadata<ObsWebSocket::Protocol::GetSceneCollectionListResponse> {
	static constexpr std::array<FieldMeta, 2> fields = {{
		{.name = "currentSceneCollectionName", .description = "The name of the current scene collection"},
		{.name = "sceneCollections", .description = "Array of all available scene collections"},
	}};
};

template <>
struct Metadata<ObsWebSocket::Protocol::SetCurrentSceneCollectionRequest> {
	static constexpr std::array<FieldMeta, 1> fields = {{
		{.name = "sceneCollectionName", .description = "Name of the scene collection to switch to"},
	}};
};

template <>
struct Metadata<ObsWebSocket::Protocol::CreateSceneCollectionRequest> {
	static constexpr std::array<FieldMeta, 1> fields = {{
		{.name = "sceneCollectionName", .description = "Name for the new scene collection"},
	}};
};

template <>
struct Metadata<ObsWebSocket::Protocol::GetProfileListResponse> {
	static constexpr std::array<FieldMeta, 2> fields = {{
		{.name = "currentProfileName", .description = "The name of the current profile"},
		{.name = "profiles", .description = "Array of all available profiles"},
	}};
};

template <>
struct Metadata<ObsWebSocket::Protocol::SetCurrentProfileRequest> {
	static constexpr std::array<FieldMeta, 1> fields = {{
		{.name = "profileName", .description = "Name of the profile to switch to"},
	}};
};

template <>
struct Metadata<ObsWebSocket::Protocol::CreateProfileRequest> {
	static constexpr std::array<FieldMeta, 1> fields = {{
		{.name = "profileName", .description = "Name for the new profile"},
	}};
};

template <>
struct Metadata<ObsWebSocket::Protocol::RemoveProfileRequest> {
	static constexpr std::array<FieldMeta, 1> fields = {{
		{.name = "profileName", .description = "Name of the profile to remove"},
	}};
};

template <>
struct Metadata<ObsWebSocket::Protocol::GetProfileParameterRequest> {
	static constexpr std::array<FieldMeta, 2> fields = {{
		{.name = "parameterCategory", .description = "Category of the parameter to get"},
		{.name = "parameterName", .description = "Name of the parameter to get"},
	}};
};

template <>
struct Metadata<ObsWebSocket::Protocol::GetProfileParameterResponse> {
	static constexpr std::array<FieldMeta, 2> fields = {{
		{.name = "parameterValue", .description = "Value associated with the parameter. `null` if not set and no default"},
		{.name = "defaultParameterValue", .description = "Default value associated with the parameter. `null` if no default"},
	}};
};

template <>
struct Metadata<ObsWebSocket::Protocol::SetProfileParameterRequest> {
	static constexpr std::array<FieldMeta, 3> fields = {{
		{.name = "parameterCategory", .description = "Category of the parameter to set"},
		{.name = "parameterName", .description = "Name of the parameter to set"},
		{.name = "parameterValue", .description = "Value of the parameter to set. Use `null` to delete"},
	}};
};

template <>
struct Metadata<ObsWebSocket::Protocol::GetVideoSettingsResponse> {
	static constexpr std::array<FieldMeta, 6> fields = {{
		{.name = "fpsNumerator", .description = "Numerator of the fractional FPS value"},
		{.name = "fpsDenominator", .description = "Denominator of the fractional FPS value"},
		{.name = "baseWidth", .description = "Width of the base (canvas) resolution in pixels"},
		{.name = "baseHeight", .description = "Height of the base (canvas) resolution in pixels"},
		{.name = "outputWidth", .description = "Width of the output resolution in pixels"},
		{.name = "outputHeight", .description = "Height of the output resolution in pixels"},
	}};
};

template <>
struct Metadata<ObsWebSocket::Protocol::SetVideoSettingsRequest> {
	static constexpr std::array<FieldMeta, 6> fields = {{
		{.name = "fpsNumerator", .description = "Numerator of the fractional FPS value"},
		{.name = "fpsDenominator", .description = "Denominator of the fractional FPS value"},
		{.name = "baseWidth", .description = "Width of the base (canvas) resolution in pixels"},
		{.name = "baseHeight", .description = "Height of the base (canvas) resolution in pixels"},
		{.name = "outputWidth", .description = "Width of the output resolution in pixels"},
		{.name = "outputHeight", .description = "Height of the output resolution in pixels"},
	}};
};

template <>
struct Metadata<ObsWebSocket::Protocol::GetStreamServiceSettingsResponse> {
	static constexpr std::array<FieldMeta, 2> fields = {{
		{.name = "streamServiceType", .description = "Stream service type, like `rtmp_custom` or `rtmp_common`"},
		{.name = "streamServiceSettings", .description = "Stream service settings"},
	}};
};

template <>
struct Metadata<ObsWebSocket::Protocol::SetStreamServiceSettingsRequest> {
	static constexpr std::array<FieldMeta, 2> fields = {{
		{.name = "streamServiceType", .description = "Type of stream service to apply. Example: `rtmp_common` or `rtmp_custom`"},
		{.name = "streamServiceSettings", .description = "Settings to apply to the service"},
	}};
};

template <>
struct Metadata<ObsWebSocket::Protocol::GetRecordDirectoryResponse> {
	static constexpr std::array<FieldMeta, 1> fields = {{
		{.name = "recordDirectory", .description = "Output directory"},
	}};
};

template <>
struct Metadata<ObsWebSocket::Protocol::SetRecordDirectoryRequest> {
	static constexpr std::array<FieldMeta, 1> fields = {{
		{.name = "recordDirectory", .description = "Output directory"},
	}};
};

template <> struct SchemaName<ObsWebSocket::Protocol::GetPersistentDataRequest> { static constexpr std::string_view value = "GetPersistentDataRequest"; };
template <> struct SchemaName<ObsWebSocket::Protocol::GetPersistentDataResponse> { static constexpr std::string_view value = "GetPersistentDataResponse"; };
template <> struct SchemaName<ObsWebSocket::Protocol::SetPersistentDataRequest> { static constexpr std::string_view value = "SetPersistentDataRequest"; };
template <> struct SchemaName<ObsWebSocket::Protocol::GetSceneCollectionListResponse> { static constexpr std::string_view value = "GetSceneCollectionListResponse"; };
template <> struct SchemaName<ObsWebSocket::Protocol::SetCurrentSceneCollectionRequest> { static constexpr std::string_view value = "SetCurrentSceneCollectionRequest"; };
template <> struct SchemaName<ObsWebSocket::Protocol::CreateSceneCollectionRequest> { static constexpr std::string_view value = "CreateSceneCollectionRequest"; };
template <> struct SchemaName<ObsWebSocket::Protocol::GetProfileListResponse> { static constexpr std::string_view value = "GetProfileListResponse"; };
template <> struct SchemaName<ObsWebSocket::Protocol::SetCurrentProfileRequest> { static constexpr std::string_view value = "SetCurrentProfileRequest"; };
template <> struct SchemaName<ObsWebSocket::Protocol::CreateProfileRequest> { static constexpr std::string_view value = "CreateProfileRequest"; };
template <> struct SchemaName<ObsWebSocket::Protocol::RemoveProfileRequest> { static constexpr std::string_view value = "RemoveProfileRequest"; };
template <> struct SchemaName<ObsWebSocket::Protocol::GetProfileParameterRequest> { static constexpr std::string_view value = "GetProfileParameterRequest"; };
template <> struct SchemaName<ObsWebSocket::Protocol::GetProfileParameterResponse> { static constexpr std::string_view value = "GetProfileParameterResponse"; };
template <> struct SchemaName<ObsWebSocket::Protocol::SetProfileParameterRequest> { static constexpr std::string_view value = "SetProfileParameterRequest"; };
template <> struct SchemaName<ObsWebSocket::Protocol::GetVideoSettingsResponse> { static constexpr std::string_view value = "GetVideoSettingsResponse"; };
template <> struct SchemaName<ObsWebSocket::Protocol::SetVideoSettingsRequest> { static constexpr std::string_view value = "SetVideoSettingsRequest"; };
template <> struct SchemaName<ObsWebSocket::Protocol::GetStreamServiceSettingsResponse> { static constexpr std::string_view value = "GetStreamServiceSettingsResponse"; };
template <> struct SchemaName<ObsWebSocket::Protocol::SetStreamServiceSettingsRequest> { static constexpr std::string_view value = "SetStreamServiceSettingsRequest"; };
template <> struct SchemaName<ObsWebSocket::Protocol::GetRecordDirectoryResponse> { static constexpr std::string_view value = "GetRecordDirectoryResponse"; };
template <> struct SchemaName<ObsWebSocket::Protocol::SetRecordDirectoryRequest> { static constexpr std::string_view value = "SetRecordDirectoryRequest"; };

} // namespace rfl

namespace ObsWebSocket::Protocol {

template <>
struct FieldCatalogExtras<SetProfileParameterRequest> {
	static constexpr std::array<FieldCatalogExtra, 1> entries = {{
		{.wireName = "parameterValue", .forceRequiredInCatalog = true},
	}};
};

template <>
struct FieldCatalogExtras<SetVideoSettingsRequest> {
	static constexpr std::array<FieldCatalogExtra, 6> entries = {{
		{.wireName = "fpsNumerator", .optionalBehavior = "Not changed"},
		{.wireName = "fpsDenominator", .optionalBehavior = "Not changed"},
		{.wireName = "baseWidth", .optionalBehavior = "Not changed", .hasRestrictionsOverride = true, .restrictionsOverride = ">= 1, <= 4096"},
		{.wireName = "baseHeight", .optionalBehavior = "Not changed", .hasRestrictionsOverride = true, .restrictionsOverride = ">= 1, <= 4096"},
		{.wireName = "outputWidth", .optionalBehavior = "Not changed", .hasRestrictionsOverride = true, .restrictionsOverride = ">= 1, <= 4096"},
		{.wireName = "outputHeight", .optionalBehavior = "Not changed", .hasRestrictionsOverride = true, .restrictionsOverride = ">= 1, <= 4096"},
	}};
};

using GetPersistentDataProc = rfl::rpc::Procedure<"GetPersistentData", GetPersistentDataRequest, GetPersistentDataResponse>;
template <>
struct RequestContract<GetPersistentDataProc> {
	static constexpr RequestContractMeta meta{
		.description = "Gets the value of a \"slot\" from the selected persistent data realm.",
		.category = "config",
		.complexity = 2,
		.initialVersion = "5.0.0",
		.rpcVersion = -1,
	};
};

using SetPersistentDataProc = rfl::rpc::Procedure<"SetPersistentData", SetPersistentDataRequest, EmptyPayload>;
template <>
struct RequestContract<SetPersistentDataProc> {
	static constexpr RequestContractMeta meta{
		.description = "Sets the value of a \"slot\" from the selected persistent data realm.",
		.category = "config",
		.complexity = 2,
		.initialVersion = "5.0.0",
		.rpcVersion = -1,
	};
};

using GetSceneCollectionListProc = rfl::rpc::Procedure<"GetSceneCollectionList", EmptyPayload, GetSceneCollectionListResponse>;
template <>
struct RequestContract<GetSceneCollectionListProc> {
	static constexpr RequestContractMeta meta{
		.description = "Gets an array of all scene collections",
		.category = "config",
		.complexity = 1,
		.initialVersion = "5.0.0",
		.rpcVersion = -1,
	};
};

using SetCurrentSceneCollectionProc = rfl::rpc::Procedure<"SetCurrentSceneCollection", SetCurrentSceneCollectionRequest, EmptyPayload>;
template <>
struct RequestContract<SetCurrentSceneCollectionProc> {
	static constexpr RequestContractMeta meta{
		.description = "Switches to a scene collection.\n\nNote: This will block until the collection has finished changing.",
		.category = "config",
		.complexity = 1,
		.initialVersion = "5.0.0",
		.rpcVersion = -1,
	};
};

using CreateSceneCollectionProc = rfl::rpc::Procedure<"CreateSceneCollection", CreateSceneCollectionRequest, EmptyPayload>;
template <>
struct RequestContract<CreateSceneCollectionProc> {
	static constexpr RequestContractMeta meta{
		.description = "Creates a new scene collection, switching to it in the process.\n\nNote: This will block until the collection has finished changing.",
		.category = "config",
		.complexity = 1,
		.initialVersion = "5.0.0",
		.rpcVersion = -1,
	};
};

using GetProfileListProc = rfl::rpc::Procedure<"GetProfileList", EmptyPayload, GetProfileListResponse>;
template <>
struct RequestContract<GetProfileListProc> {
	static constexpr RequestContractMeta meta{
		.description = "Gets an array of all profiles",
		.category = "config",
		.complexity = 1,
		.initialVersion = "5.0.0",
		.rpcVersion = -1,
	};
};

using SetCurrentProfileProc = rfl::rpc::Procedure<"SetCurrentProfile", SetCurrentProfileRequest, EmptyPayload>;
template <>
struct RequestContract<SetCurrentProfileProc> {
	static constexpr RequestContractMeta meta{
		.description = "Switches to a profile.",
		.category = "config",
		.complexity = 1,
		.initialVersion = "5.0.0",
		.rpcVersion = -1,
	};
};

using CreateProfileProc = rfl::rpc::Procedure<"CreateProfile", CreateProfileRequest, EmptyPayload>;
template <>
struct RequestContract<CreateProfileProc> {
	static constexpr RequestContractMeta meta{
		.description = "Creates a new profile, switching to it in the process",
		.category = "config",
		.complexity = 1,
		.initialVersion = "5.0.0",
		.rpcVersion = -1,
	};
};

using RemoveProfileProc = rfl::rpc::Procedure<"RemoveProfile", RemoveProfileRequest, EmptyPayload>;
template <>
struct RequestContract<RemoveProfileProc> {
	static constexpr RequestContractMeta meta{
		.description = "Removes a profile. If the current profile is chosen, it will change to a different profile first.",
		.category = "config",
		.complexity = 1,
		.initialVersion = "5.0.0",
		.rpcVersion = -1,
	};
};

using GetProfileParameterProc = rfl::rpc::Procedure<"GetProfileParameter", GetProfileParameterRequest, GetProfileParameterResponse>;
template <>
struct RequestContract<GetProfileParameterProc> {
	static constexpr RequestContractMeta meta{
		.description = "Gets a parameter from the current profile's configuration.",
		.category = "config",
		.complexity = 4,
		.initialVersion = "5.0.0",
		.rpcVersion = -1,
	};
};

using SetProfileParameterProc = rfl::rpc::Procedure<"SetProfileParameter", SetProfileParameterRequest, EmptyPayload>;
template <>
struct RequestContract<SetProfileParameterProc> {
	static constexpr RequestContractMeta meta{
		.description = "Sets the value of a parameter in the current profile's configuration.",
		.category = "config",
		.complexity = 4,
		.initialVersion = "5.0.0",
		.rpcVersion = -1,
	};
};

using GetVideoSettingsProc = rfl::rpc::Procedure<"GetVideoSettings", EmptyPayload, GetVideoSettingsResponse>;
template <>
struct RequestContract<GetVideoSettingsProc> {
	static constexpr RequestContractMeta meta{
		.description = "Gets the current video settings.\n\nNote: To get the true FPS value, divide the FPS numerator by the FPS denominator. Example: `60000/1001`",
		.category = "config",
		.complexity = 2,
		.initialVersion = "5.0.0",
		.rpcVersion = -1,
	};
};

using SetVideoSettingsProc = rfl::rpc::Procedure<"SetVideoSettings", SetVideoSettingsRequest, EmptyPayload>;
template <>
struct RequestContract<SetVideoSettingsProc> {
	static constexpr RequestContractMeta meta{
		.description = "Sets the current video settings.\n\nNote: Fields must be specified in pairs. For example, you cannot set only `baseWidth` without needing to specify `baseHeight`.",
		.category = "config",
		.complexity = 2,
		.initialVersion = "5.0.0",
		.rpcVersion = -1,
	};
};

using GetStreamServiceSettingsProc = rfl::rpc::Procedure<"GetStreamServiceSettings", EmptyPayload, GetStreamServiceSettingsResponse>;
template <>
struct RequestContract<GetStreamServiceSettingsProc> {
	static constexpr RequestContractMeta meta{
		.description = "Gets the current stream service settings (stream destination).",
		.category = "config",
		.complexity = 4,
		.initialVersion = "5.0.0",
		.rpcVersion = -1,
	};
};

using SetStreamServiceSettingsProc = rfl::rpc::Procedure<"SetStreamServiceSettings", SetStreamServiceSettingsRequest, EmptyPayload>;
template <>
struct RequestContract<SetStreamServiceSettingsProc> {
	static constexpr RequestContractMeta meta{
		.description = "Sets the current stream service settings (stream destination).\n\nNote: Simple RTMP settings can be set with type `rtmp_custom` and the settings fields `server` and `key`.",
		.category = "config",
		.complexity = 4,
		.initialVersion = "5.0.0",
		.rpcVersion = -1,
	};
};

using GetRecordDirectoryProc = rfl::rpc::Procedure<"GetRecordDirectory", EmptyPayload, GetRecordDirectoryResponse>;
template <>
struct RequestContract<GetRecordDirectoryProc> {
	static constexpr RequestContractMeta meta{
		.description = "Gets the current directory that the record output is set to.",
		.category = "config",
		.complexity = 2,
		.initialVersion = "5.0.0",
		.rpcVersion = -1,
	};
};

using SetRecordDirectoryProc = rfl::rpc::Procedure<"SetRecordDirectory", SetRecordDirectoryRequest, EmptyPayload>;
template <>
struct RequestContract<SetRecordDirectoryProc> {
	static constexpr RequestContractMeta meta{
		.description = "Sets the current directory that the record output writes files to.",
		.category = "config",
		.complexity = 2,
		.initialVersion = "5.3.0",
		.rpcVersion = -1,
	};
};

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
