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
#include <span>
#include <string_view>
#include <type_traits>

#include "../../eventhandler/types/EventSubscription.h"
#include "../EventRuntime.h"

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
// Exporter-only DTO prose table (OBS namespace — zero hidden rfl::Metadata<T>)
// ============================================================================
// Runtime DTO headers carry only C++ types, validators, and wire traits.
// Human-readable catalog prose lives exclusively under `src/protocol/catalog/`
// keyed by the exact same C++ DTO type so prose edits never trigger runtime
// plugin rebuilds and never create ODR-divergent `rfl::Metadata<T>` traits.

namespace CatalogMeta {

struct FieldProse {
	std::string_view name; // Wire field name
	std::string_view description;
};

template <class T>
struct StructProse {
	static constexpr std::string_view description{};
	static constexpr std::span<const FieldProse> fields{};
};

template <class T>
inline constexpr std::string_view struct_prose_description() noexcept
{
	using Raw = std::remove_cvref_t<T>;
	using U = detail::unwrap_readonly_t<Raw>;
	if constexpr (requires { std::string_view(StructProse<Raw>::description); }) {
		if constexpr (!std::string_view(StructProse<Raw>::description).empty())
			return StructProse<Raw>::description;
	}
	if constexpr (!std::is_same_v<Raw, U> && requires { std::string_view(StructProse<U>::description); }) {
		if constexpr (!std::string_view(StructProse<U>::description).empty())
			return StructProse<U>::description;
	}
	return {};
}

template <class T>
inline constexpr std::span<const FieldProse> struct_field_prose() noexcept
{
	using Raw = std::remove_cvref_t<T>;
	using U = detail::unwrap_readonly_t<Raw>;
	if constexpr (requires { std::span<const FieldProse>(StructProse<Raw>::fields); }) {
		if constexpr (!std::span<const FieldProse>(StructProse<Raw>::fields).empty())
			return StructProse<Raw>::fields;
	}
	if constexpr (!std::is_same_v<Raw, U> && requires { std::span<const FieldProse>(StructProse<U>::fields); }) {
		return StructProse<U>::fields;
	}
	return {};
}

template <class T>
inline constexpr std::string_view find_field_prose(std::string_view wireName) noexcept
{
	for (const auto &entry : struct_field_prose<T>()) {
		if (entry.name == wireName)
			return entry.description;
	}
	return {};
}

} // namespace CatalogMeta

/// OBS-specific catalog metadata for a field that cannot be derived from the
/// C++ type or `CatalogMeta::StructProse<T>` alone (optional behavior prose,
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
	return std::nullopt;
}

/// OBS-specific procedure contract metadata (categories, complexity, versions).
/// Wire shape, fields, types, and constraints come from the C++ Payload/Success
/// DTOs; field descriptions come from exporter-only `CatalogMeta::StructProse<T>`.
struct RequestContractMeta {
	std::string_view description;
	std::string_view category;
	int complexity = 1;
	std::string_view initialVersion = "5.0.0";
	int rpcVersion = -1; // -1 == latest protocol RPC version, not deprecated
};

template <class Proc>
struct RequestContract;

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

template <class EventDataT>
struct EventContract;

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
