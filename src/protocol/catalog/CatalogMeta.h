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

#include <cstdint>
#include <optional>
#include <cstdlib>
#include <span>
#include <string_view>
#include <type_traits>
#include <utility>

#include <rfl/Documentation.hpp>

#include "../../eventhandler/types/EventSubscription.h"
#include "../EventRuntime.h"
#include "../EnumWireNames.h"

namespace ObsWebSocket::Protocol {

namespace detail {

template <class T>
struct UnwrapReadonly {
	using type = std::remove_cvref_t<T>;
};

template <class T>
	requires requires {
		typename std::remove_cvref_t<T>::RflReadonlyTag;
		typename std::remove_cvref_t<T>::NamedTupleType;
	}
struct UnwrapReadonly<T> {
	using type = typename std::remove_cvref_t<T>::NamedTupleType;
};

template <class T>
using unwrap_readonly_t = typename UnwrapReadonly<std::remove_cvref_t<T>>::type;

} // namespace detail

// ============================================================================
// Exporter-only documentation catalog tag for `rfl::Documentation<T, ObsCatalog>`
// ============================================================================
// Runtime DTO headers carry only C++ types, validators, and `rfl::WireMetadata`.
// Human-readable catalog prose lives exclusively under `src/protocol/catalog/`
// specialized on `rfl::Documentation<T, ObsCatalog>` and consumed via
// `rfl::CatalogDocs<ObsCatalog>` in `CatalogExporter.h`, `rfl::for_each_field`,
// `rfl::json::to_schema`, and `rfl::rpc::to_manifest`.

struct ObsCatalog {};

using ObsDocs = rfl::CatalogDocs<ObsCatalog>;

/// OBS-specific catalog metadata for a field that cannot be derived from the
/// C++ type or `rfl::Documentation<T, ObsCatalog>` alone (optional behavior prose,
/// legacy textual restriction override, nested dot-expansion, or undocumented
/// fields).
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

/// Specialize `FieldCatalogExtras<Struct>` only for structs that need
/// OBS-specific optional-behavior prose, dotted expansion, or legacy overrides.
template <class T>
struct FieldCatalogExtras {
	static constexpr std::span<const FieldCatalogExtra> entries{};
};

template <class T>
inline constexpr std::optional<FieldCatalogExtra> find_field_catalog_extra(std::string_view wireName) noexcept
{
	using U = detail::unwrap_readonly_t<T>;
	for (const auto &entry : FieldCatalogExtras<U>::entries) {
		if (entry.wireName == wireName)
			return entry;
	}
	if constexpr (requires(const U &u) { u.input.value(); }) {
		using Sub = std::remove_cvref_t<decltype(std::declval<const U &>().input.value())>;
		for (const auto &entry : FieldCatalogExtras<Sub>::entries) {
			if (entry.wireName == wireName)
				return entry;
		}
	}
	return std::nullopt;
}

template <class Sub>
inline constexpr std::optional<rfl::FieldDoc> find_substruct_field_doc(std::string_view wireName) noexcept
{
	return rfl::find_field_doc(rfl::constexpr_field_docs<Sub, ObsDocs>(), wireName, {}, rfl::wire_metadata<Sub>());
}

/// Lightweight constexpr prose fallback for composite DTOs that compose a shared
/// selector via `rfl::Flatten<*Selector>` without instantiating full
/// `rfl::for_each_field` descriptors across all catalog structs.
template <class T>
inline constexpr std::optional<rfl::FieldDoc> find_flattened_selector_doc(std::string_view wireName) noexcept
{
	using U = detail::unwrap_readonly_t<T>;
	if constexpr (requires(const U &u) { u.input.value(); }) {
		if (auto d = find_substruct_field_doc<
			    std::remove_cvref_t<decltype(std::declval<const U &>().input.value())>>(wireName);
		    d && !d->description.empty())
			return d;
	}
	if constexpr (requires(const U &u) { u.scene.value(); }) {
		if (auto d = find_substruct_field_doc<
			    std::remove_cvref_t<decltype(std::declval<const U &>().scene.value())>>(wireName);
		    d && !d->description.empty())
			return d;
	}
	if constexpr (requires(const U &u) { u.sceneItem.value(); }) {
		if (auto d = find_substruct_field_doc<
			    std::remove_cvref_t<decltype(std::declval<const U &>().sceneItem.value())>>(wireName);
		    d && !d->description.empty())
			return d;
	}
	if constexpr (requires(const U &u) { u.source.value(); }) {
		if (auto d = find_substruct_field_doc<
			    std::remove_cvref_t<decltype(std::declval<const U &>().source.value())>>(wireName);
		    d && !d->description.empty())
			return d;
	}
	if constexpr (requires(const U &u) { u.filter.value(); }) {
		if (auto d = find_substruct_field_doc<
			    std::remove_cvref_t<decltype(std::declval<const U &>().filter.value())>>(wireName);
		    d && !d->description.empty())
			return d;
	}
	if constexpr (requires(const U &u) { u.output.value(); }) {
		if (auto d = find_substruct_field_doc<
			    std::remove_cvref_t<decltype(std::declval<const U &>().output.value())>>(wireName);
		    d && !d->description.empty())
			return d;
	}
	if constexpr (requires(const U &u) { u.profile.value(); }) {
		if (auto d = find_substruct_field_doc<
			    std::remove_cvref_t<decltype(std::declval<const U &>().profile.value())>>(wireName);
		    d && !d->description.empty())
			return d;
	}
	if constexpr (requires(const U &u) { u.sceneCollection.value(); }) {
		if (auto d = find_substruct_field_doc<
			    std::remove_cvref_t<decltype(std::declval<const U &>().sceneCollection.value())>>(wireName);
		    d && !d->description.empty())
			return d;
	}
	return std::nullopt;
}

/// OBS-specific procedure contract metadata (categories, complexity, versions).
/// Wire shape, fields, types, and constraints come from the C++ Payload/Success
/// DTOs; field descriptions come from `rfl::Documentation<T, ObsCatalog>`.
struct ContractDoc {
	std::string_view description;
	std::string_view category;
	int complexity = 1;
	std::string_view initialVersion = "5.0.0";
	int rpcVersion = -1; // -1 == latest protocol RPC version, not deprecated
};

template <class Proc>
struct DocFor {};

using RequestContractMeta = ContractDoc;

template <class Proc>
struct RequestContract {
	static constexpr ContractDoc meta = Describe(DocFor<Proc>{});
};

/// Optional exporter-only per-procedure field description overrides for
/// procedures whose `Payload` aliases a shared selector DTO (`InputSelector`,
/// `SceneSelector`, `OutputSelector`, etc.) but whose upstream `protocol.json`
/// prose uses procedure-specific wording.
template <class Proc>
struct RequestFieldDocOverrides {
	static constexpr std::span<const rfl::FieldDoc> fields{};
};

/// Optional exporter-only per-procedure hidden wire fields for procedures whose
/// `Payload` aliases a shared selector DTO (e.g. `SetCurrentProgramSceneProc` /
/// `SetCurrentPreviewSceneProc` aliasing `SceneSelector`) that honors `canvasUuid`
/// at runtime while upstream `protocol.json` omits it.
template <class Proc>
struct RequestHiddenFields {
	static constexpr std::span<const std::string_view> fields{};
};

/// OBS-specific event catalog metadata binding an event procedure to its
/// runtime wire `eventType` & `subscription` (derived directly from
/// `EventRuntimeInfo<EventProc>::meta`), plus category, complexity, and version
/// history.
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

template <class Event>
struct EventContract {
	static constexpr EventContractMeta meta = []() consteval {
		constexpr auto doc = Describe(DocFor<Event>{});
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
