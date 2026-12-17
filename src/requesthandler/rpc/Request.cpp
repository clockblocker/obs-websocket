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

#include "Request.h"
#include "../../obs-websocket.h"

Request::Request(std::string requestType, std::string requestDataRaw,
		 RequestBatchExecutionType::RequestBatchExecutionType executionType)
	: RequestType(std::move(requestType)),
	  HasRequestData(ObsWebSocket::Protocol::IsRawJsonObject(requestDataRaw)),
	  InvalidRequestDataType(!HasRequestData && !ObsWebSocket::Protocol::TrimJsonWhitespace(requestDataRaw).empty() &&
				 !ObsWebSocket::Protocol::IsRawJsonNull(requestDataRaw)),
	  RequestDataRaw(HasRequestData ? std::move(requestDataRaw) : "{}"),
	  ExecutionType(executionType)
{
}

obs_canvas_t *Request::AcquireCanvas(const std::optional<ObsWebSocket::Protocol::NonEmptyString> &canvasUuid,
				     RequestStatus::RequestStatus &statusCode, std::string &comment)
{
	if (canvasUuid.has_value()) {
		const std::string &uuid = canvasUuid->value();
		obs_canvas_t *ret = obs_get_canvas_by_uuid(uuid.c_str());
		if (!ret) {
			statusCode = RequestStatus::ResourceNotFound;
			comment = std::string("No canvas was found by the UUID of `") + uuid + "`.";
			return nullptr;
		}
		return ret;
	}

	return obs_get_main_canvas();
}

obs_source_t *Request::AcquireSource(const std::optional<ObsWebSocket::Protocol::NonEmptyString> &canvasUuid,
				     const std::optional<ObsWebSocket::Protocol::NonEmptyString> &sourceName,
				     const std::optional<ObsWebSocket::Protocol::NonEmptyString> &sourceUuid,
				     std::string_view canvasUuidKeyName, std::string_view nameKeyName,
				     std::string_view uuidKeyName, RequestStatus::RequestStatus &statusCode, std::string &comment)
{
	if (sourceUuid.has_value()) {
		const std::string &uuid = sourceUuid->value();
		obs_source_t *ret = obs_get_source_by_uuid(uuid.c_str());
		if (!ret) {
			statusCode = RequestStatus::ResourceNotFound;
			comment = std::string("No source was found by the UUID of `") + uuid + "`.";
			return nullptr;
		}
		return ret;
	}

	if (sourceName.has_value()) {
		OBSCanvasAutoRelease canvas = AcquireCanvas(canvasUuid, statusCode, comment);
		if (!canvas)
			return nullptr;
		const std::string &name = sourceName->value();
		obs_source_t *ret = (obs_canvas_get_flags(canvas) & MAIN)
					    ? obs_get_source_by_name(name.c_str())
					    : obs_canvas_get_source_by_name(canvas, name.c_str());
		if (!ret) {
			statusCode = RequestStatus::ResourceNotFound;
			comment = std::string("No source was found by the name of `") + name + "` within the canvas `" +
				  obs_canvas_get_name(canvas) + "`.";
			return nullptr;
		}
		return ret;
	}

	statusCode = RequestStatus::MissingRequestField;
	comment = std::string("Your request must contain at least one of the following fields: `") + std::string(nameKeyName) +
		  "` with optional `" + std::string(canvasUuidKeyName) + "` or `" + std::string(uuidKeyName) + "`.";
	return nullptr;
}

obs_source_t *Request::AcquireScene(const std::optional<ObsWebSocket::Protocol::NonEmptyString> &canvasUuid,
				    const std::optional<ObsWebSocket::Protocol::NonEmptyString> &sceneName,
				    const std::optional<ObsWebSocket::Protocol::NonEmptyString> &sceneUuid,
				    RequestStatus::RequestStatus &statusCode, std::string &comment,
				    ObsWebSocketSceneFilter filter)
{
	obs_source_t *ret = AcquireSource(canvasUuid, sceneName, sceneUuid, "canvasUuid", "sceneName", "sceneUuid", statusCode,
					  comment);
	if (!ret)
		return nullptr;

	if (obs_source_get_type(ret) != OBS_SOURCE_TYPE_SCENE) {
		obs_source_release(ret);
		statusCode = RequestStatus::InvalidResourceType;
		comment = "The specified source is not a scene.";
		return nullptr;
	}

	bool isGroup = obs_source_is_group(ret);
	if (filter == OBS_WEBSOCKET_SCENE_FILTER_SCENE_ONLY && isGroup) {
		obs_source_release(ret);
		statusCode = RequestStatus::InvalidResourceType;
		comment = "The specified source is not a scene. (Is group)";
		return nullptr;
	} else if (filter == OBS_WEBSOCKET_SCENE_FILTER_GROUP_ONLY && !isGroup) {
		obs_source_release(ret);
		statusCode = RequestStatus::InvalidResourceType;
		comment = "The specified source is not a group. (Is scene)";
		return nullptr;
	}

	return ret;
}

