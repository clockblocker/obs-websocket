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

#include "RequestResult.h"
#include "RpcResult.h"

RequestResult::RequestResult(RequestStatus::RequestStatus statusCode, std::string responseDataRaw, std::string comment)
	: StatusCode(statusCode),
	  ResponseDataRaw(std::move(responseDataRaw)),
	  Comment(std::move(comment)),
	  SleepFrames(0)
{
}

RequestResult RequestResult::Success(std::string responseDataRaw)
{
	return RequestResult(RequestStatus::Success, std::move(responseDataRaw), "");
}

RequestResult RequestResult::Error(RequestStatus::RequestStatus statusCode, std::string comment)
{
	return RequestResult(statusCode, {}, std::move(comment));
}

namespace ObsWebSocket::Rpc::detail {

RequestResult FinishErrorOutcome(RpcError &&err)
{
	return RequestResult::Error(err.statusCode, std::move(err.comment));
}

RequestResult FinishEmptyOutcome(RpcResult<Protocol::EmptyPayload> &&outcome)
{
	if (!outcome) [[unlikely]]
		return FinishErrorOutcome(std::move(outcome).error());
	return RequestResult::Success();
}

} // namespace ObsWebSocket::Rpc::detail
