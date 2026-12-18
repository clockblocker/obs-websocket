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

#include "../ObsProtocolEnums.h"

namespace ObsWebSocket::Protocol {

/// Full transform and crop info returned by `GetSceneItemTransform`,
/// `GetSceneItemList`, and `SceneItemTransformChanged`.
struct SceneItemTransform {
	float sourceWidth = 0.0f;
	float sourceHeight = 0.0f;
	float positionX = 0.0f;
	float positionY = 0.0f;
	float rotation = 0.0f;
	float scaleX = 0.0f;
	float scaleY = 0.0f;
	float width = 0.0f;
	float height = 0.0f;
	uint32_t alignment = 0;
	ObsBoundsType boundsType = ObsBoundsType::OBS_BOUNDS_NONE;
	uint32_t boundsAlignment = 0;
	float boundsWidth = 0.0f;
	float boundsHeight = 0.0f;
	int cropLeft = 0;
	int cropRight = 0;
	int cropTop = 0;
	int cropBottom = 0;
	bool cropToBounds = false;
};

} // namespace ObsWebSocket::Protocol
