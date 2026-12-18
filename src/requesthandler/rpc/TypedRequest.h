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

#include <optional>
#include <string>
#include <string_view>
#include <utility>

#include "Request.h"
#include "RequestResult.h"
#include "../../protocol/RequestCodecCore.h"

namespace ObsWebSocket::Rpc {

/// Parses and validates `request.RequestDataRaw` directly into typed C++ DTO `ReqT`
/// using reflect-cpp's native zero-DOM JSON reader (no runtime yyjson, no DOM copy,
/// no intermediate std::variant<ReqT, MappedRequestError>).
template <class ReqT, class... Ps>
inline std::optional<ReqT> ParseRequest(const Request &request, RequestStatus::RequestStatus &statusCode, std::string &comment)
{
	if (request.HasRequestData && !Protocol::IsRawJsonObject(request.RequestDataRaw)) [[unlikely]] {
		Protocol::PopulateNonObjectRequestError(statusCode, comment);
		return std::nullopt;
	}

	const std::string_view payload =
		request.HasRequestData ? std::string_view(request.RequestDataRaw) : std::string_view("{}");
	auto parsed = rfl::json::read<ReqT, rfl::EnumNamesOnly, Ps...>(payload);
	if (!parsed) [[unlikely]] {
		Protocol::PopulateParseRequestError(request.HasRequestData, parsed.error(), request.RequestDataRaw, statusCode,
						    comment);
		return std::nullopt;
	}
	return std::move(*parsed);
}

/// Serializes typed C++ response DTO `RespT` directly into a compact JSON string
/// via reflect-cpp's native zero-DOM JSON writer.
template <class RespT, class... Ps>
inline RequestResult MakeResponse(const RespT &resp)
{
	return RequestResult::Success(rfl::json::write<Ps...>(resp));
}

/// Extracts a borrowed `const std::string*` from an optional validated string.
template <class ValidatedStr>
inline const std::string *OptionalStringPtr(const std::optional<ValidatedStr> &opt) noexcept
{
	return opt.has_value() ? &opt->value() : nullptr;
}

/// Convenience acquire helpers operating directly on typed request DTOs.
template <class ReqT>
inline obs_canvas_t *AcquireCanvas(const ReqT &req, RequestStatus::RequestStatus &statusCode, std::string &comment)
{
	return Request::AcquireCanvas(OptionalStringPtr(req.canvasUuid), statusCode, comment);
}

template <class ReqT>
inline obs_source_t *AcquireSource(const ReqT &req, RequestStatus::RequestStatus &statusCode, std::string &comment)
{
	if constexpr (requires { req.source.value(); }) {
		return AcquireSource(req.source.value(), statusCode, comment);
	} else if constexpr (requires { req.scene.value().canvasUuid; req.sourceName; req.sourceUuid; }) {
		return Request::AcquireSource(OptionalStringPtr(req.scene.value().canvasUuid),
					      OptionalStringPtr(req.sourceName), OptionalStringPtr(req.sourceUuid),
					      "canvasUuid", "sourceName", "sourceUuid", statusCode, comment);
	} else {
		return Request::AcquireSource(OptionalStringPtr(req.canvasUuid), OptionalStringPtr(req.sourceName),
					      OptionalStringPtr(req.sourceUuid), "canvasUuid", "sourceName", "sourceUuid",
					      statusCode, comment);
	}
}

template <class ReqT>
inline obs_source_t *AcquireScene(const ReqT &req, RequestStatus::RequestStatus &statusCode, std::string &comment,
				  ObsWebSocketSceneFilter filter = OBS_WEBSOCKET_SCENE_FILTER_SCENE_ONLY)
{
	if constexpr (requires { req.scene.value(); }) {
		return AcquireScene(req.scene.value(), statusCode, comment, filter);
	} else if constexpr (requires { req.canvasUuid; }) {
		return Request::AcquireScene(OptionalStringPtr(req.canvasUuid), OptionalStringPtr(req.sceneName),
					     OptionalStringPtr(req.sceneUuid), statusCode, comment, filter);
	} else {
		return Request::AcquireScene(nullptr, OptionalStringPtr(req.sceneName), OptionalStringPtr(req.sceneUuid),
					     statusCode, comment, filter);
	}
}

template <class ReqT>
inline obs_scene_t *AcquireScene2(const ReqT &req, RequestStatus::RequestStatus &statusCode, std::string &comment,
				  ObsWebSocketSceneFilter filter = OBS_WEBSOCKET_SCENE_FILTER_SCENE_ONLY)
{
	if constexpr (requires { req.scene.value(); }) {
		return AcquireScene2(req.scene.value(), statusCode, comment, filter);
	} else if constexpr (requires { req.canvasUuid; }) {
		return Request::AcquireScene2(OptionalStringPtr(req.canvasUuid), OptionalStringPtr(req.sceneName),
					      OptionalStringPtr(req.sceneUuid), statusCode, comment, filter);
	} else {
		return Request::AcquireScene2(nullptr, OptionalStringPtr(req.sceneName), OptionalStringPtr(req.sceneUuid),
					      statusCode, comment, filter);
	}
}

template <class ReqT>
inline obs_source_t *AcquireInput(const ReqT &req, RequestStatus::RequestStatus &statusCode, std::string &comment)
{
	if constexpr (requires { req.input.value(); }) {
		return AcquireInput(req.input.value(), statusCode, comment);
	} else if constexpr (requires { req.canvasUuid; }) {
		return Request::AcquireInput(OptionalStringPtr(req.canvasUuid), OptionalStringPtr(req.inputName),
					     OptionalStringPtr(req.inputUuid), statusCode, comment);
	} else {
		return Request::AcquireInput(nullptr, OptionalStringPtr(req.inputName), OptionalStringPtr(req.inputUuid),
					     statusCode, comment);
	}
}

template <class ReqT>
inline FilterPair AcquireFilter(const ReqT &req, RequestStatus::RequestStatus &statusCode, std::string &comment)
{
	if constexpr (requires { req.filter.value(); }) {
		return AcquireFilter(req.filter.value(), statusCode, comment);
	} else if constexpr (requires { req.source.value(); req.filterName; }) {
		return Request::AcquireFilter(OptionalStringPtr(req.source.value().canvasUuid),
					      OptionalStringPtr(req.source.value().sourceName),
					      OptionalStringPtr(req.source.value().sourceUuid), req.filterName.value(),
					      statusCode, comment);
	} else {
		return Request::AcquireFilter(OptionalStringPtr(req.canvasUuid), OptionalStringPtr(req.sourceName),
					      OptionalStringPtr(req.sourceUuid), req.filterName.value(), statusCode, comment);
	}
}

template <class ReqT>
inline obs_sceneitem_t *AcquireSceneItem(const ReqT &req, RequestStatus::RequestStatus &statusCode, std::string &comment,
					 ObsWebSocketSceneFilter filter = OBS_WEBSOCKET_SCENE_FILTER_SCENE_ONLY)
{
	if constexpr (requires { req.sceneItem.value(); }) {
		return AcquireSceneItem(req.sceneItem.value(), statusCode, comment, filter);
	} else {
		return Request::AcquireSceneItem(OptionalStringPtr(req.canvasUuid), OptionalStringPtr(req.sceneName),
						 OptionalStringPtr(req.sceneUuid), req.sceneItemId.value(), statusCode, comment,
						 filter);
	}
}

template <class ReqT>
inline obs_output_t *AcquireOutput(const ReqT &req, RequestStatus::RequestStatus &statusCode, std::string &comment)
{
	if constexpr (requires { req.output.value(); }) {
		return AcquireOutput(req.output.value(), statusCode, comment);
	} else {
		return Request::AcquireOutput(req.outputName.value(), statusCode, comment);
	}
}

} // namespace ObsWebSocket::Rpc
