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

#include "RequestHandler.h"
#include "rpc/Binding.h"
#include "rpc/TypedRequest.h"
#include "../protocol/procedures/Canvases.h"
#include "../utils/Obs_ObjectHelper.h"

using namespace ObsWebSocket::Protocol;
using namespace ObsWebSocket::Rpc;

static RequestResult Handle(Of<GetCanvasListProc>, const Request &)
{
	GetCanvasListResponse resp;

	obs_enum_canvases(
		[](void *param, obs_canvas_t *canvas) {
			auto *canvases = static_cast<std::vector<CanvasEntry> *>(param);
			auto flags = obs_canvas_get_flags(canvas);

			canvases->push_back(CanvasEntry{
				.canvasName = obs_canvas_get_name(canvas),
				.canvasUuid = obs_canvas_get_uuid(canvas),
				.canvasFlags =
					CanvasFlags{
						.MAIN = !!(flags & MAIN),
						.ACTIVATE = !!(flags & ACTIVATE),
						.MIX_AUDIO = !!(flags & MIX_AUDIO),
						.SCENE_REF = !!(flags & SCENE_REF),
						.EPHEMERAL = !!(flags & EPHEMERAL),
					},
				.canvasVideoSettings = Utils::Obs::ObjectHelper::GetCanvasVideoSettings(canvas),
			});
			return true;
		},
		&resp.canvases);

	return MakeResponse(resp);
}

OBS_BIND_CATEGORY(Canvases, CanvasesRequestProcedures)
