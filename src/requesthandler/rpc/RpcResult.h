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

#include <string>
#include <type_traits>
#include <utility>
#include <variant>

#include <obs.hpp>

#include "TypedRequest.h"
#include "../types/RequestBatchExecutionType.h"
#include "../types/RequestStatus.h"
#include "../../protocol/types/EmptyPayload.h"

namespace ObsWebSocket::Rpc {

/// Typed domain error returned from OBS request handlers.
struct RpcError {
	RequestStatus::RequestStatus statusCode = RequestStatus::RequestProcessingFailed;
	std::string comment;
};

/// Move-friendly Result<T, RpcError> for typed OBS request handlers and resource
/// acquisition helpers. Eliminates out-param `statusCode` / `comment` boilerplate.
template <class T>
class RpcResult {
public:
	using value_type = T;

	RpcResult(T value) noexcept(std::is_nothrow_move_constructible_v<T>) : storage_(std::move(value)) {}
	RpcResult(RpcError err) noexcept : storage_(std::move(err)) {}
	RpcResult() noexcept
		requires std::is_same_v<T, Protocol::EmptyPayload>
		: storage_(Protocol::EmptyPayload{})
	{
	}

	explicit operator bool() const noexcept { return storage_.index() == 0; }
	bool has_value() const noexcept { return storage_.index() == 0; }

	T &operator*() & noexcept { return *std::get_if<0>(&storage_); }
	const T &operator*() const & noexcept { return *std::get_if<0>(&storage_); }
	T &&operator*() && noexcept { return std::move(*std::get_if<0>(&storage_)); }
	T *operator->() noexcept { return std::get_if<0>(&storage_); }
	const T *operator->() const noexcept { return std::get_if<0>(&storage_); }

	const RpcError &error() const & noexcept { return *std::get_if<1>(&storage_); }
	RpcError &&error() && noexcept { return std::move(*std::get_if<1>(&storage_)); }

private:
	std::variant<T, RpcError> storage_;
};

/// Optional session/request context passed only to typed handlers that request it.
struct RequestContext {
	const SessionPtr &session;
	RequestBatchExecutionType::RequestBatchExecutionType executionType = RequestBatchExecutionType::None;
	const Request &raw;
};

template <class ReqT>
inline RpcResult<OBSCanvasAutoRelease> TryAcquireCanvas(const ReqT &req)
{
	RequestStatus::RequestStatus statusCode = RequestStatus::Success;
	std::string comment;
	OBSCanvasAutoRelease canvas = AcquireCanvas(req, statusCode, comment);
	if (!canvas)
		return RpcError{statusCode, std::move(comment)};
	return canvas;
}

template <class ReqT>
inline RpcResult<OBSSourceAutoRelease> TryAcquireSource(const ReqT &req)
{
	RequestStatus::RequestStatus statusCode = RequestStatus::Success;
	std::string comment;
	OBSSourceAutoRelease source = AcquireSource(req, statusCode, comment);
	if (!source)
		return RpcError{statusCode, std::move(comment)};
	return source;
}

template <class ReqT>
inline RpcResult<OBSSourceAutoRelease>
TryAcquireScene(const ReqT &req, ObsWebSocketSceneFilter filter = OBS_WEBSOCKET_SCENE_FILTER_SCENE_ONLY)
{
	RequestStatus::RequestStatus statusCode = RequestStatus::Success;
	std::string comment;
	OBSSourceAutoRelease scene = AcquireScene(req, statusCode, comment, filter);
	if (!scene)
		return RpcError{statusCode, std::move(comment)};
	return scene;
}

template <class ReqT>
inline RpcResult<OBSSceneAutoRelease>
TryAcquireScene2(const ReqT &req, ObsWebSocketSceneFilter filter = OBS_WEBSOCKET_SCENE_FILTER_SCENE_ONLY)
{
	RequestStatus::RequestStatus statusCode = RequestStatus::Success;
	std::string comment;
	OBSSceneAutoRelease scene = AcquireScene2(req, statusCode, comment, filter);
	if (!scene)
		return RpcError{statusCode, std::move(comment)};
	return scene;
}

template <class ReqT>
inline RpcResult<OBSSourceAutoRelease> TryAcquireInput(const ReqT &req)
{
	RequestStatus::RequestStatus statusCode = RequestStatus::Success;
	std::string comment;
	OBSSourceAutoRelease input = AcquireInput(req, statusCode, comment);
	if (!input)
		return RpcError{statusCode, std::move(comment)};
	return input;
}

template <class ReqT>
inline RpcResult<FilterPair> TryAcquireFilter(const ReqT &req)
{
	RequestStatus::RequestStatus statusCode = RequestStatus::Success;
	std::string comment;
	FilterPair pair = AcquireFilter(req, statusCode, comment);
	if (!pair.filter)
		return RpcError{statusCode, std::move(comment)};
	return pair;
}

template <class ReqT>
inline RpcResult<OBSSceneItemAutoRelease>
TryAcquireSceneItem(const ReqT &req, ObsWebSocketSceneFilter filter = OBS_WEBSOCKET_SCENE_FILTER_SCENE_ONLY)
{
	RequestStatus::RequestStatus statusCode = RequestStatus::Success;
	std::string comment;
	OBSSceneItemAutoRelease item = AcquireSceneItem(req, statusCode, comment, filter);
	if (!item)
		return RpcError{statusCode, std::move(comment)};
	return item;
}

template <class ReqT>
inline RpcResult<OBSOutputAutoRelease> TryAcquireOutput(const ReqT &req)
{
	RequestStatus::RequestStatus statusCode = RequestStatus::Success;
	std::string comment;
	OBSOutputAutoRelease output = AcquireOutput(req, statusCode, comment);
	if (!output)
		return RpcError{statusCode, std::move(comment)};
	return output;
}

} // namespace ObsWebSocket::Rpc
