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

#include "../../procedures/Transitions.h"
#include "../CatalogMeta.h"

namespace rfl {

template <>
struct Documentation<ObsWebSocket::Protocol::GetTransitionKindListResponse, ObsWebSocket::Protocol::ObsCatalog> {
	static constexpr std::array<FieldDoc, 1> fields = {{
		{.name = "transitionKinds", .description = "Array of transition kinds"},
	}};
};

template <>
struct Documentation<ObsWebSocket::Protocol::GetSceneTransitionListResponse, ObsWebSocket::Protocol::ObsCatalog> {
	static constexpr std::array<FieldDoc, 4> fields = {{
		{.name = "currentSceneTransitionName", .description = "Name of the current scene transition. Can be null"},
		{.name = "currentSceneTransitionUuid", .description = "UUID of the current scene transition. Can be null"},
		{.name = "currentSceneTransitionKind", .description = "Kind of the current scene transition. Can be null"},
		{.name = "transitions", .description = "Array of transitions"},
	}};
};

template <>
struct Documentation<ObsWebSocket::Protocol::GetCurrentSceneTransitionResponse, ObsWebSocket::Protocol::ObsCatalog> {
	static constexpr std::array<FieldDoc, 7> fields = {{
		{.name = "transitionName", .description = "Name of the transition"},
		{.name = "transitionUuid", .description = "UUID of the transition"},
		{.name = "transitionKind", .description = "Kind of the transition"},
		{.name = "transitionFixed", .description = "Whether the transition uses a fixed (unconfigurable) duration"},
		{.name = "transitionDuration", .description = "Configured transition duration in milliseconds. `null` if transition is fixed"},
		{.name = "transitionConfigurable", .description = "Whether the transition supports being configured"},
		{.name = "transitionSettings", .description = "Object of settings for the transition. `null` if transition is not configurable"},
	}};
};

template <>
struct Documentation<ObsWebSocket::Protocol::SetCurrentSceneTransitionRequest, ObsWebSocket::Protocol::ObsCatalog> {
	static constexpr std::array<FieldDoc, 1> fields = {{
		{.name = "transitionName", .description = "Name of the transition to make active"},
	}};
};

template <>
struct Documentation<ObsWebSocket::Protocol::SetCurrentSceneTransitionDurationRequest, ObsWebSocket::Protocol::ObsCatalog> {
	static constexpr std::array<FieldDoc, 1> fields = {{
		{.name = "transitionDuration", .description = "Duration in milliseconds"},
	}};
};

template <>
struct Documentation<ObsWebSocket::Protocol::SetCurrentSceneTransitionSettingsRequest, ObsWebSocket::Protocol::ObsCatalog> {
	static constexpr std::array<FieldDoc, 2> fields = {{
		{.name = "transitionSettings", .description = "Settings object to apply to the transition. Can be `{}`"},
		{.name = "overlay", .description = "Whether to overlay over the current settings or replace them"},
	}};
};

template <>
struct Documentation<ObsWebSocket::Protocol::GetCurrentSceneTransitionCursorResponse, ObsWebSocket::Protocol::ObsCatalog> {
	static constexpr std::array<FieldDoc, 1> fields = {{
		{.name = "transitionCursor", .description = "Cursor position, between 0.0 and 1.0"},
	}};
};

template <>
struct Documentation<ObsWebSocket::Protocol::SetTBarPositionRequest, ObsWebSocket::Protocol::ObsCatalog> {
	static constexpr std::array<FieldDoc, 2> fields = {{
		{.name = "position", .description = "New position"},
		{.name = "release", .description = "Whether to release the TBar. Only set `false` if you know that you will be sending another position update"},
	}};
};


template <> struct SchemaName<ObsWebSocket::Protocol::GetTransitionKindListResponse> { static constexpr std::string_view value = "GetTransitionKindListResponse"; };
template <> struct SchemaName<ObsWebSocket::Protocol::GetSceneTransitionListResponse> { static constexpr std::string_view value = "GetSceneTransitionListResponse"; };
template <> struct SchemaName<ObsWebSocket::Protocol::GetCurrentSceneTransitionResponse> { static constexpr std::string_view value = "GetCurrentSceneTransitionResponse"; };
template <> struct SchemaName<ObsWebSocket::Protocol::SetCurrentSceneTransitionRequest> { static constexpr std::string_view value = "SetCurrentSceneTransitionRequest"; };
template <> struct SchemaName<ObsWebSocket::Protocol::SetCurrentSceneTransitionDurationRequest> { static constexpr std::string_view value = "SetCurrentSceneTransitionDurationRequest"; };
template <> struct SchemaName<ObsWebSocket::Protocol::SetCurrentSceneTransitionSettingsRequest> { static constexpr std::string_view value = "SetCurrentSceneTransitionSettingsRequest"; };
template <> struct SchemaName<ObsWebSocket::Protocol::GetCurrentSceneTransitionCursorResponse> { static constexpr std::string_view value = "GetCurrentSceneTransitionCursorResponse"; };
template <> struct SchemaName<ObsWebSocket::Protocol::SetTBarPositionRequest> { static constexpr std::string_view value = "SetTBarPositionRequest"; };

} // namespace rfl

