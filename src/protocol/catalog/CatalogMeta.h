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

#include <cstdlib>
#include <string_view>

#include <rfl/DocCatalog.hpp>
#include <rfl/UnqualifiedSchemaNames.hpp>

#include "../../eventhandler/types/EventSubscription.h"
#include "../EnumWireNames.h"
#include "../EventRuntime.h"

namespace ObsWebSocket::Protocol {

/// OBS-specific catalog metadata for a field that cannot be derived from the
/// C++ type or `rfl::DocCatalog` prose alone (optional behavior prose, legacy
/// textual restriction override, nested dot-expansion, or undocumented fields).
/// `rfl::DocCatalog` auto-detects `.wireName` and validates it at compile time.
struct FieldCatalogExtra {
	std::string_view wireName;
	/// Optional default behavior text for `valueOptionalBehavior` (defaults to
	/// `"Unknown"` for optional fields when empty, matching OBS v5 convention).
	std::string_view optionalBehavior = {};
	/// When `hasRestrictionsOverride` is true, `restrictionsOverride` replaces
	/// the auto-formatted C++ validator restriction text (empty string => `null`).
	/// Used ONLY for the 3 upstream legacy doc-vs-runtime differences so
	/// `docs/generated/protocol.json` preserves exact SDK compatibility while
	/// runtime validators enforce real OBS bounds.
	bool hasRestrictionsOverride = false;
	std::string_view restrictionsOverride = {};
	/// When true, the OBS catalog exporter also expands the nested struct's
	/// fields using dotted names (`parent.child`, e.g. `keyModifiers.shift`).
	bool expandNested = false;
	/// When true, the field exists on the runtime C++ DTO (e.g. undocumented
	/// `GetGroupList.canvasUuid` or `ToggleRecordPause.outputPaused`), but is
	/// excluded from the published `docs/generated/protocol.json` for exact
	/// parity with the upstream catalog.
	bool hiddenFromCatalog = false;
	/// When true, the field is nullable/omittable at runtime (e.g.
	/// `SetProfileParameter.parameterValue`, where omitted or `null` deletes
	/// the parameter), while the upstream catalog marks `valueOptional: false`.
	bool forceRequiredInCatalog = false;
};

/// OBS-specific procedure/event contract metadata (categories, complexity,
/// versions). Wire shape, fields, types, and constraints come from the C++
/// Payload/Success DTOs; field descriptions come from `rfl::DocCatalog`.
struct ContractDoc {
	std::string_view description;
	std::string_view category = {};
	int complexity = 1;
	std::string_view initialVersion = "5.0.0";
	int rpcVersion = -1; // -1 == latest protocol RPC version, not deprecated
};

using RequestContractMeta = ContractDoc;

/// Applies a default category string to every `ContractDoc` in a category section.
struct ObsCategoryDefaults {
	std::string_view category;

	constexpr ContractDoc operator()(ContractDoc doc) const noexcept
	{
		if (doc.category.empty())
			doc.category = category;
		return doc;
	}
};

inline consteval auto ObsCategoryBuilder(std::string_view category) noexcept
{
	return rfl::doc_builder<ContractDoc, FieldCatalogExtra>(ObsCategoryDefaults{category});
}

inline consteval auto ObsTypeBuilder() noexcept
{
	return rfl::doc_builder<ContractDoc, FieldCatalogExtra>();
}

/// OBS-specific event catalog metadata binding an event procedure to its
/// runtime wire `eventType` & `subscription` (derived directly from
/// `EventRuntimeInfo<EventProc>::meta`), plus category, complexity, and version
/// history from `Catalog::proc_meta<Event>()`.
struct EventContractMeta {
	std::string_view eventType;
	std::string_view description;
	EventSubscription::EventSubscription subscription = EventSubscription::None;
	std::string_view eventSubscriptionName;
	std::string_view category;
	int complexity = 1;
	std::string_view initialVersion = "5.0.0";
	int rpcVersion = -1; // -1 == latest protocol RPC version, not deprecated
};

template <class Event, class Catalog>
struct EventContract {
	static constexpr EventContractMeta meta = []() consteval {
		constexpr auto doc = Catalog::template proc_meta<Event>();
		constexpr auto runtime = EventRuntimeInfo<Event>::meta;
		for (const auto &[id, name] : rfl::EnumNames<EventSubscription::EventSubscription>::overrides)
			if (id == runtime.subscription)
				return EventContractMeta{runtime.eventType, doc.description, id, name, doc.category,
							 doc.complexity, doc.initialVersion, doc.rpcVersion};
		std::abort(); // Unregistered subscription cannot form a constant expression.
	}();
};

/// OBS protocol catalog metadata for an enumerator in one of the 7 published
/// protocol enums.
struct EnumIdentifierMeta {
	std::string_view identifier;
	std::string_view description;
	std::string_view initialVersion = "5.0.0";
	int rpcVersion = -1; // -1 == latest protocol RPC version, not deprecated
	/// Optional literal string representation for protocol.json `enumValue`
	/// (used for bitmask expressions like "(1 << 0)" or legacy "-1" string).
	/// When empty, numeric enums emit their reflected underlying integer and
	/// string enums emit their reflected enumerator name.
	std::string_view valueExpression = {};
};

template <class EnumT>
struct ProtocolEnumCatalog;

} // namespace ObsWebSocket::Protocol
