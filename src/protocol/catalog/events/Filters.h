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

struct FiltersEventDocs {
	static constexpr auto entries = []() consteval {
		constexpr auto d = ObsCategoryBuilder("filters");
		return rfl::doc_section(
			d.proc<SourceFilterListReindexedEvent>(
				{.description = "A source's filter list has been reindexed.", .complexity = 3},
				rfl::data_fields({
					{"sourceName", "Name of the source"},
					{"filters", "Array of filter objects"},
				})),
			d.proc<SourceFilterCreatedEvent>(
				{.description = "A filter has been added to a source.", .complexity = 2},
				rfl::data_fields({
					{"sourceName", "Name of the source the filter was added to"},
					{"filterName", "Name of the filter"},
					{"filterKind", "The kind of the filter"},
					{"filterIndex", "Index position of the filter"},
					{"filterSettings", "The settings configured to the filter when it was created"},
					{"defaultFilterSettings", "The default settings for the filter"},
				})),
			d.proc<SourceFilterRemovedEvent>(
				{.description = "A filter has been removed from a source.", .complexity = 2},
				rfl::data_fields({
					{"sourceName", "Name of the source the filter was on"},
					{"filterName", "Name of the filter"},
				})),
			d.proc<SourceFilterNameChangedEvent>(
				{.description = "The name of a source filter has changed.", .complexity = 2},
				rfl::data_fields({
					{"sourceName", "The source the filter is on"},
					{"oldFilterName", "Old name of the filter"},
					{"filterName", "New name of the filter"},
				})),
			d.proc<SourceFilterSettingsChangedEvent>(
				{.description = "An source filter's settings have changed (been updated).", .complexity = 3, .initialVersion = "5.4.0"},
				rfl::data_fields({
					{"sourceName", "Name of the source the filter is on"},
					{"filterName", "Name of the filter"},
					{"filterSettings", "New settings object of the filter"},
				})),
			d.proc<SourceFilterEnableStateChangedEvent>(
				{.description = "A source filter's enable state has changed.", .complexity = 3},
				rfl::data_fields({
					{"sourceName", "Name of the source the filter is on"},
					{"filterName", "Name of the filter"},
					{"filterEnabled", "Whether the filter is enabled"},
				})));
	}();
};

} // namespace ObsWebSocket::Protocol
