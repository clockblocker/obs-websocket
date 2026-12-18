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

#include <rfl/Partial.hpp>
#include <rfl/WireMetadata.hpp>

namespace ObsWebSocket::Protocol {

struct InputEntry {
	std::string inputName;
	std::string inputUuid;
	std::string inputKind;
	std::string unversionedInputKind;
	uint32_t inputKindCaps = 0;
};

/// Audio tracks map (`{"1": bool, ..., "6": bool}`) using wire-only
/// `rfl::WireMetadata` renames (prose lives in exporter-only `catalog/CommonProse.h`).
struct InputAudioTracks {
	bool track1 = false;
	bool track2 = false;
	bool track3 = false;
	bool track4 = false;
	bool track5 = false;
	bool track6 = false;
};

/// Nullable audio track patch accepted by `SetInputAudioTracks`.
struct InputAudioTracksPatch {
	std::optional<bool> track1;
	std::optional<bool> track2;
	std::optional<bool> track3;
	std::optional<bool> track4;
	std::optional<bool> track5;
	std::optional<bool> track6;
};

} // namespace ObsWebSocket::Protocol

namespace rfl {

template <>
struct WireMetadata<ObsWebSocket::Protocol::InputAudioTracks> {
	static constexpr std::array<FieldWireMeta, 6> fields = {{
		{.name = "track1", .rename = "1"},
		{.name = "track2", .rename = "2"},
		{.name = "track3", .rename = "3"},
		{.name = "track4", .rename = "4"},
		{.name = "track5", .rename = "5"},
		{.name = "track6", .rename = "6"},
	}};
};

template <>
struct WireMetadata<ObsWebSocket::Protocol::InputAudioTracksPatch> {
	static constexpr std::array<FieldWireMeta, 6> fields = {{
		{.name = "track1", .rename = "1"},
		{.name = "track2", .rename = "2"},
		{.name = "track3", .rename = "3"},
		{.name = "track4", .rename = "4"},
		{.name = "track5", .rename = "5"},
		{.name = "track6", .rename = "6"},
	}};
};

} // namespace rfl

namespace ObsWebSocket::Protocol {

/// Strict omittable projection of `InputAudioTracks` via `rfl::Partial` (rejects null),
/// declared after `rfl::WireMetadata<InputAudioTracks>` so `"1".."6"` wire renames propagate.
using StrictInputAudioTracksPatch = rfl::Partial<InputAudioTracks>;

} // namespace ObsWebSocket::Protocol
