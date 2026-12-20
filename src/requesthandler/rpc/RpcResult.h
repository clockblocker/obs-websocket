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
#include <memory>
#include <optional>
#include <string>
#include <string_view>
#include <type_traits>
#include <utility>

#include <obs.hpp>

#include "Request.h"
#include "RequestResult.h"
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
/// acquisition helpers. Uses a direct tagged union (rather than std::variant) to
/// avoid indirect __do_visit destruction tables and allow LLVM SROA across inlined
/// handler dispatch, and takes values by rvalue/in-place reference to avoid double moves.
template <class T>
class RpcResult {
public:
	using value_type = T;

	RpcResult(T &&value) noexcept(std::is_nothrow_move_constructible_v<T>) : hasValue_(true)
	{
		std::construct_at(&value_, std::move(value));
	}
	template <class... Args>
	explicit RpcResult(std::in_place_t, Args &&...args) noexcept(std::is_nothrow_constructible_v<T, Args...>)
		: hasValue_(true)
	{
		std::construct_at(&value_, std::forward<Args>(args)...);
	}
	RpcResult(RpcError &&err) noexcept : hasValue_(false) { std::construct_at(&error_, std::move(err)); }
	RpcResult() noexcept
		requires std::is_same_v<T, Protocol::EmptyPayload>
		: hasValue_(true)
	{
		std::construct_at(&value_);
	}

	RpcResult(RpcResult &&other) noexcept(std::is_nothrow_move_constructible_v<T>) : hasValue_(other.hasValue_)
	{
		if (hasValue_) [[likely]]
			std::construct_at(&value_, std::move(other.value_));
		else
			std::construct_at(&error_, std::move(other.error_));
	}

	RpcResult(const RpcResult &) = delete;
	RpcResult &operator=(const RpcResult &) = delete;
	RpcResult &operator=(RpcResult &&) = delete;

	~RpcResult()
	{
		if (hasValue_) [[likely]]
			std::destroy_at(&value_);
		else
			std::destroy_at(&error_);
	}

	explicit operator bool() const noexcept { return hasValue_; }
	bool has_value() const noexcept { return hasValue_; }

	T &operator*() & noexcept { return value_; }
	const T &operator*() const & noexcept { return value_; }
	T &&operator*() && noexcept { return std::move(value_); }
	T *operator->() noexcept { return &value_; }
	const T *operator->() const noexcept { return &value_; }

	const RpcError &error() const & noexcept { return error_; }
	RpcError &&error() && noexcept { return std::move(error_); }

private:
	union {
		T value_;
		RpcError error_;
	};
	bool hasValue_;
};

/// Extracts a borrowed `const std::string*` from an optional validated string.
template <class ValidatedStr>
inline const std::string *OptionalStringPtr(const std::optional<ValidatedStr> &opt) noexcept
{
	return opt.has_value() ? &opt->value() : nullptr;
}

namespace detail {

// Non-template out-of-line resource acquisition & outcome helpers (implemented
// in Request.cpp / RequestResult.cpp, keeping both TUs 100% reflect-cpp-free
// and avoiding per-DTO error-path boilerplate in every category handler).
RpcResult<OBSCanvasAutoRelease> TryAcquireCanvas(const std::string *canvasUuid);
RpcResult<OBSSourceAutoRelease> TryAcquireSource(const std::string *canvasUuid, const std::string *sourceName,
						 const std::string *sourceUuid, std::string_view canvasUuidKeyName,
						 std::string_view nameKeyName, std::string_view uuidKeyName);
RpcResult<OBSSourceAutoRelease> TryAcquireScene(const std::string *canvasUuid, const std::string *sceneName,
						const std::string *sceneUuid, ObsWebSocketSceneFilter filter);
RpcResult<OBSSceneAutoRelease> TryAcquireScene2(const std::string *canvasUuid, const std::string *sceneName,
						const std::string *sceneUuid, ObsWebSocketSceneFilter filter);
RpcResult<OBSSourceAutoRelease> TryAcquireInput(const std::string *canvasUuid, const std::string *inputName,
						const std::string *inputUuid, uint32_t requiredOutputFlags = 0,
						const char *missingFlagsComment = nullptr);
RpcResult<FilterPair> TryAcquireFilter(const std::string *canvasUuid, const std::string *sourceName,
				       const std::string *sourceUuid, const std::string &filterName);
RpcResult<OBSSceneItemAutoRelease> TryAcquireSceneItem(const std::string *canvasUuid, const std::string *sceneName,
						       const std::string *sceneUuid, int64_t sceneItemId,
						       ObsWebSocketSceneFilter filter);
RpcResult<OBSOutputAutoRelease> TryAcquireOutput(const std::string &outputName);

RequestResult FinishErrorOutcome(RpcError &&err);
RequestResult FinishEmptyOutcome(RpcResult<Protocol::EmptyPayload> &&outcome);

} // namespace detail

template <class ReqT>
inline RpcResult<OBSCanvasAutoRelease> TryAcquireCanvas(const ReqT &req)
{
	return detail::TryAcquireCanvas(OptionalStringPtr(req.canvasUuid));
}

inline RpcResult<OBSSourceAutoRelease> TryAcquireSource(const std::string *canvasUuid, const std::string *sourceName,
							const std::string *sourceUuid, std::string_view canvasUuidKeyName,
							std::string_view nameKeyName, std::string_view uuidKeyName)
{
	return detail::TryAcquireSource(canvasUuid, sourceName, sourceUuid, canvasUuidKeyName, nameKeyName, uuidKeyName);
}

