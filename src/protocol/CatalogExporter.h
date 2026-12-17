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

// ============================================================================
// OBS-owned protocol.json catalog exporter
// ============================================================================
// Traverses `ObsApi` (enums, procedures, events, and DTO fields) strictly
// through public `reflect-cpp` APIs and the isolated `RflIntrospectShim.h`
// layer (zero `rfl::internal::`, zero JSON Schema serialize-and-reparse).
//
// OBS owns all protocol.json formatting conventions:
//   - `valueType` (`String`, `Number`, `Boolean`, `Object`, `Array<Object>`,
//     `Array<String>`, `Any`)
//   - `valueRestrictions` formatting (`>= X`, `>= X, <= Y`)
//   - `valueOptional` / `valueOptionalBehavior`
//   - dotted nested field expansion (`keyModifiers.shift`, etc.)
//   - categories, complexity, versions, event subscriptions, and enum expressions.
// ============================================================================

#include <cmath>
#include <cstdint>
#include <iomanip>
#include <optional>
#include <sstream>
#include <string>
#include <string_view>
#include <tuple>
#include <type_traits>
#include <utility>
#include <variant>
#include <vector>

#include <rfl.hpp>
#include <rfl/Present.hpp>
#include <rfl/enums.hpp>
#include <rfl/json.hpp>

#include "Catalog.h"
#include "RflIntrospectShim.h"

