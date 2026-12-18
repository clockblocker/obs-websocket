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

#include <rfl/EnumNamesOnly.hpp>
#include <rfl/Result.hpp>
#include <rfl/json/read.hpp>
#include <rfl/json/write.hpp>

#include "../requesthandler/types/RequestStatus.h"
#include "EnumWireNames.h"
#include "RawJsonHelpers.h"

namespace ObsWebSocket::Protocol {

/// Returns the JSON payload slice to pass to `rfl::json::read`: `"{}"` when
/// absent, `rawRequestData` when it is a JSON object, or an empty invalid slice
/// when a supplied payload is non-object so every DTO and processor pack routes
/// through the single cold-path error mapper.
std::string_view SelectObjectRequestPayload(bool hasRequestData, std::string_view rawRequestData) noexcept;

/// Shared cold-path error populators (out-of-line in RequestCodec.cpp so
/// per-DTO ParseRequest templates stay compact without pulling in rfl::rpc
/// issue types or envelope definitions).
void PopulateNonObjectRequestError(RequestStatus::RequestStatus &statusCode, std::string &comment);
void PopulateParseRequestError(bool hasRequestData, const rfl::Error &err, std::string_view rawRequestData,
			       RequestStatus::RequestStatus &statusCode, std::string &comment);

} // namespace ObsWebSocket::Protocol