template <class ReqT>
inline RpcResult<OBSSourceAutoRelease> TryAcquireSource(const ReqT &req)
{
	if constexpr (requires { req.source.value(); }) {
		return TryAcquireSource(req.source.value());
	} else if constexpr (requires { req.scene.value().canvasUuid; req.sourceName; req.sourceUuid; }) {
		return detail::TryAcquireSource(OptionalStringPtr(req.scene.value().canvasUuid),
						OptionalStringPtr(req.sourceName), OptionalStringPtr(req.sourceUuid),
						"canvasUuid", "sourceName", "sourceUuid");
	} else {
		return detail::TryAcquireSource(OptionalStringPtr(req.canvasUuid), OptionalStringPtr(req.sourceName),
						OptionalStringPtr(req.sourceUuid), "canvasUuid", "sourceName", "sourceUuid");
	}
}

template <class ReqT>
inline RpcResult<OBSSourceAutoRelease>
TryAcquireScene(const ReqT &req, ObsWebSocketSceneFilter filter = OBS_WEBSOCKET_SCENE_FILTER_SCENE_ONLY)
{
	if constexpr (requires { req.scene.value(); }) {
		return TryAcquireScene(req.scene.value(), filter);
	} else if constexpr (requires { req.canvasUuid; }) {
		return detail::TryAcquireScene(OptionalStringPtr(req.canvasUuid), OptionalStringPtr(req.sceneName),
					       OptionalStringPtr(req.sceneUuid), filter);
	} else {
		return detail::TryAcquireScene(nullptr, OptionalStringPtr(req.sceneName), OptionalStringPtr(req.sceneUuid),
					       filter);
	}
}

template <class ReqT>
inline RpcResult<OBSSceneAutoRelease>
TryAcquireScene2(const ReqT &req, ObsWebSocketSceneFilter filter = OBS_WEBSOCKET_SCENE_FILTER_SCENE_ONLY)
{
	if constexpr (requires { req.scene.value(); }) {
		return TryAcquireScene2(req.scene.value(), filter);
	} else if constexpr (requires { req.canvasUuid; }) {
		return detail::TryAcquireScene2(OptionalStringPtr(req.canvasUuid), OptionalStringPtr(req.sceneName),
						OptionalStringPtr(req.sceneUuid), filter);
	} else {
		return detail::TryAcquireScene2(nullptr, OptionalStringPtr(req.sceneName), OptionalStringPtr(req.sceneUuid),
						filter);
	}
}

template <class ReqT>
inline RpcResult<OBSSourceAutoRelease> TryAcquireInputWithFlags(const ReqT &req, uint32_t requiredOutputFlags,
								const char *missingFlagsComment)
{
	if constexpr (requires { req.input.value(); }) {
		return TryAcquireInputWithFlags(req.input.value(), requiredOutputFlags, missingFlagsComment);
	} else if constexpr (requires { req.canvasUuid; }) {
		return detail::TryAcquireInput(OptionalStringPtr(req.canvasUuid), OptionalStringPtr(req.inputName),
					       OptionalStringPtr(req.inputUuid), requiredOutputFlags, missingFlagsComment);
	} else {
		return detail::TryAcquireInput(nullptr, OptionalStringPtr(req.inputName), OptionalStringPtr(req.inputUuid),
					       requiredOutputFlags, missingFlagsComment);
	}
}

template <class ReqT>
inline RpcResult<OBSSourceAutoRelease> TryAcquireInput(const ReqT &req)
{
	return TryAcquireInputWithFlags(req, 0, nullptr);
}

template <class ReqT>
inline RpcResult<OBSSourceAutoRelease> TryAcquireAudioInput(const ReqT &req)
{
	return TryAcquireInputWithFlags(req, OBS_SOURCE_AUDIO, "The specified input does not support audio.");
}

template <class ReqT>
inline RpcResult<OBSSourceAutoRelease> TryAcquireAsyncInput(const ReqT &req)
{
	return TryAcquireInputWithFlags(req, OBS_SOURCE_ASYNC, "The specified input is not async.");
}

template <class ReqT>
inline RpcResult<FilterPair> TryAcquireFilter(const ReqT &req)
{
	if constexpr (requires { req.filter.value(); }) {
		return TryAcquireFilter(req.filter.value());
	} else if constexpr (requires { req.source.value(); req.filterName; }) {
		return detail::TryAcquireFilter(OptionalStringPtr(req.source.value().canvasUuid),
						OptionalStringPtr(req.source.value().sourceName),
						OptionalStringPtr(req.source.value().sourceUuid), req.filterName.value());
	} else {
		return detail::TryAcquireFilter(OptionalStringPtr(req.canvasUuid), OptionalStringPtr(req.sourceName),
						OptionalStringPtr(req.sourceUuid), req.filterName.value());
	}
}

template <class ReqT>
inline RpcResult<OBSSceneItemAutoRelease>
TryAcquireSceneItem(const ReqT &req, ObsWebSocketSceneFilter filter = OBS_WEBSOCKET_SCENE_FILTER_SCENE_ONLY)
{
	if constexpr (requires { req.sceneItem.value(); }) {
		return TryAcquireSceneItem(req.sceneItem.value(), filter);
	} else {
		return detail::TryAcquireSceneItem(OptionalStringPtr(req.canvasUuid), OptionalStringPtr(req.sceneName),
						   OptionalStringPtr(req.sceneUuid), req.sceneItemId.value(), filter);
	}
}

template <class ReqT>
inline RpcResult<OBSOutputAutoRelease> TryAcquireOutput(const ReqT &req)
{
	if constexpr (requires { req.output.value(); }) {
		return TryAcquireOutput(req.output.value());
	} else {
		return detail::TryAcquireOutput(req.outputName.value());
	}
}

} // namespace ObsWebSocket::Rpc
