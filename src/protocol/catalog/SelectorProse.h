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
#include <string_view>

#include <rfl/SchemaName.hpp>

#include "../types/Selectors.h"
#include "CatalogMeta.h"

namespace rfl {

// ============================================================================
// Exporter-only shared selector prose and schema names inherited by direct
// selector aliases and `rfl::Flatten<*Selector>` composite requests.
// ============================================================================

template <>
struct Documentation<ObsWebSocket::Protocol::InputSelector, ObsWebSocket::Protocol::ObsCatalog> {
	static constexpr std::array<FieldDoc, 3> fields = {{
		{.name = "canvasUuid", .description = "UUID of the canvas the input is in, if using the inputName field"},
		{.name = "inputName", .description = "Name of the input"},
		{.name = "inputUuid", .description = "UUID of the input"},
	}};
};

template <>
struct Documentation<ObsWebSocket::Protocol::SceneSelector, ObsWebSocket::Protocol::ObsCatalog> {
	static constexpr std::array<FieldDoc, 3> fields = {{
		{.name = "canvasUuid", .description = "UUID of the canvas the scene is in, if using the sceneName field"},
		{.name = "sceneName", .description = "Name of the scene"},
		{.name = "sceneUuid", .description = "UUID of the scene"},
	}};
};

template <>
struct Documentation<ObsWebSocket::Protocol::SceneItemSelector, ObsWebSocket::Protocol::ObsCatalog> {
	static constexpr std::array<FieldDoc, 4> fields = {{
		{.name = "canvasUuid", .description = "UUID of the canvas the scene is in, if using the sceneName field"},
		{.name = "sceneName", .description = "Name of the scene the item is in"},
		{.name = "sceneUuid", .description = "UUID of the scene the item is in"},
		{.name = "sceneItemId", .description = "Numeric ID of the scene item"},
	}};
};

template <>
struct Documentation<ObsWebSocket::Protocol::SourceSelector, ObsWebSocket::Protocol::ObsCatalog> {
	static constexpr std::array<FieldDoc, 3> fields = {{
		{.name = "canvasUuid", .description = "UUID of the canvas the source is in, if using the sourceName field"},
		{.name = "sourceName", .description = "Name of the source"},
		{.name = "sourceUuid", .description = "UUID of the source"},
	}};
};

template <>
struct Documentation<ObsWebSocket::Protocol::SourceFilterSelector, ObsWebSocket::Protocol::ObsCatalog> {
	static constexpr std::array<FieldDoc, 4> fields = {{
		{.name = "canvasUuid", .description = "UUID of the canvas the source is in, if using the sourceName field"},
		{.name = "sourceName", .description = "Name of the source the filter is on"},
		{.name = "sourceUuid", .description = "UUID of the source the filter is on"},
		{.name = "filterName", .description = "Name of the filter"},
	}};
};

template <>
struct Documentation<ObsWebSocket::Protocol::OutputSelector, ObsWebSocket::Protocol::ObsCatalog> {
	static constexpr std::array<FieldDoc, 1> fields = {{
		{.name = "outputName", .description = "Output name"},
	}};
};

template <>
struct Documentation<ObsWebSocket::Protocol::ProfileSelector, ObsWebSocket::Protocol::ObsCatalog> {
	static constexpr std::array<FieldDoc, 1> fields = {{
		{.name = "profileName", .description = "Name of the profile"},
	}};
};

template <>
struct Documentation<ObsWebSocket::Protocol::SceneCollectionSelector, ObsWebSocket::Protocol::ObsCatalog> {
	static constexpr std::array<FieldDoc, 1> fields = {{
		{.name = "sceneCollectionName", .description = "Name of the scene collection"},
	}};
};

template <> struct SchemaName<ObsWebSocket::Protocol::InputSelector> { static constexpr std::string_view value = "InputSelector"; };
template <> struct SchemaName<ObsWebSocket::Protocol::SceneSelector> { static constexpr std::string_view value = "SceneSelector"; };
template <> struct SchemaName<ObsWebSocket::Protocol::SceneItemSelector> { static constexpr std::string_view value = "SceneItemSelector"; };
template <> struct SchemaName<ObsWebSocket::Protocol::SourceSelector> { static constexpr std::string_view value = "SourceSelector"; };
template <> struct SchemaName<ObsWebSocket::Protocol::SourceFilterSelector> { static constexpr std::string_view value = "SourceFilterSelector"; };
template <> struct SchemaName<ObsWebSocket::Protocol::OutputSelector> { static constexpr std::string_view value = "OutputSelector"; };
template <> struct SchemaName<ObsWebSocket::Protocol::ProfileSelector> { static constexpr std::string_view value = "ProfileSelector"; };
template <> struct SchemaName<ObsWebSocket::Protocol::SceneCollectionSelector> { static constexpr std::string_view value = "SceneCollectionSelector"; };

} // namespace rfl

namespace ObsWebSocket::Protocol {

// Runtime `AcquireInput` honors optional `canvasUuid` on name lookups (matching
// upstream OBS), while `docs/generated/protocol.json` omits it on input requests.
template <>
struct FieldCatalogExtras<InputSelector> {
	static constexpr std::array<FieldCatalogExtra, 1> entries = {{
		{.wireName = "canvasUuid", .hiddenFromCatalog = true},
	}};
};

} // namespace ObsWebSocket::Protocol
