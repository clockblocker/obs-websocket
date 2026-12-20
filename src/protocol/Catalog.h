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

#include <array>
#include <cstddef>
#include <string_view>
#include <tuple>
#include <type_traits>
#include <utility>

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

/// Unified exporter-only documentation catalog composing all 27 category/shared
/// `rfl::doc_section` tables into a single O(1)-lookup `rfl::DocCatalog`.
struct ObsCatalog : rfl::DocCatalog<
	SelectorProseDocs,
	CommonProseDocs,
	CanvasesRequestDocs,
	ConfigRequestDocs,
	FiltersRequestDocs,
	GeneralRequestDocs,
	InputsRequestDocs,
	MediaInputsRequestDocs,
	OutputsRequestDocs,
	RecordRequestDocs,
	SceneItemsRequestDocs,
	ScenesRequestDocs,
	SourcesRequestDocs,
	StreamRequestDocs,
	TransitionsRequestDocs,
	UiRequestDocs,
	CanvasesEventDocs,
	ConfigEventDocs,
	FiltersEventDocs,
	GeneralEventDocs,
	InputsEventDocs,
	MediaInputsEventDocs,
	OutputsEventDocs,
	SceneItemsEventDocs,
	ScenesEventDocs,
	TransitionsEventDocs,
	UiEventDocs
> {};

using ObsDocs = rfl::CatalogDocs<ObsCatalog>;

/// Single C++ source of truth for the entire OBS WebSocket v5 protocol:
/// - Published protocol enums
/// - WebSocket OpCode wire envelopes
/// - Published request procedures (+ intentionally undocumented private procedures)
/// - Published events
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

namespace detail {

template <class Group>
consteval bool HasUniqueProcedureNames() noexcept
{
	constexpr std::size_t kN = std::tuple_size_v<Group>;
	if constexpr (kN < 2) {
		return true;
	} else {
		constexpr auto names = []<class... Procs>(std::type_identity<std::tuple<Procs...>>) consteval {
			return std::array<std::string_view, kN>{Procs::name.string_view()...};
		}(std::type_identity<Group>{});
		for (std::size_t i = 0; i < kN; ++i) {
			for (std::size_t j = i + 1; j < kN; ++j) {
				if (names[i] == names[j])
					return false;
			}
		}
		return true;
	}
}

} // namespace detail

static_assert(std::tuple_size_v<ObsApi::Enums> > 0);
static_assert(std::tuple_size_v<ObsApi::Procedures> > 0);
static_assert(std::tuple_size_v<ObsApi::PrivateProcedures> > 0);
static_assert(std::tuple_size_v<ObsApi::AllProcedures> ==
	      std::tuple_size_v<ObsApi::Procedures> + std::tuple_size_v<ObsApi::PrivateProcedures>);
static_assert(std::tuple_size_v<ObsApi::Events> > 0);
static_assert(std::tuple_size_v<ObsApi::OpCodeEnvelopes> == 9);
static_assert(detail::HasUniqueProcedureNames<ObsApi::AllProcedures>(),
	      "Duplicate OBS request wire name across ObsApi::AllProcedures");
static_assert(detail::HasUniqueProcedureNames<ObsApi::Events>(),
	      "Duplicate OBS event wire name across ObsApi::Events");
static_assert(ObsCatalog::validate_unique_keys(),
	      "Duplicate procedure, DTO, or field-extra documentation key across ObsCatalog sections");
static_assert(ObsCatalog::assert_all_procs_documented<ObsApi::Procedures>(),
	      "Every published OBS request procedure must be documented in ObsCatalog");
static_assert(ObsCatalog::assert_all_procs_documented<ObsApi::Events>(),
	      "Every published OBS event must be documented in ObsCatalog");

} // namespace ObsWebSocket::Protocol
