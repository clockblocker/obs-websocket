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
#include <string>

#include <rfl/WireMetadata.hpp>

namespace ObsWebSocket::Protocol {

// Uses wire-only rfl::WireMetadata renames so member names never collide with libobs
// C macros (`#define OBS_OUTPUT_VIDEO ...`, etc.).
struct OutputFlags {
	bool audio = false;
	bool video = false;
	bool encoded = false;
	bool multiTrack = false;
	bool service = false;
};

struct OutputEntry {
	std::string outputName;
	std::string outputKind;
	uint32_t outputWidth = 0;
	uint32_t outputHeight = 0;
	bool outputActive = false;
	OutputFlags outputFlags;
};

} // namespace ObsWebSocket::Protocol

namespace rfl {

template <>
struct WireMetadata<ObsWebSocket::Protocol::OutputFlags> {
	static constexpr std::array<FieldWireMeta, 5> fields = {{
		{.name = "audio", .rename = "OBS_OUTPUT_AUDIO"},
		{.name = "video", .rename = "OBS_OUTPUT_VIDEO"},
		{.name = "encoded", .rename = "OBS_OUTPUT_ENCODED"},
		{.name = "multiTrack", .rename = "OBS_OUTPUT_MULTI_TRACK"},
		{.name = "service", .rename = "OBS_OUTPUT_SERVICE"},
	}};
};

} // namespace rfl
