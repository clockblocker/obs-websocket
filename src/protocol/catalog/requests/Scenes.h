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

#include "../../procedures/Scenes.h"
#include "../CatalogMeta.h"

namespace rfl {

template <>
struct Documentation<ObsWebSocket::Protocol::GetSceneListRequest, ObsWebSocket::Protocol::ObsCatalog> {
	static constexpr std::array<FieldDoc, 1> fields = {{
		{.name = "canvasUuid", .description = "UUID of the canvas the scenes are in"},
	}};
};

template <>
struct Documentation<ObsWebSocket::Protocol::GetSceneListResponse, ObsWebSocket::Protocol::ObsCatalog> {
	static constexpr std::array<FieldDoc, 5> fields = {{
		{.name = "currentProgramSceneName", .description = "Current program scene name. Can be `null` if non-main canvas or internal state desync"},
		{.name = "currentProgramSceneUuid", .description = "Current program scene UUID. Can be `null` if non-main canvas or internal state desync"},
		{.name = "currentPreviewSceneName", .description = "Current preview scene name. `null` if not in studio mode or non-main canvas"},
		{.name = "currentPreviewSceneUuid", .description = "Current preview scene UUID. `null` if not in studio mode or non-main canvas"},
		{.name = "scenes", .description = "Array of scenes"},
	}};
};

template <>
struct Documentation<ObsWebSocket::Protocol::GetGroupListRequest, ObsWebSocket::Protocol::ObsCatalog> {
	static constexpr std::array<FieldDoc, 1> fields = {{
		{.name = "canvasUuid", .description = "UUID of the canvas the groups are in"},
	}};
};

template <>
struct Documentation<ObsWebSocket::Protocol::GetGroupListResponse, ObsWebSocket::Protocol::ObsCatalog> {
	static constexpr std::array<FieldDoc, 1> fields = {{
		{.name = "groups", .description = "Array of group names"},
	}};
};

template <>
struct Documentation<ObsWebSocket::Protocol::GetCurrentProgramSceneResponse, ObsWebSocket::Protocol::ObsCatalog> {
	static constexpr std::array<FieldDoc, 4> fields = {{
		{.name = "sceneName", .description = "Current program scene name"},
		{.name = "sceneUuid", .description = "Current program scene UUID"},
		{.name = "currentProgramSceneName", .description = "Current program scene name (Deprecated)"},
		{.name = "currentProgramSceneUuid", .description = "Current program scene UUID (Deprecated)"},
	}};
};

template <>
struct Documentation<ObsWebSocket::Protocol::SetCurrentProgramSceneRequest, ObsWebSocket::Protocol::ObsCatalog> {
	static constexpr std::array<FieldDoc, 2> fields = {{
		{.name = "sceneName", .description = "Scene name to set as the current program scene"},
		{.name = "sceneUuid", .description = "Scene UUID to set as the current program scene"},
	}};
};

template <>
struct Documentation<ObsWebSocket::Protocol::GetCurrentPreviewSceneResponse, ObsWebSocket::Protocol::ObsCatalog> {
	static constexpr std::array<FieldDoc, 4> fields = {{
		{.name = "sceneName", .description = "Current preview scene name"},
		{.name = "sceneUuid", .description = "Current preview scene UUID"},
		{.name = "currentPreviewSceneName", .description = "Current preview scene name"},
		{.name = "currentPreviewSceneUuid", .description = "Current preview scene UUID"},
	}};
};

template <>
struct Documentation<ObsWebSocket::Protocol::SetCurrentPreviewSceneRequest, ObsWebSocket::Protocol::ObsCatalog> {
	static constexpr std::array<FieldDoc, 2> fields = {{
		{.name = "sceneName", .description = "Scene name to set as the current preview scene"},
		{.name = "sceneUuid", .description = "Scene UUID to set as the current preview scene"},
	}};
};

template <>
struct Documentation<ObsWebSocket::Protocol::CreateSceneRequest, ObsWebSocket::Protocol::ObsCatalog> {
	static constexpr std::array<FieldDoc, 2> fields = {{
		{.name = "canvasUuid", .description = "UUID of the canvas to create the new scene in. Leave default to assume main canvas"},
		{.name = "sceneName", .description = "Name for the new scene"},
	}};
};

template <>
struct Documentation<ObsWebSocket::Protocol::CreateSceneResponse, ObsWebSocket::Protocol::ObsCatalog> {
	static constexpr std::array<FieldDoc, 1> fields = {{
		{.name = "sceneUuid", .description = "UUID of the created scene"},
	}};
};

template <>
struct Documentation<ObsWebSocket::Protocol::RemoveSceneRequest, ObsWebSocket::Protocol::ObsCatalog> {
	static constexpr std::array<FieldDoc, 3> fields = {{
		{.name = "canvasUuid", .description = "UUID of the canvas the scene is in, if using the sceneName field"},
		{.name = "sceneName", .description = "Name of the scene to remove"},
		{.name = "sceneUuid", .description = "UUID of the scene to remove"},
	}};
};

template <>
struct Documentation<ObsWebSocket::Protocol::SetSceneNameRequest, ObsWebSocket::Protocol::ObsCatalog> {
	static constexpr std::array<FieldDoc, 4> fields = {{
		{.name = "canvasUuid", .description = "UUID of the canvas the scene is in, if using the sceneName field"},
		{.name = "sceneName", .description = "Name of the scene to be renamed"},
		{.name = "sceneUuid", .description = "UUID of the scene to be renamed"},
		{.name = "newSceneName", .description = "New name for the scene"},
	}};
};

template <>
struct Documentation<ObsWebSocket::Protocol::GetSceneSceneTransitionOverrideRequest, ObsWebSocket::Protocol::ObsCatalog> {
	static constexpr std::array<FieldDoc, 3> fields = {{
		{.name = "canvasUuid", .description = "UUID of the canvas the scene is in, if using the sceneName field"},
		{.name = "sceneName", .description = "Name of the scene"},
		{.name = "sceneUuid", .description = "UUID of the scene"},
	}};
};

template <>
struct Documentation<ObsWebSocket::Protocol::GetSceneSceneTransitionOverrideResponse, ObsWebSocket::Protocol::ObsCatalog> {
	static constexpr std::array<FieldDoc, 2> fields = {{
		{.name = "transitionName", .description = "Name of the overridden scene transition, else `null`"},
		{.name = "transitionDuration", .description = "Duration of the overridden scene transition, else `null`"},
	}};
};

template <>
struct Documentation<ObsWebSocket::Protocol::SetSceneSceneTransitionOverrideRequest, ObsWebSocket::Protocol::ObsCatalog> {
	static constexpr std::array<FieldDoc, 5> fields = {{
		{.name = "canvasUuid", .description = "UUID of the canvas the scene is in, if using the sceneName field"},
		{.name = "sceneName", .description = "Name of the scene"},
		{.name = "sceneUuid", .description = "UUID of the scene"},
		{.name = "transitionName", .description = "Name of the scene transition to use as override. Specify `null` to remove"},
		{.name = "transitionDuration", .description = "Duration to use for any overridden transition. Specify `null` to remove"},
	}};
};


template <> struct SchemaName<ObsWebSocket::Protocol::GetSceneListRequest> { static constexpr std::string_view value = "GetSceneListRequest"; };
template <> struct SchemaName<ObsWebSocket::Protocol::GetSceneListResponse> { static constexpr std::string_view value = "GetSceneListResponse"; };
template <> struct SchemaName<ObsWebSocket::Protocol::GetGroupListRequest> { static constexpr std::string_view value = "GetGroupListRequest"; };
template <> struct SchemaName<ObsWebSocket::Protocol::GetGroupListResponse> { static constexpr std::string_view value = "GetGroupListResponse"; };
template <> struct SchemaName<ObsWebSocket::Protocol::GetCurrentProgramSceneResponse> { static constexpr std::string_view value = "GetCurrentProgramSceneResponse"; };
template <> struct SchemaName<ObsWebSocket::Protocol::SetCurrentProgramSceneRequest> { static constexpr std::string_view value = "SetCurrentProgramSceneRequest"; };
template <> struct SchemaName<ObsWebSocket::Protocol::GetCurrentPreviewSceneResponse> { static constexpr std::string_view value = "GetCurrentPreviewSceneResponse"; };
template <> struct SchemaName<ObsWebSocket::Protocol::SetCurrentPreviewSceneRequest> { static constexpr std::string_view value = "SetCurrentPreviewSceneRequest"; };
template <> struct SchemaName<ObsWebSocket::Protocol::CreateSceneRequest> { static constexpr std::string_view value = "CreateSceneRequest"; };
template <> struct SchemaName<ObsWebSocket::Protocol::CreateSceneResponse> { static constexpr std::string_view value = "CreateSceneResponse"; };
template <> struct SchemaName<ObsWebSocket::Protocol::RemoveSceneRequest> { static constexpr std::string_view value = "RemoveSceneRequest"; };
template <> struct SchemaName<ObsWebSocket::Protocol::SetSceneNameRequest> { static constexpr std::string_view value = "SetSceneNameRequest"; };
template <> struct SchemaName<ObsWebSocket::Protocol::GetSceneSceneTransitionOverrideRequest> { static constexpr std::string_view value = "GetSceneSceneTransitionOverrideRequest"; };
template <> struct SchemaName<ObsWebSocket::Protocol::GetSceneSceneTransitionOverrideResponse> { static constexpr std::string_view value = "GetSceneSceneTransitionOverrideResponse"; };
template <> struct SchemaName<ObsWebSocket::Protocol::SetSceneSceneTransitionOverrideRequest> { static constexpr std::string_view value = "SetSceneSceneTransitionOverrideRequest"; };

} // namespace rfl

