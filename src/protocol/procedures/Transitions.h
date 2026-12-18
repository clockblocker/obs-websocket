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
#include <rfl/rpc/Types.hpp>

#include "../types/DynamicObject.h"
#include "../types/EmptyPayload.h"
#include "../types/Transitions.h"
#include "../types/Validation.h"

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

using GetTransitionKindListProc = rfl::rpc::Procedure<"GetTransitionKindList", EmptyPayload, GetTransitionKindListResponse>;
using GetSceneTransitionListProc = rfl::rpc::Procedure<"GetSceneTransitionList", EmptyPayload, GetSceneTransitionListResponse>;
using GetCurrentSceneTransitionProc = rfl::rpc::Procedure<"GetCurrentSceneTransition", EmptyPayload, GetCurrentSceneTransitionResponse>;
using SetCurrentSceneTransitionProc = rfl::rpc::Procedure<"SetCurrentSceneTransition", SetCurrentSceneTransitionRequest, EmptyPayload>;
using SetCurrentSceneTransitionDurationProc = rfl::rpc::Procedure<"SetCurrentSceneTransitionDuration", SetCurrentSceneTransitionDurationRequest, EmptyPayload>;
using SetCurrentSceneTransitionSettingsProc = rfl::rpc::Procedure<"SetCurrentSceneTransitionSettings", SetCurrentSceneTransitionSettingsRequest, EmptyPayload>;
using GetCurrentSceneTransitionCursorProc = rfl::rpc::Procedure<"GetCurrentSceneTransitionCursor", EmptyPayload, GetCurrentSceneTransitionCursorResponse>;
using TriggerStudioModeTransitionProc = rfl::rpc::Procedure<"TriggerStudioModeTransition", EmptyPayload, EmptyPayload>;
using SetTBarPositionProc = rfl::rpc::Procedure<"SetTBarPosition", SetTBarPositionRequest, EmptyPayload>;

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
