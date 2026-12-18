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

#include <rfl/Present.hpp>

namespace ObsWebSocket::Protocol {

/// Video settings for a canvas (all 6 fields are present and nullable when
/// the canvas has no video info configured).
struct CanvasVideoSettings {
	rfl::Present<std::optional<uint32_t>> fpsNumerator;
	rfl::Present<std::optional<uint32_t>> fpsDenominator;
	rfl::Present<std::optional<uint32_t>> baseWidth;
	rfl::Present<std::optional<uint32_t>> baseHeight;
	rfl::Present<std::optional<uint32_t>> outputWidth;
	rfl::Present<std::optional<uint32_t>> outputHeight;
};

struct CanvasFlags {
	bool MAIN = false;
	bool ACTIVATE = false;
	bool MIX_AUDIO = false;
	bool SCENE_REF = false;
	bool EPHEMERAL = false;
};

struct CanvasEntry {
	std::string canvasName;
	std::string canvasUuid;
	CanvasFlags canvasFlags;
	CanvasVideoSettings canvasVideoSettings;
};

} // namespace ObsWebSocket::Protocol
