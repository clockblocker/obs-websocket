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

#include <string_view>

#include <rfl/SchemaName.hpp>

#include "Audio.h"
#include "Filters.h"
#include "ListProperty.h"
#include "Outputs.h"
#include "SceneItems.h"
#include "SceneTransform.h"
#include "Scenes.h"
#include "Stats.h"
#include "Transitions.h"
#include "Ui.h"
#include "Video.h"
#include "VolumeMeter.h"

namespace rfl {

template <> struct SchemaName<ObsWebSocket::Protocol::KeyModifiers> { static constexpr std::string_view value = "KeyModifiers"; };
template <> struct SchemaName<ObsWebSocket::Protocol::CanvasVideoSettings> { static constexpr std::string_view value = "CanvasVideoSettings"; };
template <> struct SchemaName<ObsWebSocket::Protocol::CanvasFlags> { static constexpr std::string_view value = "CanvasFlags"; };
template <> struct SchemaName<ObsWebSocket::Protocol::CanvasEntry> { static constexpr std::string_view value = "CanvasEntry"; };
template <> struct SchemaName<ObsWebSocket::Protocol::SceneEntry> { static constexpr std::string_view value = "SceneEntry"; };
template <> struct SchemaName<ObsWebSocket::Protocol::SceneItemTransform> { static constexpr std::string_view value = "SceneItemTransform"; };
template <> struct SchemaName<ObsWebSocket::Protocol::SceneItemTransformPatch> { static constexpr std::string_view value = "SceneItemTransformPatch"; };
template <> struct SchemaName<ObsWebSocket::Protocol::SceneItemEntry> { static constexpr std::string_view value = "SceneItemEntry"; };
template <> struct SchemaName<ObsWebSocket::Protocol::SceneItemBasic> { static constexpr std::string_view value = "SceneItemBasic"; };
template <> struct SchemaName<ObsWebSocket::Protocol::InputEntry> { static constexpr std::string_view value = "InputEntry"; };
template <> struct SchemaName<ObsWebSocket::Protocol::InputAudioTracks> { static constexpr std::string_view value = "InputAudioTracks"; };
template <> struct SchemaName<ObsWebSocket::Protocol::InputAudioTracksPatch> { static constexpr std::string_view value = "InputAudioTracksPatch"; };
template <> struct SchemaName<ObsWebSocket::Protocol::ListPropertyItem> { static constexpr std::string_view value = "ListPropertyItem"; };
template <> struct SchemaName<ObsWebSocket::Protocol::SceneTransitionEntry> { static constexpr std::string_view value = "SceneTransitionEntry"; };
template <> struct SchemaName<ObsWebSocket::Protocol::SourceFilterEntry> { static constexpr std::string_view value = "SourceFilterEntry"; };
template <> struct SchemaName<ObsWebSocket::Protocol::SourceFilterDetail> { static constexpr std::string_view value = "SourceFilterDetail"; };
template <> struct SchemaName<ObsWebSocket::Protocol::OutputFlags> { static constexpr std::string_view value = "OutputFlags"; };
template <> struct SchemaName<ObsWebSocket::Protocol::OutputEntry> { static constexpr std::string_view value = "OutputEntry"; };
template <> struct SchemaName<ObsWebSocket::Protocol::ObsStats> { static constexpr std::string_view value = "ObsStats"; };
template <> struct SchemaName<ObsWebSocket::Protocol::MonitorEntry> { static constexpr std::string_view value = "MonitorEntry"; };
template <> struct SchemaName<ObsWebSocket::Protocol::InputVolumeMeter> { static constexpr std::string_view value = "InputVolumeMeter"; };

} // namespace rfl
