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
#include <cstdint>
#include <optional>
#include <string>
#include <string_view>

#include <rfl/Pick.hpp>
#include <rfl/Present.hpp>
#include <rfl/SchemaName.hpp>

#include "../ObsProtocolEnums.h"
#include "SceneTransform.h"
#include "Validation.h"

namespace ObsWebSocket::Protocol {

/// Writable partial transform patch accepted by `SetSceneItemTransform`.
/// Uses `std::optional` so explicit `null` matches `Request::Contains` semantics
/// while present values are validated with exact OBS bounds.
struct SceneItemTransformPatch {
	std::optional<TransformPosition> positionX;
	std::optional<TransformPosition> positionY;
	std::optional<TransformRotation> rotation;
	std::optional<double> scaleX;
	std::optional<TransformPosition> scaleY;
	std::optional<uint32_t> alignment;
	std::optional<ObsBoundsType> boundsType;
	std::optional<uint32_t> boundsAlignment;
	std::optional<TransformBoundsDim> boundsWidth;
	std::optional<TransformBoundsDim> boundsHeight;
	std::optional<TransformCrop> cropLeft;
	std::optional<TransformCrop> cropRight;
	std::optional<TransformCrop> cropTop;
	std::optional<TransformCrop> cropBottom;
	std::optional<bool> cropToBounds;
};

/// Full scene item object returned by `GetSceneItemList` and `GetGroupSceneItemList`.
struct SceneItemEntry {
	int64_t sceneItemId = 0;
	size_t sceneItemIndex = 0;
	bool sceneItemEnabled = false;
	bool sceneItemLocked = false;
	SceneItemTransform sceneItemTransform;
	ObsBlendingType sceneItemBlendMode = ObsBlendingType::OBS_BLEND_NORMAL;
	ObsBlendingMethod sceneItemBlendMethod = ObsBlendingMethod::OBS_BLEND_METHOD_DEFAULT;
	std::string sourceName;
	std::string sourceUuid;
	ObsSourceType sourceType = ObsSourceType::OBS_SOURCE_TYPE_INPUT;
	rfl::Present<std::optional<std::string>> inputKind;
	rfl::Present<std::optional<bool>> isGroup;
};

/// Basic scene item projection (`{ sceneItemId, sceneItemIndex }`) used in
/// `SceneItemListReindexed` — derived directly from `SceneItemEntry` via `rfl::Pick`.
using SceneItemBasic = rfl::Pick<SceneItemEntry, "sceneItemId", "sceneItemIndex">;

} // namespace ObsWebSocket::Protocol

namespace rfl {

// Co-located with the projected rfl::Pick alias so every TU (narrow or catalog) sees the same SchemaName.
template <>
struct SchemaName<ObsWebSocket::Protocol::SceneItemBasic> {
	static constexpr std::string_view value = "SceneItemBasic";
};

} // namespace rfl
