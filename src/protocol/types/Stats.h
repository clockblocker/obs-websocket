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

namespace ObsWebSocket::Protocol {

/// Core OBS statistics produced by `Utils::Obs::ObjectHelper::GetStats()`.
struct ObsStats {
	double cpuUsage = 0.0;
	double memoryUsage = 0.0;
	double availableDiskSpace = 0.0;
	double activeFps = 0.0;
	double averageFrameRenderTime = 0.0;
	uint32_t renderSkippedFrames = 0;
	uint32_t renderTotalFrames = 0;
	uint32_t outputSkippedFrames = 0;
	uint32_t outputTotalFrames = 0;
};

} // namespace ObsWebSocket::Protocol
