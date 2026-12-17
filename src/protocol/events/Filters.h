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
#include <cstdint>
#include <optional>
#include <string>
#include <vector>

#include "../CommonTypes.h"
#include "../ContractMeta.h"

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

} // namespace ObsWebSocket::Protocol

namespace rfl {

template <>
struct Metadata<ObsWebSocket::Protocol::SourceFilterListReindexedEventData> {
	static constexpr std::array<FieldMeta, 2> fields = {{
		{.name = "sourceName", .description = "Name of the source"},
		{.name = "filters", .description = "Array of filter objects"},
	}};
};

template <>
struct Metadata<ObsWebSocket::Protocol::SourceFilterCreatedEventData> {
	static constexpr std::array<FieldMeta, 6> fields = {{
		{.name = "sourceName", .description = "Name of the source the filter was added to"},
		{.name = "filterName", .description = "Name of the filter"},
		{.name = "filterKind", .description = "The kind of the filter"},
		{.name = "filterIndex", .description = "Index position of the filter"},
		{.name = "filterSettings", .description = "The settings configured to the filter when it was created"},
		{.name = "defaultFilterSettings", .description = "The default settings for the filter"},
	}};
};

template <>
struct Metadata<ObsWebSocket::Protocol::SourceFilterRemovedEventData> {
	static constexpr std::array<FieldMeta, 2> fields = {{
		{.name = "sourceName", .description = "Name of the source the filter was on"},
		{.name = "filterName", .description = "Name of the filter"},
	}};
};

template <>
struct Metadata<ObsWebSocket::Protocol::SourceFilterNameChangedEventData> {
	static constexpr std::array<FieldMeta, 3> fields = {{
		{.name = "sourceName", .description = "The source the filter is on"},
		{.name = "oldFilterName", .description = "Old name of the filter"},
		{.name = "filterName", .description = "New name of the filter"},
	}};
};

template <>
struct Metadata<ObsWebSocket::Protocol::SourceFilterSettingsChangedEventData> {
	static constexpr std::array<FieldMeta, 3> fields = {{
		{.name = "sourceName", .description = "Name of the source the filter is on"},
		{.name = "filterName", .description = "Name of the filter"},
		{.name = "filterSettings", .description = "New settings object of the filter"},
	}};
};

template <>
struct Metadata<ObsWebSocket::Protocol::SourceFilterEnableStateChangedEventData> {
	static constexpr std::array<FieldMeta, 3> fields = {{
		{.name = "sourceName", .description = "Name of the source the filter is on"},
		{.name = "filterName", .description = "Name of the filter"},
		{.name = "filterEnabled", .description = "Whether the filter is enabled"},
	}};
};

template <> struct SchemaName<ObsWebSocket::Protocol::SourceFilterListReindexedEventData> { static constexpr std::string_view value = "SourceFilterListReindexedEventData"; };
template <> struct SchemaName<ObsWebSocket::Protocol::SourceFilterCreatedEventData> { static constexpr std::string_view value = "SourceFilterCreatedEventData"; };
template <> struct SchemaName<ObsWebSocket::Protocol::SourceFilterRemovedEventData> { static constexpr std::string_view value = "SourceFilterRemovedEventData"; };
template <> struct SchemaName<ObsWebSocket::Protocol::SourceFilterNameChangedEventData> { static constexpr std::string_view value = "SourceFilterNameChangedEventData"; };
template <> struct SchemaName<ObsWebSocket::Protocol::SourceFilterSettingsChangedEventData> { static constexpr std::string_view value = "SourceFilterSettingsChangedEventData"; };
template <> struct SchemaName<ObsWebSocket::Protocol::SourceFilterEnableStateChangedEventData> { static constexpr std::string_view value = "SourceFilterEnableStateChangedEventData"; };

} // namespace rfl

namespace ObsWebSocket::Protocol {

using SourceFilterListReindexedEvent = EventProcedure<"SourceFilterListReindexed", SourceFilterListReindexedEventData>;
template <>
struct EventContract<SourceFilterListReindexedEvent> {
	static constexpr EventContractMeta meta{
		.eventType = "SourceFilterListReindexed",
		.description = "A source's filter list has been reindexed.",
		.subscription = EventSubscription::Filters,
		.eventSubscriptionName = "Filters",
		.category = "filters",
		.complexity = 3,
		.initialVersion = "5.0.0",
		.rpcVersion = -1,
	};
};

using SourceFilterCreatedEvent = EventProcedure<"SourceFilterCreated", SourceFilterCreatedEventData>;
template <>
struct EventContract<SourceFilterCreatedEvent> {
	static constexpr EventContractMeta meta{
		.eventType = "SourceFilterCreated",
		.description = "A filter has been added to a source.",
		.subscription = EventSubscription::Filters,
		.eventSubscriptionName = "Filters",
		.category = "filters",
		.complexity = 2,
		.initialVersion = "5.0.0",
		.rpcVersion = -1,
	};
};

using SourceFilterRemovedEvent = EventProcedure<"SourceFilterRemoved", SourceFilterRemovedEventData>;
template <>
struct EventContract<SourceFilterRemovedEvent> {
	static constexpr EventContractMeta meta{
		.eventType = "SourceFilterRemoved",
		.description = "A filter has been removed from a source.",
		.subscription = EventSubscription::Filters,
		.eventSubscriptionName = "Filters",
		.category = "filters",
		.complexity = 2,
		.initialVersion = "5.0.0",
		.rpcVersion = -1,
	};
};

using SourceFilterNameChangedEvent = EventProcedure<"SourceFilterNameChanged", SourceFilterNameChangedEventData>;
template <>
struct EventContract<SourceFilterNameChangedEvent> {
	static constexpr EventContractMeta meta{
		.eventType = "SourceFilterNameChanged",
		.description = "The name of a source filter has changed.",
		.subscription = EventSubscription::Filters,
		.eventSubscriptionName = "Filters",
		.category = "filters",
		.complexity = 2,
		.initialVersion = "5.0.0",
		.rpcVersion = -1,
	};
};

using SourceFilterSettingsChangedEvent = EventProcedure<"SourceFilterSettingsChanged", SourceFilterSettingsChangedEventData>;
template <>
struct EventContract<SourceFilterSettingsChangedEvent> {
	static constexpr EventContractMeta meta{
		.eventType = "SourceFilterSettingsChanged",
		.description = "An source filter's settings have changed (been updated).",
		.subscription = EventSubscription::Filters,
		.eventSubscriptionName = "Filters",
		.category = "filters",
		.complexity = 3,
		.initialVersion = "5.4.0",
		.rpcVersion = -1,
	};
};

using SourceFilterEnableStateChangedEvent = EventProcedure<"SourceFilterEnableStateChanged", SourceFilterEnableStateChangedEventData>;
template <>
struct EventContract<SourceFilterEnableStateChangedEvent> {
	static constexpr EventContractMeta meta{
		.eventType = "SourceFilterEnableStateChanged",
		.description = "A source filter's enable state has changed.",
		.subscription = EventSubscription::Filters,
		.eventSubscriptionName = "Filters",
		.category = "filters",
		.complexity = 3,
		.initialVersion = "5.0.0",
		.rpcVersion = -1,
	};
};

} // namespace ObsWebSocket::Protocol
