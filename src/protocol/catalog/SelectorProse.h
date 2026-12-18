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

#include "../types/Selectors.h"
#include "CatalogMeta.h"

namespace ObsWebSocket::Protocol {

// ============================================================================
// Exporter-only shared selector prose and schema names inherited by direct
// selector aliases and `rfl::Flatten<*Selector>` composite requests.
// ============================================================================

consteval auto DescribeFields(DocFor<InputSelector>)
{
	return rfl::doc({
		{.name = "canvasUuid", .description = "UUID of the canvas the input is in, if using the inputName field"},
		{.name = "inputName", .description = "Name of the input"},
		{.name = "inputUuid", .description = "UUID of the input"},
	});
}

consteval auto DescribeFields(DocFor<SceneSelector>)
{
	return rfl::doc({
		{.name = "canvasUuid", .description = "UUID of the canvas the scene is in, if using the sceneName field"},
		{.name = "sceneName", .description = "Name of the scene"},
		{.name = "sceneUuid", .description = "UUID of the scene"},
	});
}

consteval auto DescribeFields(DocFor<SceneItemSelector>)
{
	return rfl::doc({
		{.name = "canvasUuid", .description = "UUID of the canvas the scene is in, if using the sceneName field"},
		{.name = "sceneName", .description = "Name of the scene the item is in"},
		{.name = "sceneUuid", .description = "UUID of the scene the item is in"},
		{.name = "sceneItemId", .description = "Numeric ID of the scene item"},
	});
}

consteval auto DescribeFields(DocFor<SourceSelector>)
{
	return rfl::doc({
		{.name = "canvasUuid", .description = "UUID of the canvas the source is in, if using the sourceName field"},
		{.name = "sourceName", .description = "Name of the source"},
		{.name = "sourceUuid", .description = "UUID of the source"},
	});
}

consteval auto DescribeFields(DocFor<SourceFilterSelector>)
{
	return rfl::doc({
		{.name = "canvasUuid", .description = "UUID of the canvas the source is in, if using the sourceName field"},
		{.name = "sourceName", .description = "Name of the source the filter is on"},
		{.name = "sourceUuid", .description = "UUID of the source the filter is on"},
		{.name = "filterName", .description = "Name of the filter"},
	});
}

consteval auto DescribeFields(DocFor<OutputSelector>)
{
	return rfl::doc({
		{.name = "outputName", .description = "Output name"},
	});
}

consteval auto DescribeFields(DocFor<ProfileSelector>)
{
	return rfl::doc({
		{.name = "profileName", .description = "Name of the profile"},
	});
}

consteval auto DescribeFields(DocFor<SceneCollectionSelector>)
{
	return rfl::doc({
		{.name = "sceneCollectionName", .description = "Name of the scene collection"},
	});
}

// Runtime `AcquireInput` honors optional `canvasUuid` on name lookups (matching
// upstream OBS), while `docs/generated/protocol.json` omits it on input requests.
template <>
struct FieldCatalogExtras<InputSelector> {
	static constexpr std::array<FieldCatalogExtra, 1> entries = {{
		{.wireName = "canvasUuid", .hiddenFromCatalog = true},
	}};
};

} // namespace ObsWebSocket::Protocol
