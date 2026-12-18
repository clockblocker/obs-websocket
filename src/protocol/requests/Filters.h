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

#include "../types/DynamicObject.h"
#include "../types/Filters.h"
#include "../types/Validation.h"

namespace ObsWebSocket::Protocol {

struct GetSourceFilterKindListResponse {
	std::vector<std::string> sourceFilterKinds;
};

struct GetSourceFilterListRequest {
	std::optional<NonEmptyString> canvasUuid;
	std::optional<NonEmptyString> sourceName;
	std::optional<NonEmptyString> sourceUuid;
};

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
	std::optional<NonEmptyString> canvasUuid;
	std::optional<NonEmptyString> sourceName;
	std::optional<NonEmptyString> sourceUuid;
	NonEmptyString filterName;
	NonEmptyString filterKind;
	std::optional<RawJsonObject> filterSettings;
};

struct RemoveSourceFilterRequest {
	std::optional<NonEmptyString> canvasUuid;
	std::optional<NonEmptyString> sourceName;
	std::optional<NonEmptyString> sourceUuid;
	NonEmptyString filterName;
};

struct SetSourceFilterNameRequest {
	std::optional<NonEmptyString> canvasUuid;
	std::optional<NonEmptyString> sourceName;
	std::optional<NonEmptyString> sourceUuid;
	NonEmptyString filterName;
	NonEmptyString newFilterName;
};

struct GetSourceFilterRequest {
	std::optional<NonEmptyString> canvasUuid;
	std::optional<NonEmptyString> sourceName;
	std::optional<NonEmptyString> sourceUuid;
	NonEmptyString filterName;
};

using GetSourceFilterResponse = SourceFilterDetail;

struct SetSourceFilterIndexRequest {
	std::optional<NonEmptyString> canvasUuid;
	std::optional<NonEmptyString> sourceName;
	std::optional<NonEmptyString> sourceUuid;
	NonEmptyString filterName;
	FilterIndex filterIndex;
};

struct SetSourceFilterSettingsRequest {
	std::optional<NonEmptyString> canvasUuid;
	std::optional<NonEmptyString> sourceName;
	std::optional<NonEmptyString> sourceUuid;
	NonEmptyString filterName;
	RawJsonObject filterSettings;
	std::optional<bool> overlay;
};

struct SetSourceFilterEnabledRequest {
	std::optional<NonEmptyString> canvasUuid;
	std::optional<NonEmptyString> sourceName;
	std::optional<NonEmptyString> sourceUuid;
	NonEmptyString filterName;
	bool filterEnabled = false;
};

} // namespace ObsWebSocket::Protocol
