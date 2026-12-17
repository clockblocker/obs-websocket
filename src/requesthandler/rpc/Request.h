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
#include <string_view>

#include "../types/RequestStatus.h"
#include "../types/RequestBatchExecutionType.h"
#include "../../protocol/CommonTypes.h"
#include "../../utils/Json.h"

enum ObsWebSocketSceneFilter {
	OBS_WEBSOCKET_SCENE_FILTER_SCENE_ONLY,
	OBS_WEBSOCKET_SCENE_FILTER_GROUP_ONLY,
	OBS_WEBSOCKET_SCENE_FILTER_SCENE_OR_GROUP,
};

// We return filters as a pair because `obs_filter_get_parent()` is apparently volatile
struct FilterPair {
	OBSSourceAutoRelease source;
	OBSSourceAutoRelease filter;
};

struct Request {
	Request(std::string requestType, std::string requestDataRaw = {},
		RequestBatchExecutionType::RequestBatchExecutionType executionType = RequestBatchExecutionType::None);

	// All return values have incremented refcounts
	static obs_canvas_t *AcquireCanvas(const std::optional<ObsWebSocket::Protocol::NonEmptyString> &canvasUuid,
					   RequestStatus::RequestStatus &statusCode, std::string &comment);
	static obs_source_t *AcquireSource(const std::optional<ObsWebSocket::Protocol::NonEmptyString> &canvasUuid,
					   const std::optional<ObsWebSocket::Protocol::NonEmptyString> &sourceName,
					   const std::optional<ObsWebSocket::Protocol::NonEmptyString> &sourceUuid,
					   std::string_view canvasUuidKeyName, std::string_view nameKeyName,
					   std::string_view uuidKeyName, RequestStatus::RequestStatus &statusCode,
					   std::string &comment);
	static obs_source_t *AcquireScene(const std::optional<ObsWebSocket::Protocol::NonEmptyString> &canvasUuid,
					  const std::optional<ObsWebSocket::Protocol::NonEmptyString> &sceneName,
					  const std::optional<ObsWebSocket::Protocol::NonEmptyString> &sceneUuid,
					  RequestStatus::RequestStatus &statusCode, std::string &comment,
					  ObsWebSocketSceneFilter filter = OBS_WEBSOCKET_SCENE_FILTER_SCENE_ONLY);
	static obs_scene_t *AcquireScene2(const std::optional<ObsWebSocket::Protocol::NonEmptyString> &canvasUuid,
					  const std::optional<ObsWebSocket::Protocol::NonEmptyString> &sceneName,
					  const std::optional<ObsWebSocket::Protocol::NonEmptyString> &sceneUuid,
					  RequestStatus::RequestStatus &statusCode, std::string &comment,
					  ObsWebSocketSceneFilter filter = OBS_WEBSOCKET_SCENE_FILTER_SCENE_ONLY);
	static obs_source_t *AcquireInput(const std::optional<ObsWebSocket::Protocol::NonEmptyString> &canvasUuid,
					  const std::optional<ObsWebSocket::Protocol::NonEmptyString> &inputName,
					  const std::optional<ObsWebSocket::Protocol::NonEmptyString> &inputUuid,
					  RequestStatus::RequestStatus &statusCode, std::string &comment);
	static FilterPair AcquireFilter(const std::optional<ObsWebSocket::Protocol::NonEmptyString> &canvasUuid,
					const std::optional<ObsWebSocket::Protocol::NonEmptyString> &sourceName,
					const std::optional<ObsWebSocket::Protocol::NonEmptyString> &sourceUuid,
					const ObsWebSocket::Protocol::NonEmptyString &filterName,
					RequestStatus::RequestStatus &statusCode, std::string &comment);
	static obs_sceneitem_t *AcquireSceneItem(const std::optional<ObsWebSocket::Protocol::NonEmptyString> &canvasUuid,
						 const std::optional<ObsWebSocket::Protocol::NonEmptyString> &sceneName,
						 const std::optional<ObsWebSocket::Protocol::NonEmptyString> &sceneUuid,
						 int64_t sceneItemId, RequestStatus::RequestStatus &statusCode,
						 std::string &comment,
						 ObsWebSocketSceneFilter filter = OBS_WEBSOCKET_SCENE_FILTER_SCENE_ONLY);
	static obs_output_t *AcquireOutput(const ObsWebSocket::Protocol::NonEmptyString &outputName,
					   RequestStatus::RequestStatus &statusCode, std::string &comment);

	std::string RequestType;
	bool HasRequestData;
	bool InvalidRequestDataType;
	std::string RequestDataRaw;
	RequestBatchExecutionType::RequestBatchExecutionType ExecutionType;
};