namespace ObsWebSocket::Protocol::CatalogExport {

// ----------------------------------------------------------------------------
// Output DTOs matching `docs/generated/protocol.json` exactly
// ----------------------------------------------------------------------------

struct CatalogEnumIdentifier {
	std::string description;
	std::string enumIdentifier;
	std::string rpcVersion;
	bool deprecated = false;
	std::string initialVersion;
	std::variant<int64_t, std::string> enumValue;
};

struct CatalogEnum {
	std::string enumType;
	std::vector<CatalogEnumIdentifier> enumIdentifiers;
};

struct CatalogRequestField {
	std::string valueName;
	std::string valueType;
	std::string valueDescription;
	rfl::Present<std::optional<std::string>> valueRestrictions;
	bool valueOptional = false;
	rfl::Present<std::optional<std::string>> valueOptionalBehavior;
};

struct CatalogValueField {
	std::string valueName;
	std::string valueType;
	std::string valueDescription;
};

struct CatalogRequest {
	std::string description;
	std::string requestType;
	int complexity = 1;
	std::string rpcVersion;
	bool deprecated = false;
	std::string initialVersion;
	std::string category;
	std::vector<CatalogRequestField> requestFields;
	std::vector<CatalogValueField> responseFields;
};

struct CatalogEvent {
	std::string description;
	std::string eventType;
	std::string eventSubscription;
	int complexity = 1;
	std::string rpcVersion;
	bool deprecated = false;
	std::string initialVersion;
	std::string category;
	std::vector<CatalogValueField> dataFields;
};

struct CatalogDocument {
	std::vector<CatalogEnum> enums;
	std::vector<CatalogRequest> requests;
	std::vector<CatalogEvent> events;
};

// ----------------------------------------------------------------------------
// OBS formatting helpers (valueType, restrictions, rpcVersion)
// ----------------------------------------------------------------------------

inline std::string resolve_rpc_version(int contractRpcVersion, std::string_view latestRpcVersion)
{
	if (contractRpcVersion == -1)
		return std::string(latestRpcVersion);
	return std::to_string(contractRpcVersion);
}

inline bool is_deprecated_version(int contractRpcVersion) noexcept
{
	return contractRpcVersion != -1;
}

template <class ValidatedT, class ValueT>
constexpr std::string_view obs_value_type_name() noexcept
{
	using V = std::remove_cvref_t<ValidatedT>;
	using U = Introspect::unwrap_readonly_t<std::remove_cvref_t<ValueT>>;

	// Validated dynamic JSON objects map to "Object" (distinct from bare Raw/Generic -> "Any")
	if constexpr (std::is_same_v<V, RawJsonObject> || std::is_same_v<V, NonEmptyRawJsonObject>) {
		return "Object";
	} else if constexpr (std::is_same_v<V, NonNullRawJson> || std::is_same_v<U, rfl::json::Raw> ||
			     std::is_same_v<U, ComparableRawJson> || std::is_same_v<U, rfl::Generic>) {
		return "Any";
	} else if constexpr (std::is_same_v<U, bool>) {
		return "Boolean";
	} else if constexpr (std::is_arithmetic_v<U>) {
		return "Number";
	} else if constexpr (std::is_same_v<U, std::string> || std::is_enum_v<U> || Introspect::is_rfl_literal<U>::value) {
		return "String";
	} else if constexpr (Introspect::is_std_vector<U>::value) {
		using Elem = typename Introspect::is_std_vector<U>::element_type;
		using ElemInfo = Introspect::FieldTypeInfo<Elem>;
		using ElemVal = Introspect::unwrap_readonly_t<typename ElemInfo::ValueType>;
		if constexpr (std::is_same_v<ElemVal, std::string> || std::is_enum_v<ElemVal>) {
			return "Array<String>";
		} else {
			return "Array<Object>";
		}
	} else if constexpr (Introspect::is_rfl_object<U>::value || Introspect::is_rfl_named_tuple<U>::value ||
			     Introspect::is_reflected_struct_v<U>) {
		return "Object";
	} else {
		return "Any";
	}
}

inline std::string format_bound_value(const Introspect::BoundValue &b)
{
	if (!b.isFloating)
		return std::to_string(b.intVal);

	// Preserve clean single decimal place for whole floating bounds like 0.0 and 1.0
	double intPart = 0.0;
	if (std::modf(b.floatVal, &intPart) == 0.0) {
		std::ostringstream oss;
		oss << std::fixed << std::setprecision(1) << b.floatVal;
		return oss.str();
	}
	std::ostringstream oss;
	oss << b.floatVal;
	return oss.str();
}

inline std::optional<std::string> format_obs_restrictions(const Introspect::Constraints &c)
{
	std::vector<std::string> parts;
	if (c.minimum)
		parts.push_back(">= " + format_bound_value(*c.minimum));
	if (c.exclusiveMinimum)
		parts.push_back("> " + format_bound_value(*c.exclusiveMinimum));
	if (c.maximum)
		parts.push_back("<= " + format_bound_value(*c.maximum));
	if (c.exclusiveMaximum)
		parts.push_back("< " + format_bound_value(*c.exclusiveMaximum));
	if (c.equalTo)
		parts.push_back("== " + format_bound_value(*c.equalTo));

	if (parts.empty())
		return std::nullopt;

	std::string out;
	for (size_t i = 0; i < parts.size(); ++i) {
		if (i > 0)
			out += ", ";
		out += parts[i];
	}
	return out;
}

// ----------------------------------------------------------------------------
// Field / Procedure / Event / Enum descriptors
// ----------------------------------------------------------------------------

template <class FieldDesc>
void describe_request_field(const FieldDesc &fd, std::string_view prefix, std::vector<CatalogRequestField> &out)
{
	const auto extra = find_field_catalog_extra<typename FieldDesc::OwnerType>(fd.wireName);
	if (extra && extra->hiddenFromCatalog)
		return;

	std::string fullName;
	if (!prefix.empty()) {
		fullName.reserve(prefix.size() + 1 + fd.wireName.size());
		fullName.append(prefix);
		fullName.push_back('.');
		fullName.append(fd.wireName);
	} else {
		fullName.assign(fd.wireName);
	}

	const bool isOptional = (extra && extra->forceRequiredInCatalog) ? false : fd.isOptional();

	std::optional<std::string> restrictions;
	if (extra && extra->hasRestrictionsOverride) {
		if (!extra->restrictionsOverride.empty())
			restrictions = std::string(extra->restrictionsOverride);
	} else {
		restrictions = format_obs_restrictions(fd.constraints);
	}

	std::optional<std::string> optionalBehavior;
	if (isOptional) {
		if (extra && !extra->optionalBehavior.empty())
			optionalBehavior = std::string(extra->optionalBehavior);
		else
			optionalBehavior = "Unknown";
	}

	out.push_back(CatalogRequestField{
		.valueName = fullName,
		.valueType = std::string(obs_value_type_name<typename FieldDesc::ValidatedType, typename FieldDesc::ValueType>()),
		.valueDescription = std::string(fd.description),
		.valueRestrictions = std::move(restrictions),
		.valueOptional = isOptional,
		.valueOptionalBehavior = std::move(optionalBehavior),
	});

	// Dotted child field expansion (e.g. `TriggerHotkeyByKeySequence.keyModifiers.*`)
	if (extra && extra->expandNested) {
		using NestedT = typename FieldDesc::ValueType;
		if constexpr (Introspect::is_reflected_struct_v<NestedT>) {
			Introspect::for_each_field<NestedT>(
				[&](const auto &childFd) { describe_request_field(childFd, fullName, out); });
		}
	}
}

template <class FieldDesc>
void describe_value_field(const FieldDesc &fd, std::vector<CatalogValueField> &out)
{
	const auto extra = find_field_catalog_extra<typename FieldDesc::OwnerType>(fd.wireName);
	if (extra && extra->hiddenFromCatalog)
		return;

	out.push_back(CatalogValueField{
		.valueName = std::string(fd.wireName),
		.valueType = std::string(obs_value_type_name<typename FieldDesc::ValidatedType, typename FieldDesc::ValueType>()),
		.valueDescription = std::string(fd.description),
	});
}

template <class Proc>
CatalogRequest describe_request(std::string_view latestRpcVersion)
{
	using Traits = Introspect::ProcedureTraits<Proc>;
	constexpr auto &meta = RequestContract<Proc>::meta;

	CatalogRequest req{
		.description = std::string(meta.description),
		.requestType = std::string(Traits::name()),
		.complexity = meta.complexity,
		.rpcVersion = resolve_rpc_version(meta.rpcVersion, latestRpcVersion),
		.deprecated = is_deprecated_version(meta.rpcVersion),
		.initialVersion = std::string(meta.initialVersion),
		.category = std::string(meta.category),
		.requestFields = {},
		.responseFields = {},
	};

	Introspect::for_each_field<typename Traits::Payload>(
		[&](const auto &fd) { describe_request_field(fd, {}, req.requestFields); });
	Introspect::for_each_field<typename Traits::Success>(
		[&](const auto &fd) { describe_value_field(fd, req.responseFields); });

	return req;
}

template <class EventProc>
CatalogEvent describe_event(std::string_view latestRpcVersion)
{
	constexpr auto &meta = EventContract<EventProc>::meta;

	CatalogEvent evt{
		.description = std::string(meta.description),
		.eventType = std::string(meta.eventType),
		.eventSubscription = std::string(meta.eventSubscriptionName),
		.complexity = meta.complexity,
		.rpcVersion = resolve_rpc_version(meta.rpcVersion, latestRpcVersion),
		.deprecated = is_deprecated_version(meta.rpcVersion),
		.initialVersion = std::string(meta.initialVersion),
		.category = std::string(meta.category),
		.dataFields = {},
	};

	Introspect::for_each_field<typename EventProc::Data>(
		[&](const auto &fd) { describe_value_field(fd, evt.dataFields); });

	return evt;
}

template <class EnumT>
CatalogEnum describe_enum(std::string_view latestRpcVersion)
{
	using Catalog = ProtocolEnumCatalog<EnumT>;

	// Resolve enum identifiers & numeric values via reflect-cpp's public wire-name table
	// (honors `rfl::EnumNames<EnumT>` overrides for wide-range/bitmask enums).
	const auto reflected = rfl::get_enum_wire_names<EnumT>();

	CatalogEnum out{
		.enumType = std::string(Catalog::enumType),
		.enumIdentifiers = {},
	};
	out.enumIdentifiers.reserve(Catalog::entries.size());

	for (const auto &entry : Catalog::entries) {
		std::variant<int64_t, std::string> val;
		if (!entry.valueExpression.empty()) {
			val = std::string(entry.valueExpression);
		} else if constexpr (Catalog::isStringEnum) {
			// Verify identifier exists in reflect-cpp's public enumerator table and emit string wire name
			bool found = false;
			for (const auto &[name, enumerator] : reflected) {
				(void)enumerator;
				if (name == entry.identifier) {
					val = std::string(name);
					found = true;
					break;
				}
			}
			if (!found)
				val = std::string(entry.identifier);
		} else {
			// Look up canonical numeric value from reflect-cpp's public enumerator table
			bool found = false;
			for (const auto &[name, enumerator] : reflected) {
				if (name == entry.identifier) {
					val = static_cast<int64_t>(enumerator);
					found = true;
					break;
				}
			}
			if (!found)
				val = static_cast<int64_t>(0);
		}

		out.enumIdentifiers.push_back(CatalogEnumIdentifier{
			.description = std::string(entry.description),
			.enumIdentifier = std::string(entry.identifier),
			.rpcVersion = resolve_rpc_version(entry.rpcVersion, latestRpcVersion),
			.deprecated = is_deprecated_version(entry.rpcVersion),
			.initialVersion = std::string(entry.initialVersion),
			.enumValue = std::move(val),
		});
	}

	return out;
}

template <class Api = ObsApi>
CatalogDocument export_catalog(std::string_view latestRpcVersion = "1")
{
	CatalogDocument doc;

	// 1. Enums
	[&]<std::size_t... Is>(std::index_sequence<Is...>) {
		(doc.enums.push_back(describe_enum<std::tuple_element_t<Is, typename Api::Enums>>(latestRpcVersion)), ...);
	}(std::make_index_sequence<std::tuple_size_v<typename Api::Enums>>{});

	// 2. Requests (via public procedure visitor)
	doc.requests.reserve(std::tuple_size_v<typename Api::Procedures>);
	Introspect::for_each_procedure<typename Api::Procedures>(
		[&](auto procTag) { doc.requests.push_back(describe_request<typename decltype(procTag)::type>(latestRpcVersion)); });

	// 3. Events
	doc.events.reserve(std::tuple_size_v<typename Api::Events>);
	[&]<std::size_t... Is>(std::index_sequence<Is...>) {
		(doc.events.push_back(describe_event<std::tuple_element_t<Is, typename Api::Events>>(latestRpcVersion)), ...);
	}(std::make_index_sequence<std::tuple_size_v<typename Api::Events>>{});

	return doc;
}

template <class Api = ObsApi>
std::string export_catalog_json(std::string_view latestRpcVersion = "1")
{
	const auto doc = export_catalog<Api>(latestRpcVersion);
	return rfl::json::write(doc, rfl::json::pretty_two_spaces);
}

} // namespace ObsWebSocket::Protocol::CatalogExport
