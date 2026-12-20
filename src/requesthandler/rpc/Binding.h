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
#include <cstddef>
#include <cstdint>
#include <optional>
#include <string>
#include <string_view>
#include <tuple>
#include <type_traits>
#include <utility>

#include <rfl/StringLiteral.hpp>
#include <rfl/rpc/Types.hpp>

#include "BindingType.h"
#include "RpcResult.h"
#include "TypedRequest.h"

namespace ObsWebSocket::Rpc {

template <class Proc>
struct Of {};

/// Optional pre-parse guard tag. Define `Handle(PrecheckOf<Proc> [, const RequestContext &])`
/// returning `std::optional<RpcError>` when a handler must reject OBS state/execution preconditions
/// before request payload parsing runs.
template <class Proc>
struct PrecheckOf {};

/// Optional session/request context passed only to typed handlers that request it.
struct RequestContext {
	const SessionPtr &session;
	RequestBatchExecutionType::RequestBatchExecutionType executionType = RequestBatchExecutionType::None;
	const Request &raw;
	/// Out-of-band SerialFrame batch sleep hint populated only by mutable `RequestContext &` handlers (e.g. `Sleep`).
	std::size_t sleepFrames = 0;
};

namespace detail {

template <class Proc>
consteval void MissingHandler()
{
	static_assert(!sizeof(Proc),
		      "Missing OBS handler: define RpcResult<Proc::Success> or Proc::Success "
		      "Handle(Of<Proc>, [const Proc::Payload&], [const RequestContext& | RequestContext&])");
}

template <class Proc, class Actual>
consteval void CheckTypedReturn()
{
	static_assert(std::is_same_v<Actual, RpcResult<typename Proc::Success>> ||
			      std::is_same_v<Actual, typename Proc::Success>,
		      "Typed OBS Handle(Of<Proc>, ...) must return RpcResult<Proc::Success> or Proc::Success");
}

template <class Group>
consteval bool HasDuplicateProcedureName() noexcept
{
	constexpr std::size_t kN = std::tuple_size_v<Group>;
	if constexpr (kN < 2) {
		return false;
	} else {
		constexpr auto names = []<class... Procs>(std::type_identity<std::tuple<Procs...>>) consteval {
			return std::array<std::string_view, kN>{Procs::name.string_view()...};
		}(std::type_identity<Group>{});
		for (std::size_t i = 0; i < kN; ++i) {
			for (std::size_t j = i + 1; j < kN; ++j) {
				if (names[i] == names[j])
					return true;
			}
		}
		return false;
	}
}

#if defined(__GNUC__) || defined(__clang__)
#define OBS_WS_COLD_NOINLINE __attribute__((cold, noinline))
#else
#define OBS_WS_COLD_NOINLINE
#endif

OBS_WS_COLD_NOINLINE RequestResult MakeParseErrorResult(bool hasRequestData, const rfl::Error &err,
							std::string_view rawRequestData);

#undef OBS_WS_COLD_NOINLINE

template <class SuccessT>
inline RequestResult EncodeTypedOutcome(RpcResult<SuccessT> &&outcome)
{
	if constexpr (std::is_same_v<SuccessT, Protocol::EmptyPayload>) {
		return FinishEmptyOutcome(std::move(outcome));
	} else {
		if (!outcome) [[unlikely]]
			return FinishErrorOutcome(std::move(outcome).error());
		return MakeResponse(*outcome);
	}
}

template <class Proc, class Call, class... Args>
inline RequestResult InvokeTyped(RequestContext &context, const Args &...args)
{
	using Tag = Of<Proc>;
	using Success = typename Proc::Success;
	auto invokeAndEncode = [&](auto &&...callArgs) -> RequestResult {
		using Actual = decltype(Call{}(Tag{}, std::forward<decltype(callArgs)>(callArgs)...));
		CheckTypedReturn<Proc, Actual>();
		if constexpr (std::is_same_v<Actual, RpcResult<Success>>) {
			return EncodeTypedOutcome(Call{}(Tag{}, std::forward<decltype(callArgs)>(callArgs)...));
		} else if constexpr (std::is_same_v<Actual, Success>) {
			if constexpr (std::is_same_v<Success, Protocol::EmptyPayload>) {
				Call{}(Tag{}, std::forward<decltype(callArgs)>(callArgs)...);
				return RequestResult::Success();
			} else {
				return MakeResponse(Call{}(Tag{}, std::forward<decltype(callArgs)>(callArgs)...));
			}
		} else {
			return RequestResult::Error(RequestStatus::RequestProcessingFailed);
		}
	};
	if constexpr (requires { Call{}(Tag{}, args..., std::as_const(context)); }) {
		return invokeAndEncode(args..., std::as_const(context));
	} else if constexpr (requires { Call{}(Tag{}, args..., context); }) {
		RequestResult res = invokeAndEncode(args..., context);
		if (res.StatusCode == RequestStatus::Success && context.sleepFrames != 0) [[unlikely]]
			res.SleepFrames = context.sleepFrames;
		return res;
	} else if constexpr (requires { Call{}(Tag{}, args...); }) {
		return invokeAndEncode(args...);
	} else {
		MissingHandler<Proc>();
		return RequestResult::Error(RequestStatus::RequestProcessingFailed);
	}
}

template <class Category, std::size_t Index, class Call>
RequestResult Dispatch(const Request &request, const SessionPtr &session)
{
	using Proc = std::tuple_element_t<Index, typename Category::Procedures>;
	using Params = typename Proc::Payload;
	RequestContext context{session, request.ExecutionType, request};
	if constexpr (requires { Call{}(PrecheckOf<Proc>{}, std::as_const(context)); }) {
		static_assert(std::is_same_v<decltype(Call{}(PrecheckOf<Proc>{}, std::as_const(context))), std::optional<RpcError>>,
			      "OBS Handle(PrecheckOf<Proc>, const RequestContext&) must return std::optional<RpcError>");
		if (auto err = Call{}(PrecheckOf<Proc>{}, std::as_const(context))) [[unlikely]]
			return FinishErrorOutcome(std::move(*err));
	} else if constexpr (requires { Call{}(PrecheckOf<Proc>{}); }) {
		static_assert(std::is_same_v<decltype(Call{}(PrecheckOf<Proc>{})), std::optional<RpcError>>,
			      "OBS Handle(PrecheckOf<Proc>) must return std::optional<RpcError>");
		if (auto err = Call{}(PrecheckOf<Proc>{})) [[unlikely]]
			return FinishErrorOutcome(std::move(*err));
	}
	if constexpr (std::is_same_v<Params, Protocol::EmptyPayload>) {
		return InvokeTyped<Proc, Call>(context);
	} else {
		const std::string_view payload =
			Protocol::SelectObjectRequestPayload(request.HasRequestData, request.RequestDataRaw);
		auto params = rfl::json::read<Params, rfl::EnumNamesOnly>(payload);
		if (!params) [[unlikely]]
			return MakeParseErrorResult(request.HasRequestData, params.error(), request.RequestDataRaw);
		return InvokeTyped<Proc, Call>(context, *params);
	}
}

// Keep the full procedure schema type out of linker symbols, pack category
// wire names and 1-byte lengths into pure `.rodata` (zero name-pointer PIE
// relocations), and export a flat handler pointer table.
template <class Category, class Call, std::size_t... I>
BindingGroup Bind(Call, std::index_sequence<I...>)
{
	using Group = typename Category::Procedures;
	static_assert(!HasDuplicateProcedureName<Group>(), "Duplicate OBS request wire name in procedure group");
	static_assert(((std::tuple_element_t<I, Group>::name.string_view().size() <= 255) && ...),
		      "OBS request wire name exceeds uint8_t length");
	static constexpr auto names = (rfl::StringLiteral{""} + ... + std::tuple_element_t<I, Group>::name);
	static constexpr std::array<std::uint8_t, sizeof...(I)> nameLengths{
		static_cast<std::uint8_t>(std::tuple_element_t<I, Group>::name.string_view().size())...};
	static constexpr std::array<InvokeFn, sizeof...(I)> handlers{&Dispatch<Category, I, Call>...};
	return BindingGroup{names.string_view().data(), nameLengths.data(), handlers.data(), sizeof...(I)};
}

} // namespace detail
} // namespace ObsWebSocket::Rpc

// Resolve Handle(...) overloads locally after all category handlers have been declared.
#define OBS_BIND_CATEGORY(Category, ...)                                                        \
	ObsWebSocket::Rpc::BindingGroup Category##Bindings()                                      \
	{                                                                                         \
		struct Local {                                                                    \
			using Procedures = rfl::rpc::Group<__VA_ARGS__>;                          \
		};                                                                                \
		return ObsWebSocket::Rpc::detail::Bind<Local>(                                    \
			[](auto &&...args) -> decltype(Handle(std::forward<decltype(args)>(args)...)) { \
				return Handle(std::forward<decltype(args)>(args)...);              \
			},                                                                        \
			std::make_index_sequence<std::tuple_size_v<Local::Procedures>>{});        \
	}
