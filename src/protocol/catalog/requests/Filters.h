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

#include "../../procedures/Filters.h"
#include "../CatalogMeta.h"
#include "../SelectorProse.h"

namespace ObsWebSocket::Protocol {

consteval auto DescribeFields(DocFor<GetSourceFilterKindListResponse>)
{
	return rfl::doc({
		{.name = "sourceFilterKinds", .description = "Array of source filter kinds"},
	});
}

consteval auto DescribeFields(DocFor<GetSourceFilterListResponse>)
{
	return rfl::doc({
		{.name = "filters", .description = "Array of filters"},
	});
}

consteval auto DescribeFields(DocFor<GetSourceFilterDefaultSettingsRequest>)
{
	return rfl::doc({
		{.name = "filterKind", .description = "Filter kind to get the default settings for"},
	});
}

consteval auto DescribeFields(DocFor<GetSourceFilterDefaultSettingsResponse>)
{
	return rfl::doc({
		{.name = "defaultFilterSettings", .description = "Object of default settings for the filter kind"},
	});
}

consteval auto DescribeFields(DocFor<CreateSourceFilterRequest>)
{
	return rfl::doc({
		{.name = "sourceName", .description = "Name of the source to add the filter to"},
		{.name = "sourceUuid", .description = "UUID of the source to add the filter to"},
		{.name = "filterName", .description = "Name of the new filter to be created"},
		{.name = "filterKind", .description = "The kind of filter to be created"},
		{.name = "filterSettings", .description = "Settings object to initialize the filter with"},
	});
}

consteval auto DescribeFields(DocFor<SetSourceFilterNameRequest>)
{
	return rfl::doc({
		{.name = "filterName", .description = "Current name of the filter"},
		{.name = "newFilterName", .description = "New name for the filter"},
	});
}

consteval auto DescribeFields(DocFor<GetSourceFilterResponse>)
{
	return rfl::doc({
		{.name = "filterEnabled", .description = "Whether the filter is enabled"},
		{.name = "filterIndex", .description = "Index of the filter in the list, beginning at 0"},
		{.name = "filterKind", .description = "The kind of filter"},
		{.name = "filterSettings", .description = "Settings object associated with the filter"},
	});
}

consteval auto DescribeFields(DocFor<SetSourceFilterIndexRequest>)
{
	return rfl::doc({
		{.name = "filterIndex", .description = "New index position of the filter"},
	});
}

consteval auto DescribeFields(DocFor<SetSourceFilterSettingsRequest>)
{
	return rfl::doc({
		{.name = "filterName", .description = "Name of the filter to set the settings of"},
		{.name = "filterSettings", .description = "Object of settings to apply"},
		{.name = "overlay", .description = "True == apply the settings on top of existing ones, False == reset the input to its defaults, then apply settings."},
	});
}

consteval auto DescribeFields(DocFor<SetSourceFilterEnabledRequest>)
{
	return rfl::doc({
		{.name = "filterEnabled", .description = "New enable state of the filter"},
	});
}

template <>
struct RequestFieldDocOverrides<RemoveSourceFilterProc> {
	static constexpr std::array<rfl::FieldDoc, 1> fields = {{
		{.name = "filterName", .description = "Name of the filter to remove"},
	}};
};

template <>
struct RequestFieldDocOverrides<GetSourceFilterProc> {
	static constexpr std::array<rfl::FieldDoc, 2> fields = {{
		{.name = "sourceName", .description = "Name of the source"},
		{.name = "sourceUuid", .description = "UUID of the source"},
	}};
};

template <>
struct FieldCatalogExtras<CreateSourceFilterRequest> {
	static constexpr std::array<FieldCatalogExtra, 1> entries = {{
		{.wireName = "filterSettings", .optionalBehavior = "Default settings used"},
	}};
};

template <>
struct FieldCatalogExtras<SetSourceFilterIndexRequest> {
	static constexpr std::array<FieldCatalogExtra, 1> entries = {{
		{.wireName = "filterIndex", .hasRestrictionsOverride = true, .restrictionsOverride = ">= 0"},
	}};
};

template <>
struct FieldCatalogExtras<SetSourceFilterSettingsRequest> {
	static constexpr std::array<FieldCatalogExtra, 1> entries = {{
		{.wireName = "overlay", .optionalBehavior = "true"},
	}};
};

consteval ContractDoc Describe(DocFor<GetSourceFilterKindListProc>)
{
	return {.description = "Gets an array of all available source filter kinds.\n\nSimilar to `GetInputKindList`",
		.category = "filters", .complexity = 2, .initialVersion = "5.4.0"};
}

consteval ContractDoc Describe(DocFor<GetSourceFilterListProc>)
{
	return {.description = "Gets an array of all of a source's filters.",
		.category = "filters", .complexity = 2};
}

consteval ContractDoc Describe(DocFor<GetSourceFilterDefaultSettingsProc>)
{
	return {.description = "Gets the default settings for a filter kind.",
		.category = "filters", .complexity = 3};
}

consteval ContractDoc Describe(DocFor<CreateSourceFilterProc>)
{
	return {.description = "Creates a new filter, adding it to the specified source.",
		.category = "filters", .complexity = 3};
}

consteval ContractDoc Describe(DocFor<RemoveSourceFilterProc>)
{
	return {.description = "Removes a filter from a source.",
		.category = "filters", .complexity = 2};
}

consteval ContractDoc Describe(DocFor<SetSourceFilterNameProc>)
{
	return {.description = "Sets the name of a source filter (rename).",
		.category = "filters", .complexity = 2};
}

consteval ContractDoc Describe(DocFor<GetSourceFilterProc>)
{
	return {.description = "Gets the info for a specific source filter.",
		.category = "filters", .complexity = 2};
}

consteval ContractDoc Describe(DocFor<SetSourceFilterIndexProc>)
{
	return {.description = "Sets the index position of a filter on a source.",
		.category = "filters", .complexity = 3};
}

consteval ContractDoc Describe(DocFor<SetSourceFilterSettingsProc>)
{
	return {.description = "Sets the settings of a source filter.",
		.category = "filters", .complexity = 3};
}

consteval ContractDoc Describe(DocFor<SetSourceFilterEnabledProc>)
{
	return {.description = "Sets the enable state of a source filter.",
		.category = "filters", .complexity = 3};
}

} // namespace ObsWebSocket::Protocol
