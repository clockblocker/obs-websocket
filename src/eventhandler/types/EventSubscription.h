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

// Protocol catalog metadata and descriptions live in src/protocol/Enums.h.
namespace EventSubscription {
	enum EventSubscription {
		None = 0,
		General = (1 << 0),
		Config = (1 << 1),
		Scenes = (1 << 2),
		Inputs = (1 << 3),
		Transitions = (1 << 4),
		Filters = (1 << 5),
		Outputs = (1 << 6),
		SceneItems = (1 << 7),
		MediaInputs = (1 << 8),
		Vendors = (1 << 9),
		Ui = (1 << 10),
		Canvases = (1 << 11),
		All = (General | Config | Scenes | Inputs | Transitions | Filters | Outputs | SceneItems | MediaInputs | Vendors |
		       Ui | Canvases),
		InputVolumeMeters = (1 << 16),
		InputActiveStateChanged = (1 << 17),
		InputShowStateChanged = (1 << 18),
		SceneItemTransformChanged = (1 << 19),
	};
}
