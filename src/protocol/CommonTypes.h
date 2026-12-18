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

// Compatibility umbrella for shared protocol domain DTOs and schema names.
// Internal runtime headers and OBS helpers should include the narrow headers
// under `src/protocol/types/` directly instead of this umbrella.

#include "EnumWireNames.h"
#include "types/Audio.h"
#include "types/CommonSchemaNames.h"
#include "types/DynamicObject.h"
#include "types/EmptyPayload.h"
#include "types/Filters.h"
#include "types/ListProperty.h"
#include "types/Literals.h"
#include "types/Outputs.h"
#include "types/SceneItems.h"
#include "types/SceneTransform.h"
#include "types/Scenes.h"
#include "types/Stats.h"
#include "types/StatsSession.h"
#include "types/Transitions.h"
#include "types/Ui.h"
#include "types/Validation.h"
#include "types/Video.h"
#include "types/VolumeMeter.h"
