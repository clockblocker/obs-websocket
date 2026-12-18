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

#include <rfl/Flatten.hpp>
#include <rfl/Omittable.hpp>
#include <rfl/Present.hpp>
#include <rfl/rpc/Types.hpp>

#include "../types/EmptyPayload.h"
#include "../types/Scenes.h"
#include "../types/Selectors.h"
#include "../types/Validation.h"

namespace ObsWebSocket::Protocol {

struct GetSceneListRequest {
	std::optional<NonEmptyString> canvasUuid;
};

struct GetSceneListResponse {
	rfl::Present<std::optional<std::string>> currentProgramSceneName;
	rfl::Present<std::optional<std::string>> currentProgramSceneUuid;
	rfl::Present<std::optional<std::string>> currentPreviewSceneName;
	rfl::Present<std::optional<std::string>> currentPreviewSceneUuid;
	std::vector<SceneEntry> scenes;
};

struct GetGroupListRequest {
	std::optional<NonEmptyString> canvasUuid;
};

struct GetGroupListResponse {
	std::vector<std::string> groups;
};

struct GetCurrentProgramSceneResponse {
	std::string sceneName;
	std::string sceneUuid;
	std::string currentProgramSceneName;
	std::string currentProgramSceneUuid;
};

using SetCurrentProgramSceneRequest = SceneSelector;

struct GetCurrentPreviewSceneResponse {
	std::string sceneName;
	std::string sceneUuid;
	std::string currentPreviewSceneName;
	std::string currentPreviewSceneUuid;
};

using SetCurrentPreviewSceneRequest = SceneSelector;

struct CreateSceneRequest {
	std::optional<NonEmptyString> canvasUuid;
	NonEmptyString sceneName;
};

struct CreateSceneResponse {
	std::string sceneUuid;
};

using RemoveSceneRequest = SceneSelector;

struct SetSceneNameRequest {
	rfl::Flatten<SceneSelector> scene;
	NonEmptyString newSceneName;
};

using GetSceneSceneTransitionOverrideRequest = SceneSelector;

struct GetSceneSceneTransitionOverrideResponse {
	rfl::Present<std::optional<std::string>> transitionName;
	rfl::Present<std::optional<int64_t>> transitionDuration;
};

struct SetSceneSceneTransitionOverrideRequest {
	rfl::Flatten<SceneSelector> scene;
	rfl::Omittable<std::optional<NonEmptyString>> transitionName;
	rfl::Omittable<std::optional<TransitionDuration>> transitionDuration;
};

using GetSceneListProc = rfl::rpc::Procedure<"GetSceneList", GetSceneListRequest, GetSceneListResponse>;
using GetGroupListProc = rfl::rpc::Procedure<"GetGroupList", GetGroupListRequest, GetGroupListResponse>;
using GetCurrentProgramSceneProc = rfl::rpc::Procedure<"GetCurrentProgramScene", EmptyPayload, GetCurrentProgramSceneResponse>;
using SetCurrentProgramSceneProc = rfl::rpc::Procedure<"SetCurrentProgramScene", SetCurrentProgramSceneRequest, EmptyPayload>;
using GetCurrentPreviewSceneProc = rfl::rpc::Procedure<"GetCurrentPreviewScene", EmptyPayload, GetCurrentPreviewSceneResponse>;
using SetCurrentPreviewSceneProc = rfl::rpc::Procedure<"SetCurrentPreviewScene", SetCurrentPreviewSceneRequest, EmptyPayload>;
using CreateSceneProc = rfl::rpc::Procedure<"CreateScene", CreateSceneRequest, CreateSceneResponse>;
using RemoveSceneProc = rfl::rpc::Procedure<"RemoveScene", RemoveSceneRequest, EmptyPayload>;
using SetSceneNameProc = rfl::rpc::Procedure<"SetSceneName", SetSceneNameRequest, EmptyPayload>;
using GetSceneSceneTransitionOverrideProc = rfl::rpc::Procedure<"GetSceneSceneTransitionOverride", GetSceneSceneTransitionOverrideRequest, GetSceneSceneTransitionOverrideResponse>;
using SetSceneSceneTransitionOverrideProc = rfl::rpc::Procedure<"SetSceneSceneTransitionOverride", SetSceneSceneTransitionOverrideRequest, EmptyPayload>;

using ScenesRequestProcedures = rfl::rpc::Group<
	GetSceneListProc,
	GetGroupListProc,
	GetCurrentProgramSceneProc,
	SetCurrentProgramSceneProc,
	GetCurrentPreviewSceneProc,
	SetCurrentPreviewSceneProc,
	CreateSceneProc,
	RemoveSceneProc,
	SetSceneNameProc,
	GetSceneSceneTransitionOverrideProc,
	SetSceneSceneTransitionOverrideProc
>;

} // namespace ObsWebSocket::Protocol
