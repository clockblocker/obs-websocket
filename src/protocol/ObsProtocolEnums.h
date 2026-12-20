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

// OBS-independent protocol enums shared between runtime helpers and
// src/protocol/ (C++ single source of truth for wire serialization + catalog).
// Intentionally free of reflect-cpp headers so pure domain DTOs and OBS
// helpers can depend on these enums without pulling in codec templates.

enum ObsOutputState {
	OBS_WEBSOCKET_OUTPUT_UNKNOWN,
	OBS_WEBSOCKET_OUTPUT_STARTING,
	OBS_WEBSOCKET_OUTPUT_STARTED,
	OBS_WEBSOCKET_OUTPUT_STOPPING,
	OBS_WEBSOCKET_OUTPUT_STOPPED,
	OBS_WEBSOCKET_OUTPUT_RECONNECTING,
	OBS_WEBSOCKET_OUTPUT_RECONNECTED,
	OBS_WEBSOCKET_OUTPUT_PAUSED,
	OBS_WEBSOCKET_OUTPUT_RESUMED,
};

enum ObsMediaInputAction {
	OBS_WEBSOCKET_MEDIA_INPUT_ACTION_NONE,
	OBS_WEBSOCKET_MEDIA_INPUT_ACTION_PLAY,
	OBS_WEBSOCKET_MEDIA_INPUT_ACTION_PAUSE,
	OBS_WEBSOCKET_MEDIA_INPUT_ACTION_STOP,
	OBS_WEBSOCKET_MEDIA_INPUT_ACTION_RESTART,
	OBS_WEBSOCKET_MEDIA_INPUT_ACTION_NEXT,
	OBS_WEBSOCKET_MEDIA_INPUT_ACTION_PREVIOUS,
};

namespace ObsWebSocket::Protocol {

// ============================================================================
// Wire-level string enum types mirroring libobs enums (OBS-header independent)
// ============================================================================

enum class ObsSourceType : uint8_t {
	OBS_SOURCE_TYPE_INPUT = 0,
	OBS_SOURCE_TYPE_FILTER = 1,
	OBS_SOURCE_TYPE_TRANSITION = 2,
	OBS_SOURCE_TYPE_SCENE = 3,
};

enum class ObsMonitoringType : uint8_t {
	OBS_MONITORING_TYPE_NONE = 0,
	OBS_MONITORING_TYPE_MONITOR_ONLY = 1,
	OBS_MONITORING_TYPE_MONITOR_AND_OUTPUT = 2,
};

enum class ObsMediaState : uint8_t {
	OBS_MEDIA_STATE_NONE = 0,
	OBS_MEDIA_STATE_PLAYING = 1,
	OBS_MEDIA_STATE_OPENING = 2,
	OBS_MEDIA_STATE_BUFFERING = 3,
	OBS_MEDIA_STATE_PAUSED = 4,
	OBS_MEDIA_STATE_STOPPED = 5,
	OBS_MEDIA_STATE_ENDED = 6,
	OBS_MEDIA_STATE_ERROR = 7,
};

enum class ObsBoundsType : uint8_t {
	OBS_BOUNDS_NONE = 0,
	OBS_BOUNDS_STRETCH = 1,
	OBS_BOUNDS_SCALE_INNER = 2,
	OBS_BOUNDS_SCALE_OUTER = 3,
	OBS_BOUNDS_SCALE_TO_WIDTH = 4,
	OBS_BOUNDS_SCALE_TO_HEIGHT = 5,
	OBS_BOUNDS_MAX_ONLY = 6,
};

enum class ObsBlendingType : uint8_t {
	OBS_BLEND_NORMAL = 0,
	OBS_BLEND_ADDITIVE = 1,
	OBS_BLEND_SUBTRACT = 2,
	OBS_BLEND_SCREEN = 3,
	OBS_BLEND_MULTIPLY = 4,
	OBS_BLEND_LIGHTEN = 5,
	OBS_BLEND_DARKEN = 6,
};

enum class ObsBlendingMethod : uint8_t {
	OBS_BLEND_METHOD_DEFAULT = 0,
	OBS_BLEND_METHOD_SRGB_OFF = 1,
};

enum class ObsDeinterlaceMode : uint8_t {
	OBS_DEINTERLACE_MODE_DISABLE = 0,
	OBS_DEINTERLACE_MODE_DISCARD = 1,
	OBS_DEINTERLACE_MODE_RETRO = 2,
	OBS_DEINTERLACE_MODE_BLEND = 3,
	OBS_DEINTERLACE_MODE_BLEND_2X = 4,
	OBS_DEINTERLACE_MODE_LINEAR = 5,
	OBS_DEINTERLACE_MODE_LINEAR_2X = 6,
	OBS_DEINTERLACE_MODE_YADIF = 7,
	OBS_DEINTERLACE_MODE_YADIF_2X = 8,
};

enum class ObsDeinterlaceFieldOrder : uint8_t {
	OBS_DEINTERLACE_FIELD_ORDER_TOP = 0,
	OBS_DEINTERLACE_FIELD_ORDER_BOTTOM = 1,
};

} // namespace ObsWebSocket::Protocol
