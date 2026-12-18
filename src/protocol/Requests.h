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

#include <rfl/rpc/Types.hpp>

#include "EnumWireNames.h"
#include "procedures/Canvases.h"
#include "procedures/Config.h"
#include "procedures/Filters.h"
#include "procedures/General.h"
#include "procedures/Inputs.h"
#include "procedures/MediaInputs.h"
#include "procedures/Outputs.h"
#include "procedures/Record.h"
#include "procedures/SceneItems.h"
#include "procedures/Scenes.h"
#include "procedures/Sources.h"
#include "procedures/Stream.h"
#include "procedures/Transitions.h"
#include "procedures/Ui.h"

namespace ObsWebSocket::Protocol {

/// All published OBS WebSocket v5 request procedures in canonical catalog order.
using PublishedRequestProcedures = rfl::rpc::Group<
	CanvasesRequestProcedures,
	ConfigRequestProcedures,
	FiltersRequestProcedures,
	GeneralRequestProcedures,
	InputsRequestProcedures,
	MediaInputsRequestProcedures,
	OutputsRequestProcedures,
	RecordRequestProcedures,
	SceneItemsRequestProcedures,
	ScenesRequestProcedures,
	SourcesRequestProcedures,
	StreamRequestProcedures,
	TransitionsRequestProcedures,
	UiRequestProcedures
>;

/// Intentionally undocumented private-settings request procedures.
using PrivateRequestProcedures = rfl::rpc::Group<
	SceneItemsPrivateRequestProcedures,
	SourcesPrivateRequestProcedures
>;

/// All request procedures implemented by RequestHandler.
using AllRequestProcedures = rfl::rpc::Group<
	PublishedRequestProcedures,
	PrivateRequestProcedures
>;

} // namespace ObsWebSocket::Protocol
