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

// Interim Qt keyword collision guard (see Envelopes.h; fixed in reflect-cpp #375).
#pragma push_macro("emit")
#undef emit
#include <rfl/rpc/Types.hpp>
#pragma pop_macro("emit")

#include "requests/Canvases.h"
#include "requests/Config.h"
#include "requests/Filters.h"
#include "requests/General.h"
#include "requests/Inputs.h"
#include "requests/MediaInputs.h"
#include "requests/Outputs.h"
#include "requests/Record.h"
#include "requests/SceneItems.h"
#include "requests/Scenes.h"
#include "requests/Sources.h"
#include "requests/Stream.h"
#include "requests/Transitions.h"
#include "requests/Ui.h"

namespace ObsWebSocket::Protocol {

template <class... Groups>
using MergeProcedureGroups = decltype(std::tuple_cat(std::declval<Groups>()...));

/// All 149 published OBS WebSocket v5 request procedures in canonical catalog order.
using PublishedRequestProcedures = MergeProcedureGroups<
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

/// The 4 intentionally undocumented private-settings request procedures.
using PrivateRequestProcedures = MergeProcedureGroups<
	SceneItemsPrivateRequestProcedures,
	SourcesPrivateRequestProcedures
>;

/// All 153 request procedures implemented by RequestHandler.
using AllRequestProcedures = MergeProcedureGroups<
	PublishedRequestProcedures,
	PrivateRequestProcedures
>;

} // namespace ObsWebSocket::Protocol