namespace ObsWebSocket::Protocol {

template <>
struct FieldCatalogExtras<GetGroupListRequest> {
	static constexpr std::array<FieldCatalogExtra, 1> entries = {{
		{.wireName = "canvasUuid", .hiddenFromCatalog = true},
	}};
};

template <>
struct FieldCatalogExtras<SetSceneSceneTransitionOverrideRequest> {
	static constexpr std::array<FieldCatalogExtra, 2> entries = {{
		{.wireName = "transitionName", .optionalBehavior = "Unchanged"},
		{.wireName = "transitionDuration", .optionalBehavior = "Unchanged"},
	}};
};

template <>
struct RequestContract<GetSceneListProc> {
	static constexpr RequestContractMeta meta{
		.description = "Gets an array of scenes in OBS.",
		.category = "scenes",
		.complexity = 2,
		.initialVersion = "5.0.0",
		.rpcVersion = -1,
	};
};

template <>
struct RequestContract<GetGroupListProc> {
	static constexpr RequestContractMeta meta{
		.description = "Gets an array of all groups in OBS.\n\nGroups in OBS are actually scenes, but renamed and modified. In obs-websocket, we treat them as scenes where we can.",
		.category = "scenes",
		.complexity = 2,
		.initialVersion = "5.0.0",
		.rpcVersion = -1,
	};
};

template <>
struct RequestContract<GetCurrentProgramSceneProc> {
	static constexpr RequestContractMeta meta{
		.description = "Gets the current program scene.\n\nNote 1: This request is slated to have the `currentProgram`-prefixed fields removed from in an upcoming RPC version.\n\nNote 2: Canvases do not have any concept of a program or preview scene, so this request does not support canvases.",
		.category = "scenes",
		.complexity = 1,
		.initialVersion = "5.0.0",
		.rpcVersion = -1,
	};
};

template <>
struct RequestContract<SetCurrentProgramSceneProc> {
	static constexpr RequestContractMeta meta{
		.description = "Sets the current program scene.",
		.category = "scenes",
		.complexity = 1,
		.initialVersion = "5.0.0",
		.rpcVersion = -1,
	};
};

template <>
struct RequestContract<GetCurrentPreviewSceneProc> {
	static constexpr RequestContractMeta meta{
		.description = "Gets the current preview scene.\n\nOnly available when studio mode is enabled.\n\nNote: This request is slated to have the `currentPreview`-prefixed fields removed from in an upcoming RPC version.",
		.category = "scenes",
		.complexity = 1,
		.initialVersion = "5.0.0",
		.rpcVersion = -1,
	};
};

template <>
struct RequestContract<SetCurrentPreviewSceneProc> {
	static constexpr RequestContractMeta meta{
		.description = "Sets the current preview scene.\n\nOnly available when studio mode is enabled.",
		.category = "scenes",
		.complexity = 1,
		.initialVersion = "5.0.0",
		.rpcVersion = -1,
	};
};

template <>
struct RequestContract<CreateSceneProc> {
	static constexpr RequestContractMeta meta{
		.description = "Creates a new scene in OBS.",
		.category = "scenes",
		.complexity = 2,
		.initialVersion = "5.0.0",
		.rpcVersion = -1,
	};
};

template <>
struct RequestContract<RemoveSceneProc> {
	static constexpr RequestContractMeta meta{
		.description = "Removes a scene from OBS.",
		.category = "scenes",
		.complexity = 2,
		.initialVersion = "5.0.0",
		.rpcVersion = -1,
	};
};

template <>
struct RequestContract<SetSceneNameProc> {
	static constexpr RequestContractMeta meta{
		.description = "Sets the name of a scene (rename).",
		.category = "scenes",
		.complexity = 2,
		.initialVersion = "5.0.0",
		.rpcVersion = -1,
	};
};

template <>
struct RequestContract<GetSceneSceneTransitionOverrideProc> {
	static constexpr RequestContractMeta meta{
		.description = "Gets the scene transition overridden for a scene.\n\nNote: A transition UUID response field is not currently able to be implemented as of 2024-1-18.",
		.category = "scenes",
		.complexity = 2,
		.initialVersion = "5.0.0",
		.rpcVersion = -1,
	};
};

template <>
struct RequestContract<SetSceneSceneTransitionOverrideProc> {
	static constexpr RequestContractMeta meta{
		.description = "Sets the scene transition overridden for a scene.",
		.category = "scenes",
		.complexity = 2,
		.initialVersion = "5.0.0",
		.rpcVersion = -1,
	};
};

} // namespace ObsWebSocket::Protocol
