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

// Compatibility umbrella for OBS utility helpers. Internal plugin headers and
// TUs should include the narrow `Obs_*Helper.h` / `Obs_Common.h` headers
// directly instead of this umbrella.

#include <obs-frontend-api.h>

#include "../protocol/CommonTypes.h"
#include "../protocol/ObsProtocolEnums.h"
#include "Json.h"
#include "Obs_ActionHelper.h"
#include "Obs_ArrayHelper.h"
#include "Obs_ArrayHelper_SceneItems.h"
#include "Obs_Common.h"
#include "Obs_NumberHelper.h"
#include "Obs_ObjectHelper.h"
#include "Obs_SearchHelper.h"
#include "Obs_StringHelper.h"