namespace ObsWebSocket::Protocol {

template <>
struct FieldCatalogExtras<SetCurrentSceneTransitionSettingsRequest> {
	static constexpr std::array<FieldCatalogExtra, 1> entries = {{
		{.wireName = "overlay", .optionalBehavior = "true"},
	}};
};

template <>
struct FieldCatalogExtras<SetTBarPositionRequest> {
	static constexpr std::array<FieldCatalogExtra, 1> entries = {{
		{.wireName = "release", .optionalBehavior = "`true`"},
	}};
};

template <>
struct RequestContract<GetTransitionKindListProc> {
	static constexpr RequestContractMeta meta{
		.description = "Gets an array of all available transition kinds.\n\nSimilar to `GetInputKindList`",
		.category = "transitions",
		.complexity = 2,
		.initialVersion = "5.0.0",
		.rpcVersion = -1,
	};
};

template <>
struct RequestContract<GetSceneTransitionListProc> {
	static constexpr RequestContractMeta meta{
		.description = "Gets an array of all scene transitions in OBS.",
		.category = "transitions",
		.complexity = 3,
		.initialVersion = "5.0.0",
		.rpcVersion = -1,
	};
};

template <>
struct RequestContract<GetCurrentSceneTransitionProc> {
	static constexpr RequestContractMeta meta{
		.description = "Gets information about the current scene transition.",
		.category = "transitions",
		.complexity = 2,
		.initialVersion = "5.0.0",
		.rpcVersion = -1,
	};
};

template <>
struct RequestContract<SetCurrentSceneTransitionProc> {
	static constexpr RequestContractMeta meta{
		.description = "Sets the current scene transition.\n\nSmall note: While the namespace of scene transitions is generally unique, that uniqueness is not a guarantee as it is with other resources like inputs.",
		.category = "transitions",
		.complexity = 2,
		.initialVersion = "5.0.0",
		.rpcVersion = -1,
	};
};

template <>
struct RequestContract<SetCurrentSceneTransitionDurationProc> {
	static constexpr RequestContractMeta meta{
		.description = "Sets the duration of the current scene transition, if it is not fixed.",
		.category = "transitions",
		.complexity = 2,
		.initialVersion = "5.0.0",
		.rpcVersion = -1,
	};
};

template <>
struct RequestContract<SetCurrentSceneTransitionSettingsProc> {
	static constexpr RequestContractMeta meta{
		.description = "Sets the settings of the current scene transition.",
		.category = "transitions",
		.complexity = 3,
		.initialVersion = "5.0.0",
		.rpcVersion = -1,
	};
};

template <>
struct RequestContract<GetCurrentSceneTransitionCursorProc> {
	static constexpr RequestContractMeta meta{
		.description = "Gets the cursor position of the current scene transition.\n\nNote: `transitionCursor` will return 1.0 when the transition is inactive.",
		.category = "transitions",
		.complexity = 2,
		.initialVersion = "5.0.0",
		.rpcVersion = -1,
	};
};

template <>
struct RequestContract<TriggerStudioModeTransitionProc> {
	static constexpr RequestContractMeta meta{
		.description = "Triggers the current scene transition. Same functionality as the `Transition` button in studio mode.",
		.category = "transitions",
		.complexity = 1,
		.initialVersion = "5.0.0",
		.rpcVersion = -1,
	};
};

template <>
struct RequestContract<SetTBarPositionProc> {
	static constexpr RequestContractMeta meta{
		.description = "Sets the position of the TBar.\n\n**Very important note**: This will be deprecated and replaced in a future version of obs-websocket.",
		.category = "transitions",
		.complexity = 3,
		.initialVersion = "5.0.0",
		.rpcVersion = -1,
	};
};

} // namespace ObsWebSocket::Protocol
