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

struct GetTransitionKindListResponse {
	std::vector<std::string> transitionKinds;
};

struct GetSceneTransitionListResponse {
	rfl::Present<std::optional<std::string>> currentSceneTransitionName;
	rfl::Present<std::optional<std::string>> currentSceneTransitionUuid;
	rfl::Present<std::optional<std::string>> currentSceneTransitionKind;
	std::vector<SceneTransitionEntry> transitions;
};

struct GetCurrentSceneTransitionResponse {
	std::string transitionName;
	std::string transitionUuid;
	std::string transitionKind;
	bool transitionFixed = false;
	rfl::Present<std::optional<int64_t>> transitionDuration;
	bool transitionConfigurable = false;
	rfl::Present<std::optional<RawJsonObject>> transitionSettings;
};

struct SetCurrentSceneTransitionRequest {
	NonEmptyString transitionName;
};

struct SetCurrentSceneTransitionDurationRequest {
	TransitionDuration transitionDuration;
};

struct SetCurrentSceneTransitionSettingsRequest {
	RawJsonObject transitionSettings;
	std::optional<bool> overlay;
};

struct GetCurrentSceneTransitionCursorResponse {
	float transitionCursor = 0.0f;
};

struct SetTBarPositionRequest {
	NormalizedFloat position;
	std::optional<bool> release;
};

} // namespace ObsWebSocket::Protocol

namespace rfl {

template <>
struct Metadata<ObsWebSocket::Protocol::GetTransitionKindListResponse> {
	static constexpr std::array<FieldMeta, 1> fields = {{
		{.name = "transitionKinds", .description = "Array of transition kinds"},
	}};
};

template <>
struct Metadata<ObsWebSocket::Protocol::GetSceneTransitionListResponse> {
	static constexpr std::array<FieldMeta, 4> fields = {{
		{.name = "currentSceneTransitionName", .description = "Name of the current scene transition. Can be null"},
		{.name = "currentSceneTransitionUuid", .description = "UUID of the current scene transition. Can be null"},
		{.name = "currentSceneTransitionKind", .description = "Kind of the current scene transition. Can be null"},
		{.name = "transitions", .description = "Array of transitions"},
	}};
};

template <>
struct Metadata<ObsWebSocket::Protocol::GetCurrentSceneTransitionResponse> {
	static constexpr std::array<FieldMeta, 7> fields = {{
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
struct Metadata<ObsWebSocket::Protocol::SetCurrentSceneTransitionRequest> {
	static constexpr std::array<FieldMeta, 1> fields = {{
		{.name = "transitionName", .description = "Name of the transition to make active"},
	}};
};

template <>
struct Metadata<ObsWebSocket::Protocol::SetCurrentSceneTransitionDurationRequest> {
	static constexpr std::array<FieldMeta, 1> fields = {{
		{.name = "transitionDuration", .description = "Duration in milliseconds"},
	}};
};

template <>
struct Metadata<ObsWebSocket::Protocol::SetCurrentSceneTransitionSettingsRequest> {
	static constexpr std::array<FieldMeta, 2> fields = {{
		{.name = "transitionSettings", .description = "Settings object to apply to the transition. Can be `{}`"},
		{.name = "overlay", .description = "Whether to overlay over the current settings or replace them"},
	}};
};

template <>
struct Metadata<ObsWebSocket::Protocol::GetCurrentSceneTransitionCursorResponse> {
	static constexpr std::array<FieldMeta, 1> fields = {{
		{.name = "transitionCursor", .description = "Cursor position, between 0.0 and 1.0"},
	}};
};

template <>
struct Metadata<ObsWebSocket::Protocol::SetTBarPositionRequest> {
	static constexpr std::array<FieldMeta, 2> fields = {{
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

using GetTransitionKindListProc = rfl::rpc::Procedure<"GetTransitionKindList", EmptyPayload, GetTransitionKindListResponse>;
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

using GetSceneTransitionListProc = rfl::rpc::Procedure<"GetSceneTransitionList", EmptyPayload, GetSceneTransitionListResponse>;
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

using GetCurrentSceneTransitionProc = rfl::rpc::Procedure<"GetCurrentSceneTransition", EmptyPayload, GetCurrentSceneTransitionResponse>;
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

using SetCurrentSceneTransitionProc = rfl::rpc::Procedure<"SetCurrentSceneTransition", SetCurrentSceneTransitionRequest, EmptyPayload>;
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

using SetCurrentSceneTransitionDurationProc = rfl::rpc::Procedure<"SetCurrentSceneTransitionDuration", SetCurrentSceneTransitionDurationRequest, EmptyPayload>;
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

using SetCurrentSceneTransitionSettingsProc = rfl::rpc::Procedure<"SetCurrentSceneTransitionSettings", SetCurrentSceneTransitionSettingsRequest, EmptyPayload>;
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

using GetCurrentSceneTransitionCursorProc = rfl::rpc::Procedure<"GetCurrentSceneTransitionCursor", EmptyPayload, GetCurrentSceneTransitionCursorResponse>;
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

using TriggerStudioModeTransitionProc = rfl::rpc::Procedure<"TriggerStudioModeTransition", EmptyPayload, EmptyPayload>;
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

using SetTBarPositionProc = rfl::rpc::Procedure<"SetTBarPosition", SetTBarPositionRequest, EmptyPayload>;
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

using TransitionsRequestProcedures = rfl::rpc::Group<
	GetTransitionKindListProc,
	GetSceneTransitionListProc,
	GetCurrentSceneTransitionProc,
	SetCurrentSceneTransitionProc,
	SetCurrentSceneTransitionDurationProc,
	SetCurrentSceneTransitionSettingsProc,
	GetCurrentSceneTransitionCursorProc,
	TriggerStudioModeTransitionProc,
	SetTBarPositionProc
>;

} // namespace ObsWebSocket::Protocol