obs_scene_t *Request::AcquireScene2(const std::optional<ObsWebSocket::Protocol::NonEmptyString> &canvasUuid,
				    const std::optional<ObsWebSocket::Protocol::NonEmptyString> &sceneName,
				    const std::optional<ObsWebSocket::Protocol::NonEmptyString> &sceneUuid,
				    RequestStatus::RequestStatus &statusCode, std::string &comment,
				    ObsWebSocketSceneFilter filter)
{
	OBSSourceAutoRelease sceneSource =
		AcquireSource(canvasUuid, sceneName, sceneUuid, "canvasUuid", "sceneName", "sceneUuid", statusCode, comment);
	if (!sceneSource)
		return nullptr;

	if (obs_source_get_type(sceneSource) != OBS_SOURCE_TYPE_SCENE) {
		statusCode = RequestStatus::InvalidResourceType;
		comment = "The specified source is not a scene.";
		return nullptr;
	}

	bool isGroup = obs_source_is_group(sceneSource);
	if (isGroup) {
		if (filter == OBS_WEBSOCKET_SCENE_FILTER_SCENE_ONLY) {
			statusCode = RequestStatus::InvalidResourceType;
			comment = "The specified source is not a scene. (Is group)";
			return nullptr;
		}
		return obs_scene_get_ref(obs_group_from_source(sceneSource));
	} else {
		if (filter == OBS_WEBSOCKET_SCENE_FILTER_GROUP_ONLY) {
			statusCode = RequestStatus::InvalidResourceType;
			comment = "The specified source is not a group. (Is scene)";
			return nullptr;
		}
		return obs_scene_get_ref(obs_scene_from_source(sceneSource));
	}
}

obs_source_t *Request::AcquireInput(const std::optional<ObsWebSocket::Protocol::NonEmptyString> &canvasUuid,
				    const std::optional<ObsWebSocket::Protocol::NonEmptyString> &inputName,
				    const std::optional<ObsWebSocket::Protocol::NonEmptyString> &inputUuid,
				    RequestStatus::RequestStatus &statusCode, std::string &comment)
{
	obs_source_t *ret = AcquireSource(canvasUuid, inputName, inputUuid, "canvasUuid", "inputName", "inputUuid", statusCode,
					  comment);
	if (!ret)
		return nullptr;

	if (obs_source_get_type(ret) != OBS_SOURCE_TYPE_INPUT) {
		obs_source_release(ret);
		statusCode = RequestStatus::InvalidResourceType;
		comment = "The specified source is not an input.";
		return nullptr;
	}

	return ret;
}

FilterPair Request::AcquireFilter(const std::optional<ObsWebSocket::Protocol::NonEmptyString> &canvasUuid,
				  const std::optional<ObsWebSocket::Protocol::NonEmptyString> &sourceName,
				  const std::optional<ObsWebSocket::Protocol::NonEmptyString> &sourceUuid,
				  const ObsWebSocket::Protocol::NonEmptyString &filterName,
				  RequestStatus::RequestStatus &statusCode, std::string &comment)
{
	obs_source_t *source = AcquireSource(canvasUuid, sourceName, sourceUuid, "canvasUuid", "sourceName", "sourceUuid",
					     statusCode, comment);
	if (!source)
		return FilterPair{source, nullptr};

	const std::string &fname = filterName.value();
	obs_source_t *filter = obs_source_get_filter_by_name(source, fname.c_str());
	if (!filter) {
		std::string sourceNameStr = obs_source_get_name(source);
		statusCode = RequestStatus::ResourceNotFound;
		comment = std::string("No filter was found in the source `") + sourceNameStr + "` with the name `" + fname + "`.";
		return FilterPair{source, nullptr};
	}

	return FilterPair{source, filter};
}

obs_sceneitem_t *Request::AcquireSceneItem(const std::optional<ObsWebSocket::Protocol::NonEmptyString> &canvasUuid,
					   const std::optional<ObsWebSocket::Protocol::NonEmptyString> &sceneName,
					   const std::optional<ObsWebSocket::Protocol::NonEmptyString> &sceneUuid,
					   int64_t sceneItemId, RequestStatus::RequestStatus &statusCode, std::string &comment,
					   ObsWebSocketSceneFilter filter)
{
	OBSSceneAutoRelease scene = AcquireScene2(canvasUuid, sceneName, sceneUuid, statusCode, comment, filter);
	if (!scene)
		return nullptr;

	OBSSceneItem sceneItem = obs_scene_find_sceneitem_by_id(scene, sceneItemId);
	if (!sceneItem) {
		std::string sceneNameStr = obs_source_get_name(obs_scene_get_source(scene));
		statusCode = RequestStatus::ResourceNotFound;
		comment = std::string("No scene items were found in scene `") + sceneNameStr + "` with the ID `" +
			  std::to_string(sceneItemId) + "`.";
		return nullptr;
	}

	obs_sceneitem_addref(sceneItem);
	return sceneItem;
}

obs_output_t *Request::AcquireOutput(const ObsWebSocket::Protocol::NonEmptyString &outputName,
				     RequestStatus::RequestStatus &statusCode, std::string &comment)
{
	const std::string &name = outputName.value();
	obs_output_t *ret = obs_get_output_by_name(name.c_str());
	if (!ret) {
		statusCode = RequestStatus::ResourceNotFound;
		comment = std::string("No output was found with the name `") + name + "`.";
		return nullptr;
	}

	return ret;
}
