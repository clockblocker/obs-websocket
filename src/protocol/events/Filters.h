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

#include <cstddef>
#include <string>
#include <vector>

#include "../EventRuntime.h"
#include "../types/DynamicObject.h"
#include "../types/Filters.h"

namespace ObsWebSocket::Protocol {

struct SourceFilterListReindexedEventData {
	std::string sourceName;
	std::vector<SourceFilterEntry> filters;
};

struct SourceFilterCreatedEventData {
	std::string sourceName;
	std::string filterName;
	std::string filterKind;
	size_t filterIndex = 0;
	RawJsonObject filterSettings = MakeEmptyRawJsonObject();
	RawJsonObject defaultFilterSettings = MakeEmptyRawJsonObject();
};

struct SourceFilterRemovedEventData {
	std::string sourceName;
	std::string filterName;
};

struct SourceFilterNameChangedEventData {
	std::string sourceName;
	std::string oldFilterName;
	std::string filterName;
};

struct SourceFilterSettingsChangedEventData {
	std::string sourceName;
	std::string filterName;
	RawJsonObject filterSettings = MakeEmptyRawJsonObject();
};

struct SourceFilterEnableStateChangedEventData {
	std::string sourceName;
	std::string filterName;
	bool filterEnabled = false;
};

using SourceFilterListReindexedEvent = EventProcedure<"SourceFilterListReindexed", SourceFilterListReindexedEventData>;
template <>
struct EventRuntimeInfo<SourceFilterListReindexedEvent> {
	static constexpr EventRuntimeMeta meta{
		.eventType = "SourceFilterListReindexed",
		.subscription = EventSubscription::Filters,
	};
};

using SourceFilterCreatedEvent = EventProcedure<"SourceFilterCreated", SourceFilterCreatedEventData>;
template <>
struct EventRuntimeInfo<SourceFilterCreatedEvent> {
	static constexpr EventRuntimeMeta meta{
		.eventType = "SourceFilterCreated",
		.subscription = EventSubscription::Filters,
	};
};

using SourceFilterRemovedEvent = EventProcedure<"SourceFilterRemoved", SourceFilterRemovedEventData>;
template <>
struct EventRuntimeInfo<SourceFilterRemovedEvent> {
	static constexpr EventRuntimeMeta meta{
		.eventType = "SourceFilterRemoved",
		.subscription = EventSubscription::Filters,
	};
};

using SourceFilterNameChangedEvent = EventProcedure<"SourceFilterNameChanged", SourceFilterNameChangedEventData>;
template <>
struct EventRuntimeInfo<SourceFilterNameChangedEvent> {
	static constexpr EventRuntimeMeta meta{
		.eventType = "SourceFilterNameChanged",
		.subscription = EventSubscription::Filters,
	};
};

using SourceFilterSettingsChangedEvent = EventProcedure<"SourceFilterSettingsChanged", SourceFilterSettingsChangedEventData>;
template <>
struct EventRuntimeInfo<SourceFilterSettingsChangedEvent> {
	static constexpr EventRuntimeMeta meta{
		.eventType = "SourceFilterSettingsChanged",
		.subscription = EventSubscription::Filters,
	};
};

using SourceFilterEnableStateChangedEvent = EventProcedure<"SourceFilterEnableStateChanged", SourceFilterEnableStateChangedEventData>;
template <>
struct EventRuntimeInfo<SourceFilterEnableStateChangedEvent> {
	static constexpr EventRuntimeMeta meta{
		.eventType = "SourceFilterEnableStateChanged",
		.subscription = EventSubscription::Filters,
	};
};

} // namespace ObsWebSocket::Protocol
