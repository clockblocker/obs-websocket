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

#include "../../procedures/Config.h"
#include "../CatalogMeta.h"
#include "../CommonProse.h"
#include "../SelectorProse.h"

namespace ObsWebSocket::Protocol {

struct ConfigRequestDocs {
	static constexpr auto entries = []() consteval {
		constexpr auto d = ObsCategoryBuilder("config");
		return rfl::doc_section(
			d.proc<GetPersistentDataProc>(
				{.description = "Gets the value of a \"slot\" from the selected persistent data realm.", .complexity = 2},
				rfl::req_fields({
					{"realm", "The data realm to select. `OBS_WEBSOCKET_DATA_REALM_GLOBAL` or `OBS_WEBSOCKET_DATA_REALM_PROFILE`"},
					{"slotName", "The name of the slot to retrieve data from"},
				}),
				rfl::resp_fields({
					{"slotValue", "Value associated with the slot. `null` if not set"},
				})),
			d.proc<SetPersistentDataProc>(
				{.description = "Sets the value of a \"slot\" from the selected persistent data realm.", .complexity = 2},
				rfl::req_fields({
					{"realm", "The data realm to select. `OBS_WEBSOCKET_DATA_REALM_GLOBAL` or `OBS_WEBSOCKET_DATA_REALM_PROFILE`"},
					{"slotName", "The name of the slot to retrieve data from"},
					{"slotValue", "The value to apply to the slot"},
				})),
			d.proc<GetSceneCollectionListProc>(
				{.description = "Gets an array of all scene collections"},
				rfl::resp_fields({
					{"currentSceneCollectionName", "The name of the current scene collection"},
					{"sceneCollections", "Array of all available scene collections"},
				})),
			d.proc<SetCurrentSceneCollectionProc>(
				{.description = "Switches to a scene collection.\n\nNote: This will block until the collection has finished changing."},
				rfl::req_overrides({
					{"sceneCollectionName", "Name of the scene collection to switch to"},
				})),
			d.proc<CreateSceneCollectionProc>(
				{.description = "Creates a new scene collection, switching to it in the process.\n\nNote: This will block until the collection has finished changing."},
				rfl::req_overrides({
					{"sceneCollectionName", "Name for the new scene collection"},
				})),
			d.proc<GetProfileListProc>(
				{.description = "Gets an array of all profiles"},
				rfl::resp_fields({
					{"currentProfileName", "The name of the current profile"},
					{"profiles", "Array of all available profiles"},
				})),
			d.proc<SetCurrentProfileProc>(
				{.description = "Switches to a profile."},
				rfl::req_overrides({
					{"profileName", "Name of the profile to switch to"},
				})),
			d.proc<CreateProfileProc>(
				{.description = "Creates a new profile, switching to it in the process"},
				rfl::req_overrides({
					{"profileName", "Name for the new profile"},
				})),
			d.proc<RemoveProfileProc>(
				{.description = "Removes a profile. If the current profile is chosen, it will change to a different profile first."},
				rfl::req_overrides({
					{"profileName", "Name of the profile to remove"},
				})),
			d.proc<GetProfileParameterProc>(
				{.description = "Gets a parameter from the current profile's configuration.", .complexity = 4},
				rfl::req_fields({
					{"parameterCategory", "Category of the parameter to get"},
					{"parameterName", "Name of the parameter to get"},
				}),
				rfl::resp_fields({
					{"parameterValue", "Value associated with the parameter. `null` if not set and no default"},
					{"defaultParameterValue", "Default value associated with the parameter. `null` if no default"},
				})),
			d.proc<SetProfileParameterProc>(
				{.description = "Sets the value of a parameter in the current profile's configuration.", .complexity = 4},
				rfl::req_fields({
					{"parameterCategory", "Category of the parameter to set"},
					{"parameterName", "Name of the parameter to set"},
					{"parameterValue", "Value of the parameter to set. Use `null` to delete"},
				}),
				d.req_extras({
					{.wireName = "parameterValue", .forceRequiredInCatalog = true},
				})),
			d.proc<GetVideoSettingsProc>({.description = "Gets the current video settings.\n\nNote: To get the true FPS value, divide the FPS numerator by the FPS denominator. Example: `60000/1001`", .complexity = 2}),
			d.proc<SetVideoSettingsProc>(
				{.description = "Sets the current video settings.\n\nNote: Fields must be specified in pairs. For example, you cannot set only `baseWidth` without needing to specify `baseHeight`.", .complexity = 2},
				rfl::req_fields({
					{"fpsNumerator", "Numerator of the fractional FPS value"},
					{"fpsDenominator", "Denominator of the fractional FPS value"},
					{"baseWidth", "Width of the base (canvas) resolution in pixels"},
					{"baseHeight", "Height of the base (canvas) resolution in pixels"},
					{"outputWidth", "Width of the output resolution in pixels"},
					{"outputHeight", "Height of the output resolution in pixels"},
				}),
				d.req_extras({
					{.wireName = "fpsNumerator", .optionalBehavior = "Not changed"},
					{.wireName = "fpsDenominator", .optionalBehavior = "Not changed"},
					{.wireName = "baseWidth", .optionalBehavior = "Not changed", .hasRestrictionsOverride = true, .restrictionsOverride = ">= 1, <= 4096"},
					{.wireName = "baseHeight", .optionalBehavior = "Not changed", .hasRestrictionsOverride = true, .restrictionsOverride = ">= 1, <= 4096"},
					{.wireName = "outputWidth", .optionalBehavior = "Not changed", .hasRestrictionsOverride = true, .restrictionsOverride = ">= 1, <= 4096"},
					{.wireName = "outputHeight", .optionalBehavior = "Not changed", .hasRestrictionsOverride = true, .restrictionsOverride = ">= 1, <= 4096"},
				})),
			d.proc<GetStreamServiceSettingsProc>(
				{.description = "Gets the current stream service settings (stream destination).", .complexity = 4},
				rfl::resp_fields({
					{"streamServiceType", "Stream service type, like `rtmp_custom` or `rtmp_common`"},
					{"streamServiceSettings", "Stream service settings"},
				})),
			d.proc<SetStreamServiceSettingsProc>(
				{.description = "Sets the current stream service settings (stream destination).\n\nNote: Simple RTMP settings can be set with type `rtmp_custom` and the settings fields `server` and `key`.", .complexity = 4},
				rfl::req_fields({
					{"streamServiceType", "Type of stream service to apply. Example: `rtmp_common` or `rtmp_custom`"},
					{"streamServiceSettings", "Settings to apply to the service"},
				})),
			d.proc<GetRecordDirectoryProc>(
				{.description = "Gets the current directory that the record output is set to.", .complexity = 2},
				rfl::resp_fields({
					{"recordDirectory", "Output directory"},
				})),
			d.proc<SetRecordDirectoryProc>(
				{.description = "Sets the current directory that the record output writes files to.", .complexity = 2, .initialVersion = "5.3.0"},
				rfl::req_fields({
					{"recordDirectory", "Output directory"},
				})));
	}();
};

} // namespace ObsWebSocket::Protocol
