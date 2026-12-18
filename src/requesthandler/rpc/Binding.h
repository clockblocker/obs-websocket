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
#include <span>
#include <string>
#include <string_view>
#include <tuple>
#include <type_traits>
#include <utility>

#include <rfl/StringLiteral.hpp>
#include <rfl/rpc/Types.hpp>

#include "BindingType.h"
#include "RpcResult.h"

namespace ObsWebSocket::Rpc {

template <class Proc>
struct Of {};

namespace detail {

template <class Proc>
consteval void MissingHandler()
{
	static_assert(!sizeof(Proc),
		      "Missing OBS handler: define Handle(Of<Proc>, const Request& [, const SessionPtr&]) "
		      "or RpcResult<Proc::Success> Handle(Of<Proc>, [const Proc::Payload&], [RequestContext&])");
}

template <class Proc, class Actual, class Expected>
consteval void CheckTypedReturn()
{
	static_assert(std::is_same_v<Actual, Expected>,
		      "Typed OBS Handle(Of<Proc>, ...) must return RpcResult<Proc::Success>");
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

template <class SuccessT>
inline RequestResult EncodeTypedOutcome(RpcResult<SuccessT> &&outcome)
{
	if (!outcome) [[unlikely]] {
		const auto &err = outcome.error();
		return err.comment.empty() ? RequestResult::Error(err.statusCode)
					   : RequestResult::Error(err.statusCode, err.comment);
	}
	if constexpr (std::is_same_v<SuccessT, Protocol::EmptyPayload>) {
		return RequestResult::Success();
	} else {
		return MakeResponse(*outcome);
	}
}

template <class Proc, class Call, class... Args>
inline RequestResult InvokeTyped(RequestContext &context, const Args &...args)
{
	using Tag = Of<Proc>;
	using Expected = RpcResult<typename Proc::Success>;
	if constexpr (requires { Call{}(Tag{}, args..., context); }) {
		using Actual = decltype(Call{}(Tag{}, args..., context));
		CheckTypedReturn<Proc, Actual, Expected>();
		if constexpr (std::is_same_v<Actual, Expected>)
			return EncodeTypedOutcome(Call{}(Tag{}, args..., context));
		else
			return RequestResult::Error(RequestStatus::RequestProcessingFailed);
	} else if constexpr (requires { Call{}(Tag{}, args...); }) {
		using Actual = decltype(Call{}(Tag{}, args...));
		CheckTypedReturn<Proc, Actual, Expected>();
		if constexpr (std::is_same_v<Actual, Expected>)
			return EncodeTypedOutcome(Call{}(Tag{}, args...));
		else
			return RequestResult::Error(RequestStatus::RequestProcessingFailed);
	} else {
		MissingHandler<Proc>();
		return RequestResult::Error(RequestStatus::RequestProcessingFailed);
	}
}

template <class Category, std::size_t Index, class Call>
RequestResult Dispatch(const Request &request, const SessionPtr &session)
{
	using Proc = std::tuple_element_t<Index, typename Category::Procedures>;
	if constexpr (requires { Call{}(Of<Proc>{}, request, session); }) {
		return Call{}(Of<Proc>{}, request, session);
	} else if constexpr (requires { Call{}(Of<Proc>{}, request); }) {
		return Call{}(Of<Proc>{}, request);
	} else {
		using Params = typename Proc::Payload;
		RequestContext context{session, request.ExecutionType, request};
		if constexpr (std::is_same_v<Params, Protocol::EmptyPayload>) {
			return InvokeTyped<Proc, Call>(context);
		} else {
			RequestStatus::RequestStatus code = RequestStatus::Success;
			std::string comment;
			auto params = ParseRequest<Params>(request, code, comment);
			if (!params) [[unlikely]]
				return RequestResult::Error(code, std::move(comment));
			return InvokeTyped<Proc, Call>(context, *params);
		}
	}
}

// Keep the full procedure schema type out of linker symbols and pack category
// wire names into a single static constexpr buffer per category TU.
template <class Category, class Call, std::size_t... I>
std::span<const Binding> Bind(Call, std::index_sequence<I...>)
{
	using Group = typename Category::Procedures;
	static_assert(!HasDuplicateProcedureName<Group>(), "Duplicate OBS request wire name in procedure group");
	static constexpr auto names = (rfl::StringLiteral{""} + ... + std::tuple_element_t<I, Group>::name);
	static constexpr auto entries = [] {
		auto rest = names.string_view();
		auto take = [&](std::size_t n) {
			auto name = rest.substr(0, n);
			rest.remove_prefix(n);
			return name;
		};
		return std::array<Binding, sizeof...(I)>{{
			Binding{take(std::tuple_element_t<I, Group>::name.string_view().size()),
				&Dispatch<Category, I, Call>}...}};
	}();
	return entries;
}

} // namespace detail
} // namespace ObsWebSocket::Rpc

// Resolve Handle(...) overloads locally after all category handlers have been declared.
#define OBS_BIND_CATEGORY(Category, ...)                                                        \
	std::span<const ObsWebSocket::Rpc::Binding> Category##Bindings()                          \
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
