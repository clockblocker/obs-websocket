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
#include <vector>

#include <rfl/Flatten.hpp>
#include <rfl/rpc/Types.hpp>

#include "../types/DynamicObject.h"
#include "../types/EmptyPayload.h"
#include "../types/Filters.h"
#include "../types/Selectors.h"
#include "../types/Validation.h"

namespace ObsWebSocket::Protocol {

struct GetSourceFilterKindListResponse {
	std::vector<std::string> sourceFilterKinds;
};

using GetSourceFilterListRequest = SourceSelector;

struct GetSourceFilterListResponse {
	std::vector<SourceFilterEntry> filters;
};

struct GetSourceFilterDefaultSettingsRequest {
	NonEmptyString filterKind;
};

struct GetSourceFilterDefaultSettingsResponse {
	RawJsonObject defaultFilterSettings = MakeEmptyRawJsonObject();
};

struct CreateSourceFilterRequest {
	rfl::Flatten<SourceSelector> source;
	NonEmptyString filterName;
	NonEmptyString filterKind;
	std::optional<RawJsonObject> filterSettings;
};

using RemoveSourceFilterRequest = SourceFilterSelector;

struct SetSourceFilterNameRequest {
	rfl::Flatten<SourceFilterSelector> filter;
	NonEmptyString newFilterName;
};

using GetSourceFilterRequest = SourceFilterSelector;

using GetSourceFilterResponse = SourceFilterDetail;

struct SetSourceFilterIndexRequest {
	rfl::Flatten<SourceFilterSelector> filter;
	FilterIndex filterIndex;
};

struct SetSourceFilterSettingsRequest {
	rfl::Flatten<SourceFilterSelector> filter;
	RawJsonObject filterSettings;
	std::optional<bool> overlay;
};

struct SetSourceFilterEnabledRequest {
	rfl::Flatten<SourceFilterSelector> filter;
	bool filterEnabled = false;
};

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
