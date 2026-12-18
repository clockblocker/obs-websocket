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

#include "../../events/Filters.h"
#include "../CatalogMeta.h"

namespace ObsWebSocket::Protocol {

consteval auto DescribeFields(DocFor<SourceFilterListReindexedEventData>)
{
	return rfl::doc({
		{.name = "sourceName", .description = "Name of the source"},
		{.name = "filters", .description = "Array of filter objects"},
	});
}

consteval auto DescribeFields(DocFor<SourceFilterCreatedEventData>)
{
	return rfl::doc({
		{.name = "sourceName", .description = "Name of the source the filter was added to"},
		{.name = "filterName", .description = "Name of the filter"},
		{.name = "filterKind", .description = "The kind of the filter"},
		{.name = "filterIndex", .description = "Index position of the filter"},
		{.name = "filterSettings", .description = "The settings configured to the filter when it was created"},
		{.name = "defaultFilterSettings", .description = "The default settings for the filter"},
	});
}

consteval auto DescribeFields(DocFor<SourceFilterRemovedEventData>)
{
	return rfl::doc({
		{.name = "sourceName", .description = "Name of the source the filter was on"},
		{.name = "filterName", .description = "Name of the filter"},
	});
}

consteval auto DescribeFields(DocFor<SourceFilterNameChangedEventData>)
{
	return rfl::doc({
		{.name = "sourceName", .description = "The source the filter is on"},
		{.name = "oldFilterName", .description = "Old name of the filter"},
		{.name = "filterName", .description = "New name of the filter"},
	});
}

consteval auto DescribeFields(DocFor<SourceFilterSettingsChangedEventData>)
{
	return rfl::doc({
		{.name = "sourceName", .description = "Name of the source the filter is on"},
		{.name = "filterName", .description = "Name of the filter"},
		{.name = "filterSettings", .description = "New settings object of the filter"},
	});
}

consteval auto DescribeFields(DocFor<SourceFilterEnableStateChangedEventData>)
{
	return rfl::doc({
		{.name = "sourceName", .description = "Name of the source the filter is on"},
		{.name = "filterName", .description = "Name of the filter"},
		{.name = "filterEnabled", .description = "Whether the filter is enabled"},
	});
}

consteval ContractDoc Describe(DocFor<SourceFilterListReindexedEvent>)
{
	return {.description = "A source's filter list has been reindexed.",
		.category = "filters", .complexity = 3};
}

consteval ContractDoc Describe(DocFor<SourceFilterCreatedEvent>)
{
	return {.description = "A filter has been added to a source.",
		.category = "filters", .complexity = 2};
}

consteval ContractDoc Describe(DocFor<SourceFilterRemovedEvent>)
{
	return {.description = "A filter has been removed from a source.",
		.category = "filters", .complexity = 2};
}

consteval ContractDoc Describe(DocFor<SourceFilterNameChangedEvent>)
{
	return {.description = "The name of a source filter has changed.",
		.category = "filters", .complexity = 2};
}

consteval ContractDoc Describe(DocFor<SourceFilterSettingsChangedEvent>)
{
	return {.description = "An source filter's settings have changed (been updated).",
		.category = "filters", .complexity = 3, .initialVersion = "5.4.0"};
}

consteval ContractDoc Describe(DocFor<SourceFilterEnableStateChangedEvent>)
{
	return {.description = "A source filter's enable state has changed.",
		.category = "filters", .complexity = 3};
}

} // namespace ObsWebSocket::Protocol
