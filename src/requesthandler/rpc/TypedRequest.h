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
#include <string_view>

#include <rfl/Result.hpp>

#include "Request.h"
#include "RequestResult.h"
#include "../../protocol/RequestCodecCore.h"

namespace ObsWebSocket::Rpc {

/// Parses and validates `request.RequestDataRaw` directly into typed C++ DTO `ReqT`
/// using reflect-cpp's native zero-DOM JSON reader (no runtime yyjson, no DOM copy,
/// no intermediate std::optional<ReqT> move/wrapper).
template <class ReqT, class... Ps>
inline rfl::Result<ReqT> ParseRequest(const Request &request, RequestStatus::RequestStatus &statusCode, std::string &comment)
{
	const std::string_view payload =
		Protocol::SelectObjectRequestPayload(request.HasRequestData, request.RequestDataRaw);
	auto parsed = rfl::json::read<ReqT, rfl::EnumNamesOnly, Ps...>(payload);
	if (!parsed) [[unlikely]] {
		Protocol::PopulateParseRequestError(request.HasRequestData, parsed.error(), request.RequestDataRaw, statusCode,
						    comment);
	}
	return parsed;
}

/// Serializes typed C++ response DTO `RespT` directly into a compact JSON string
/// via reflect-cpp's native zero-DOM JSON writer.
template <class RespT, class... Ps>
inline RequestResult MakeResponse(const RespT &resp)
{
	return RequestResult::Success(rfl::json::write<Ps...>(resp));
}

} // namespace ObsWebSocket::Rpc
