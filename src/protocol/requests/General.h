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
#include <optional>
#include <string>
#include <string_view>
#include <vector>

#include <rfl/Extend.hpp>
#include <rfl/SchemaName.hpp>

#include "../types/DynamicObject.h"
#include "../types/Stats.h"
#include "../types/StatsSession.h"
#include "../types/Ui.h"
#include "../types/Validation.h"

namespace ObsWebSocket::Protocol {

struct GetVersionResponse {
	std::string obsVersion;
	std::string obsWebSocketVersion;
	uint32_t rpcVersion = 1;
	std::vector<std::string> availableRequests;
	std::vector<std::string> supportedImageFormats;
	std::string platform;
	std::string platformDescription;
};

using GetStatsResponse = rfl::Extend<ObsStats, SessionMessageCounts>;

struct BroadcastCustomEventRequest {
	NonEmptyRawJsonObject eventData;
};

struct CallVendorRequestRequest {
	NonEmptyString vendorName;
	NonEmptyString requestType;
	std::optional<RawJsonObject> requestData;
};

struct CallVendorRequestResponse {
	std::string vendorName;
	std::string requestType;
	RawJsonObject responseData = MakeEmptyRawJsonObject();
};

struct GetHotkeyListResponse {
	std::vector<std::string> hotkeys;
};

struct TriggerHotkeyByNameRequest {
	NonEmptyString hotkeyName;
	std::optional<NonEmptyString> contextName;
};

struct TriggerHotkeyByKeySequenceRequest {
	std::optional<NonEmptyString> keyId;
	std::optional<KeyModifiers> keyModifiers;
};

struct SleepRequest {
	std::optional<SleepMillis> sleepMillis;
	std::optional<SleepFrames> sleepFrames;
};

} // namespace ObsWebSocket::Protocol

namespace rfl {

// Co-located with the projected rfl::Extend alias so every TU (narrow or catalog) sees the same SchemaName.
template <>
struct SchemaName<ObsWebSocket::Protocol::GetStatsResponse> {
	static constexpr std::string_view value = "GetStatsResponse";
};

} // namespace rfl
