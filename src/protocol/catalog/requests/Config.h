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

#include "../../procedures/Config.h"
#include "../CatalogMeta.h"
#include "../SelectorProse.h"

namespace ObsWebSocket::Protocol {

consteval auto DescribeFields(DocFor<GetPersistentDataRequest>)
{
	return rfl::doc({
		{.name = "realm", .description = "The data realm to select. `OBS_WEBSOCKET_DATA_REALM_GLOBAL` or `OBS_WEBSOCKET_DATA_REALM_PROFILE`"},
		{.name = "slotName", .description = "The name of the slot to retrieve data from"},
	});
}

consteval auto DescribeFields(DocFor<GetPersistentDataResponse>)
{
	return rfl::doc({
		{.name = "slotValue", .description = "Value associated with the slot. `null` if not set"},
	});
}

consteval auto DescribeFields(DocFor<SetPersistentDataRequest>)
{
	return rfl::doc({
		{.name = "realm", .description = "The data realm to select. `OBS_WEBSOCKET_DATA_REALM_GLOBAL` or `OBS_WEBSOCKET_DATA_REALM_PROFILE`"},
		{.name = "slotName", .description = "The name of the slot to retrieve data from"},
		{.name = "slotValue", .description = "The value to apply to the slot"},
	});
}

consteval auto DescribeFields(DocFor<GetSceneCollectionListResponse>)
{
	return rfl::doc({
		{.name = "currentSceneCollectionName", .description = "The name of the current scene collection"},
		{.name = "sceneCollections", .description = "Array of all available scene collections"},
	});
}

consteval auto DescribeFields(DocFor<GetProfileListResponse>)
{
	return rfl::doc({
		{.name = "currentProfileName", .description = "The name of the current profile"},
		{.name = "profiles", .description = "Array of all available profiles"},
	});
}

consteval auto DescribeFields(DocFor<GetProfileParameterRequest>)
{
	return rfl::doc({
		{.name = "parameterCategory", .description = "Category of the parameter to get"},
		{.name = "parameterName", .description = "Name of the parameter to get"},
	});
}

consteval auto DescribeFields(DocFor<GetProfileParameterResponse>)
{
	return rfl::doc({
		{.name = "parameterValue", .description = "Value associated with the parameter. `null` if not set and no default"},
		{.name = "defaultParameterValue", .description = "Default value associated with the parameter. `null` if no default"},
	});
}

consteval auto DescribeFields(DocFor<SetProfileParameterRequest>)
{
	return rfl::doc({
		{.name = "parameterCategory", .description = "Category of the parameter to set"},
		{.name = "parameterName", .description = "Name of the parameter to set"},
		{.name = "parameterValue", .description = "Value of the parameter to set. Use `null` to delete"},
	});
}

consteval auto DescribeFields(DocFor<GetVideoSettingsResponse>)
{
	return rfl::doc({
		{.name = "fpsNumerator", .description = "Numerator of the fractional FPS value"},
		{.name = "fpsDenominator", .description = "Denominator of the fractional FPS value"},
		{.name = "baseWidth", .description = "Width of the base (canvas) resolution in pixels"},
		{.name = "baseHeight", .description = "Height of the base (canvas) resolution in pixels"},
		{.name = "outputWidth", .description = "Width of the output resolution in pixels"},
		{.name = "outputHeight", .description = "Height of the output resolution in pixels"},
	});
}

consteval auto DescribeFields(DocFor<SetVideoSettingsRequest>)
{
	return rfl::doc({
		{.name = "fpsNumerator", .description = "Numerator of the fractional FPS value"},
		{.name = "fpsDenominator", .description = "Denominator of the fractional FPS value"},
		{.name = "baseWidth", .description = "Width of the base (canvas) resolution in pixels"},
		{.name = "baseHeight", .description = "Height of the base (canvas) resolution in pixels"},
		{.name = "outputWidth", .description = "Width of the output resolution in pixels"},
		{.name = "outputHeight", .description = "Height of the output resolution in pixels"},
	});
}

consteval auto DescribeFields(DocFor<GetStreamServiceSettingsResponse>)
{
	return rfl::doc({
		{.name = "streamServiceType", .description = "Stream service type, like `rtmp_custom` or `rtmp_common`"},
		{.name = "streamServiceSettings", .description = "Stream service settings"},
	});
}

consteval auto DescribeFields(DocFor<SetStreamServiceSettingsRequest>)
{
	return rfl::doc({
		{.name = "streamServiceType", .description = "Type of stream service to apply. Example: `rtmp_common` or `rtmp_custom`"},
		{.name = "streamServiceSettings", .description = "Settings to apply to the service"},
	});
}

consteval auto DescribeFields(DocFor<GetRecordDirectoryResponse>)
{
	return rfl::doc({
		{.name = "recordDirectory", .description = "Output directory"},
	});
}

consteval auto DescribeFields(DocFor<SetRecordDirectoryRequest>)
{
	return rfl::doc({
		{.name = "recordDirectory", .description = "Output directory"},
	});
}

template <>
struct RequestFieldDocOverrides<SetCurrentSceneCollectionProc> {
	static constexpr std::array<rfl::FieldDoc, 1> fields = {{
		{.name = "sceneCollectionName", .description = "Name of the scene collection to switch to"},
	}};
};

template <>
struct RequestFieldDocOverrides<CreateSceneCollectionProc> {
	static constexpr std::array<rfl::FieldDoc, 1> fields = {{
		{.name = "sceneCollectionName", .description = "Name for the new scene collection"},
	}};
};

template <>
struct RequestFieldDocOverrides<SetCurrentProfileProc> {
	static constexpr std::array<rfl::FieldDoc, 1> fields = {{
		{.name = "profileName", .description = "Name of the profile to switch to"},
	}};
};

template <>
struct RequestFieldDocOverrides<CreateProfileProc> {
	static constexpr std::array<rfl::FieldDoc, 1> fields = {{
		{.name = "profileName", .description = "Name for the new profile"},
	}};
};

template <>
struct RequestFieldDocOverrides<RemoveProfileProc> {
	static constexpr std::array<rfl::FieldDoc, 1> fields = {{
		{.name = "profileName", .description = "Name of the profile to remove"},
	}};
};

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

consteval ContractDoc Describe(DocFor<GetPersistentDataProc>)
{
	return {.description = "Gets the value of a \"slot\" from the selected persistent data realm.",
		.category = "config", .complexity = 2};
}

consteval ContractDoc Describe(DocFor<SetPersistentDataProc>)
{
	return {.description = "Sets the value of a \"slot\" from the selected persistent data realm.",
		.category = "config", .complexity = 2};
}

consteval ContractDoc Describe(DocFor<GetSceneCollectionListProc>)
{
	return {.description = "Gets an array of all scene collections",
		.category = "config"};
}

consteval ContractDoc Describe(DocFor<SetCurrentSceneCollectionProc>)
{
	return {.description = "Switches to a scene collection.\n\nNote: This will block until the collection has finished changing.",
		.category = "config"};
}

consteval ContractDoc Describe(DocFor<CreateSceneCollectionProc>)
{
	return {.description = "Creates a new scene collection, switching to it in the process.\n\nNote: This will block until the collection has finished changing.",
		.category = "config"};
}

consteval ContractDoc Describe(DocFor<GetProfileListProc>)
{
	return {.description = "Gets an array of all profiles",
		.category = "config"};
}

consteval ContractDoc Describe(DocFor<SetCurrentProfileProc>)
{
	return {.description = "Switches to a profile.",
		.category = "config"};
}

consteval ContractDoc Describe(DocFor<CreateProfileProc>)
{
	return {.description = "Creates a new profile, switching to it in the process",
		.category = "config"};
}

consteval ContractDoc Describe(DocFor<RemoveProfileProc>)
{
	return {.description = "Removes a profile. If the current profile is chosen, it will change to a different profile first.",
		.category = "config"};
}

consteval ContractDoc Describe(DocFor<GetProfileParameterProc>)
{
	return {.description = "Gets a parameter from the current profile's configuration.",
		.category = "config", .complexity = 4};
}

consteval ContractDoc Describe(DocFor<SetProfileParameterProc>)
{
	return {.description = "Sets the value of a parameter in the current profile's configuration.",
		.category = "config", .complexity = 4};
}

consteval ContractDoc Describe(DocFor<GetVideoSettingsProc>)
{
	return {.description = "Gets the current video settings.\n\nNote: To get the true FPS value, divide the FPS numerator by the FPS denominator. Example: `60000/1001`",
		.category = "config", .complexity = 2};
}

consteval ContractDoc Describe(DocFor<SetVideoSettingsProc>)
{
	return {.description = "Sets the current video settings.\n\nNote: Fields must be specified in pairs. For example, you cannot set only `baseWidth` without needing to specify `baseHeight`.",
		.category = "config", .complexity = 2};
}

consteval ContractDoc Describe(DocFor<GetStreamServiceSettingsProc>)
{
	return {.description = "Gets the current stream service settings (stream destination).",
		.category = "config", .complexity = 4};
}

consteval ContractDoc Describe(DocFor<SetStreamServiceSettingsProc>)
{
	return {.description = "Sets the current stream service settings (stream destination).\n\nNote: Simple RTMP settings can be set with type `rtmp_custom` and the settings fields `server` and `key`.",
		.category = "config", .complexity = 4};
}

consteval ContractDoc Describe(DocFor<GetRecordDirectoryProc>)
{
	return {.description = "Gets the current directory that the record output is set to.",
		.category = "config", .complexity = 2};
}

consteval ContractDoc Describe(DocFor<SetRecordDirectoryProc>)
{
	return {.description = "Sets the current directory that the record output writes files to.",
		.category = "config", .complexity = 2, .initialVersion = "5.3.0"};
}

} // namespace ObsWebSocket::Protocol
