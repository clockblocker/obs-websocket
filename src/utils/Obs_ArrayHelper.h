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

#include <string>
#include <vector>
#include <obs.hpp>

namespace ObsWebSocket::Protocol {
struct SceneEntry;
struct SceneItemEntry;
struct InputEntry;
struct ListPropertyItem;
struct SceneTransitionEntry;
struct SourceFilterEntry;
struct OutputEntry;
} // namespace ObsWebSocket::Protocol

namespace Utils {
	namespace Obs {
		namespace ArrayHelper {
			std::vector<std::string> GetSceneCollectionList();
			std::vector<std::string> GetProfileList();
			std::vector<obs_hotkey_t *> GetHotkeyList();
			std::vector<std::string> GetHotkeyNameList();
			std::vector<ObsWebSocket::Protocol::SceneEntry> GetSceneList();
			std::vector<ObsWebSocket::Protocol::SceneEntry> GetCanvasSceneList(obs_canvas_t *canvas);
			std::vector<std::string> GetCanvasGroupList(obs_canvas_t *canvas);
			std::vector<ObsWebSocket::Protocol::SceneItemEntry> GetSceneItemList(obs_scene_t *scene);
			std::vector<ObsWebSocket::Protocol::InputEntry> GetInputList(std::string inputKind = "");
			std::vector<std::string> GetInputKindList(bool unversioned = false, bool includeDisabled = false);
			std::vector<ObsWebSocket::Protocol::ListPropertyItem> GetListPropertyItems(obs_property_t *property);
			std::vector<std::string> GetTransitionKindList();
			std::vector<ObsWebSocket::Protocol::SceneTransitionEntry> GetSceneTransitionList();
			std::vector<ObsWebSocket::Protocol::SourceFilterEntry> GetSourceFilterList(obs_source_t *source);
			std::vector<std::string> GetFilterKindList();
			std::vector<ObsWebSocket::Protocol::OutputEntry> GetOutputList();
		}
	}
}
