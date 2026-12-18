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

#include <rfl/rpc/Types.hpp>

#include "../requests/Filters.h"
#include "../types/EmptyPayload.h"

namespace ObsWebSocket::Protocol {

using GetSourceFilterKindListProc = rfl::rpc::Procedure<"GetSourceFilterKindList", EmptyPayload, GetSourceFilterKindListResponse>;
using GetSourceFilterListProc = rfl::rpc::Procedure<"GetSourceFilterList", GetSourceFilterListRequest, GetSourceFilterListResponse>;
using GetSourceFilterDefaultSettingsProc = rfl::rpc::Procedure<"GetSourceFilterDefaultSettings", GetSourceFilterDefaultSettingsRequest, GetSourceFilterDefaultSettingsResponse>;
using CreateSourceFilterProc = rfl::rpc::Procedure<"CreateSourceFilter", CreateSourceFilterRequest, EmptyPayload>;
using RemoveSourceFilterProc = rfl::rpc::Procedure<"RemoveSourceFilter", RemoveSourceFilterRequest, EmptyPayload>;
using SetSourceFilterNameProc = rfl::rpc::Procedure<"SetSourceFilterName", SetSourceFilterNameRequest, EmptyPayload>;
using GetSourceFilterProc = rfl::rpc::Procedure<"GetSourceFilter", GetSourceFilterRequest, GetSourceFilterResponse>;
using SetSourceFilterIndexProc = rfl::rpc::Procedure<"SetSourceFilterIndex", SetSourceFilterIndexRequest, EmptyPayload>;
using SetSourceFilterSettingsProc = rfl::rpc::Procedure<"SetSourceFilterSettings", SetSourceFilterSettingsRequest, EmptyPayload>;
using SetSourceFilterEnabledProc = rfl::rpc::Procedure<"SetSourceFilterEnabled", SetSourceFilterEnabledRequest, EmptyPayload>;

using FiltersRequestProcedures = rfl::rpc::Group<
	GetSourceFilterKindListProc,
	GetSourceFilterListProc,
	GetSourceFilterDefaultSettingsProc,
	CreateSourceFilterProc,
	RemoveSourceFilterProc,
	SetSourceFilterNameProc,
	GetSourceFilterProc,
	SetSourceFilterIndexProc,
	SetSourceFilterSettingsProc,
	SetSourceFilterEnabledProc
>;

} // namespace ObsWebSocket::Protocol
