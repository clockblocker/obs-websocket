/*
obs-websocket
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

#include "Request.h"
#include "../../protocol/RawJsonHelpers.h"

struct RequestBatchRequest : Request {
	RequestBatchRequest(std::string requestType, std::string requestDataRaw,
			    RequestBatchExecutionType::RequestBatchExecutionType executionType,
			    std::string inputVariablesRaw = {}, std::string outputVariablesRaw = {});

	bool HasInputVariables() const noexcept
	{
		return ObsWebSocket::Protocol::IsRawJsonObject(InputVariablesRaw) &&
		       !ObsWebSocket::Protocol::IsRawJsonEmptyObject(InputVariablesRaw);
	}

	bool HasOutputVariables() const noexcept
	{
		return ObsWebSocket::Protocol::IsRawJsonObject(OutputVariablesRaw) &&
		       !ObsWebSocket::Protocol::IsRawJsonEmptyObject(OutputVariablesRaw);
	}

	std::string InputVariablesRaw;
	std::string OutputVariablesRaw;
};
