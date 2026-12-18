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
#include <string_view>

#include <rfl/Omit.hpp>
#include <rfl/SchemaName.hpp>

#include "DynamicObject.h"

namespace ObsWebSocket::Protocol {

struct SourceFilterEntry {
	bool filterEnabled = false;
	size_t filterIndex = 0;
	std::string filterKind;
	std::string filterName;
	RawJsonObject filterSettings = MakeEmptyRawJsonObject();
};

/// Single-filter view derived from `SourceFilterEntry` via `rfl::Omit`.
using SourceFilterDetail = rfl::Omit<SourceFilterEntry, "filterName">;

} // namespace ObsWebSocket::Protocol

namespace rfl {

// Co-located with the projected rfl::Omit alias so every TU (narrow or catalog) sees the same SchemaName.
template <>
struct SchemaName<ObsWebSocket::Protocol::SourceFilterDetail> {
	static constexpr std::string_view value = "SourceFilterDetail";
};

} // namespace rfl
