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

#include "../../events/Ui.h"
#include "../CatalogMeta.h"

namespace ObsWebSocket::Protocol {

struct UiEventDocs {
	static constexpr auto entries = []() consteval {
		constexpr auto d = ObsCategoryBuilder("ui");
		return rfl::doc_section(
			d.proc<StudioModeStateChangedEvent>(
				{.description = "Studio mode has been enabled or disabled."},
				rfl::data_fields({
					{"studioModeEnabled", "True == Enabled, False == Disabled"},
				})),
			d.proc<ScreenshotSavedEvent>(
				{.description = "A screenshot has been saved.\n\nNote: Triggered for the screenshot feature available in `Settings -> Hotkeys -> Screenshot Output` ONLY.\nApplications using `Get/SaveSourceScreenshot` should implement a `CustomEvent` if this kind of inter-client\ncommunication is desired.", .complexity = 2, .initialVersion = "5.1.0"},
				rfl::data_fields({
					{"savedScreenshotPath", "Path of the saved image file"},
				})));
	}();
};

} // namespace ObsWebSocket::Protocol
