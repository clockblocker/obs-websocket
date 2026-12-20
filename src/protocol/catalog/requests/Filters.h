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

#include "../../procedures/Filters.h"
#include "../CatalogMeta.h"
#include "../SelectorProse.h"

namespace ObsWebSocket::Protocol {

struct FiltersRequestDocs {
	static constexpr auto entries = []() consteval {
		constexpr auto d = ObsCategoryBuilder("filters");
		return rfl::doc_section(
			d.proc<GetSourceFilterKindListProc>(
				{.description = "Gets an array of all available source filter kinds.\n\nSimilar to `GetInputKindList`", .complexity = 2, .initialVersion = "5.4.0"},
				rfl::resp_fields({
					{"sourceFilterKinds", "Array of source filter kinds"},
				})),
			d.proc<GetSourceFilterListProc>(
				{.description = "Gets an array of all of a source's filters.", .complexity = 2},
				rfl::resp_fields({
					{"filters", "Array of filters"},
				})),
			d.proc<GetSourceFilterDefaultSettingsProc>(
				{.description = "Gets the default settings for a filter kind.", .complexity = 3},
				rfl::req_fields({
					{"filterKind", "Filter kind to get the default settings for"},
				}),
				rfl::resp_fields({
					{"defaultFilterSettings", "Object of default settings for the filter kind"},
				})),
			d.proc<CreateSourceFilterProc>(
				{.description = "Creates a new filter, adding it to the specified source.", .complexity = 3},
				rfl::req_fields({
					{"sourceName", "Name of the source to add the filter to"},
					{"sourceUuid", "UUID of the source to add the filter to"},
					{"filterName", "Name of the new filter to be created"},
					{"filterKind", "The kind of filter to be created"},
					{"filterSettings", "Settings object to initialize the filter with"},
				}),
				d.req_extras({
					{.wireName = "filterSettings", .optionalBehavior = "Default settings used"},
				})),
			d.proc<RemoveSourceFilterProc>(
				{.description = "Removes a filter from a source.", .complexity = 2},
				rfl::req_overrides({
					{"filterName", "Name of the filter to remove"},
				})),
			d.proc<SetSourceFilterNameProc>(
				{.description = "Sets the name of a source filter (rename).", .complexity = 2},
				rfl::req_fields({
					{"filterName", "Current name of the filter"},
					{"newFilterName", "New name for the filter"},
				})),
			d.proc<GetSourceFilterProc>(
				{.description = "Gets the info for a specific source filter.", .complexity = 2},
				rfl::resp_fields({
					{"filterEnabled", "Whether the filter is enabled"},
					{"filterIndex", "Index of the filter in the list, beginning at 0"},
					{"filterKind", "The kind of filter"},
					{"filterSettings", "Settings object associated with the filter"},
				}),
				rfl::req_overrides({
					{"sourceName", "Name of the source"},
					{"sourceUuid", "UUID of the source"},
				})),
			d.proc<SetSourceFilterIndexProc>(
				{.description = "Sets the index position of a filter on a source.", .complexity = 3},
				rfl::req_fields({
					{"filterIndex", "New index position of the filter"},
				}),
				d.req_extras({
					{.wireName = "filterIndex", .hasRestrictionsOverride = true, .restrictionsOverride = ">= 0"},
				})),
			d.proc<SetSourceFilterSettingsProc>(
				{.description = "Sets the settings of a source filter.", .complexity = 3},
				rfl::req_fields({
					{"filterName", "Name of the filter to set the settings of"},
					{"filterSettings", "Object of settings to apply"},
					{"overlay", "True == apply the settings on top of existing ones, False == reset the input to its defaults, then apply settings."},
				}),
				d.req_extras({
					{.wireName = "overlay", .optionalBehavior = "true"},
				})),
			d.proc<SetSourceFilterEnabledProc>(
				{.description = "Sets the enable state of a source filter.", .complexity = 3},
				rfl::req_fields({
					{"filterEnabled", "New enable state of the filter"},
				})));
	}();
};

} // namespace ObsWebSocket::Protocol
