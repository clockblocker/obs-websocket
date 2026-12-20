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

#include "../../events/Config.h"
#include "../CatalogMeta.h"

namespace ObsWebSocket::Protocol {

struct ConfigEventDocs {
	static constexpr auto entries = []() consteval {
		constexpr auto d = ObsCategoryBuilder("config");
		return rfl::doc_section(
			d.proc<CurrentSceneCollectionChangingEvent>(
				{.description = "The current scene collection has begun changing.\n\nNote: We recommend using this event to trigger a pause of all polling requests, as performing any requests during a\nscene collection change is considered undefined behavior and can cause crashes!"},
				rfl::data_fields({
					{"sceneCollectionName", "Name of the current scene collection"},
				})),
			d.proc<CurrentSceneCollectionChangedEvent>(
				{.description = "The current scene collection has changed.\n\nNote: If polling has been paused during `CurrentSceneCollectionChanging`, this is the que to restart polling."},
				rfl::data_fields({
					{"sceneCollectionName", "Name of the new scene collection"},
				})),
			d.proc<SceneCollectionListChangedEvent>(
				{.description = "The scene collection list has changed."},
				rfl::data_fields({
					{"sceneCollections", "Updated list of scene collections"},
				})),
			d.proc<CurrentProfileChangingEvent>(
				{.description = "The current profile has begun changing."},
				rfl::data_fields({
					{"profileName", "Name of the current profile"},
				})),
			d.proc<CurrentProfileChangedEvent>(
				{.description = "The current profile has changed."},
				rfl::data_fields({
					{"profileName", "Name of the new profile"},
				})),
			d.proc<ProfileListChangedEvent>(
				{.description = "The profile list has changed."},
				rfl::data_fields({
					{"profiles", "Updated list of profiles"},
				})));
	}();
};

} // namespace ObsWebSocket::Protocol
