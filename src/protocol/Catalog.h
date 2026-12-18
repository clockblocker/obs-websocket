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

#include <tuple>

#include "CommonTypes.h"
#include "ContractMeta.h"
#include "Envelopes.h"
#include "Enums.h"
#include "Events.h"
#include "Requests.h"
#include "catalog/CommonProse.h"
#include "catalog/events/Canvases.h"
#include "catalog/events/Config.h"
#include "catalog/events/Filters.h"
#include "catalog/events/General.h"
#include "catalog/events/Inputs.h"
#include "catalog/events/MediaInputs.h"
#include "catalog/events/Outputs.h"
#include "catalog/events/SceneItems.h"
#include "catalog/events/Scenes.h"
#include "catalog/events/Transitions.h"
#include "catalog/events/Ui.h"
#include "catalog/requests/Canvases.h"
#include "catalog/requests/Config.h"
#include "catalog/requests/Filters.h"
#include "catalog/requests/General.h"
#include "catalog/requests/Inputs.h"
#include "catalog/requests/MediaInputs.h"
#include "catalog/requests/Outputs.h"
#include "catalog/requests/Record.h"
#include "catalog/requests/SceneItems.h"
#include "catalog/requests/Scenes.h"
#include "catalog/requests/Sources.h"
#include "catalog/requests/Stream.h"
#include "catalog/requests/Transitions.h"
#include "catalog/requests/Ui.h"

namespace ObsWebSocket::Protocol {

/// Single C++ source of truth for the entire OBS WebSocket v5 protocol:
/// - 7 published protocol enums (94 identifiers)
/// - 9 WebSocket OpCode wire envelopes
/// - 149 published request procedures (+ 4 intentionally undocumented private procedures)
/// - 60 published events
struct ObsApi {
	using Enums = PublishedProtocolEnums;
	using Procedures = PublishedRequestProcedures;
	using PrivateProcedures = PrivateRequestProcedures;
	using AllProcedures = AllRequestProcedures;
	using Events = PublishedEvents;
	using OpCodeEnvelopes = std::tuple<
		HelloData,
		IdentifyData,
		IdentifiedData,
		ReidentifyData,
		EventData,
		RequestEnvelopeData,
		RequestResponseData,
		RequestBatchData,
		RequestBatchResponseData
	>;
};

static_assert(std::tuple_size_v<ObsApi::Enums> == 7);
static_assert(std::tuple_size_v<ObsApi::Procedures> == 149);
static_assert(std::tuple_size_v<ObsApi::PrivateProcedures> == 4);
static_assert(std::tuple_size_v<ObsApi::AllProcedures> == 153);
static_assert(std::tuple_size_v<ObsApi::Events> == 60);
static_assert(std::tuple_size_v<ObsApi::OpCodeEnvelopes> == 9);

} // namespace ObsWebSocket::Protocol
