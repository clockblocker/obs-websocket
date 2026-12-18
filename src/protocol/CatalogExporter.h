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
// through public `reflect-cpp` APIs (`<rfl/introspect.hpp>`,
// `<rfl/WireMetadata.hpp>`, `<rfl/Documentation.hpp>` via `rfl::CatalogDocs`,
// `rfl::rpc::ProcedureTraits`, `rfl::get_enum_wire_names`; zero `rfl::internal::`,
// zero JSON Schema serialize-and-reparse).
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

#include <rfl/Literal.hpp>
#include <rfl/NamedTuple.hpp>
#include <rfl/Object.hpp>
#include <rfl/Present.hpp>
#include <rfl/enums.hpp>
#include <rfl/introspect.hpp>
#include <rfl/json/write.hpp>

#include "Catalog.h"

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

namespace detail {

template <class T>
struct is_std_vector : std::false_type {};

template <class T, class Alloc>
struct is_std_vector<std::vector<T, Alloc>> : std::true_type {
	using element_type = T;
};

template <class T>
struct is_rfl_literal : std::false_type {};

template <auto... Names>
struct is_rfl_literal<rfl::Literal<Names...>> : std::true_type {};

template <class T>
struct is_rfl_object : std::false_type {};

template <class V>
struct is_rfl_object<rfl::Object<V>> : std::true_type {};

template <class T>
struct is_rfl_named_tuple : std::false_type {};

template <class... Fs>
struct is_rfl_named_tuple<rfl::NamedTuple<Fs...>> : std::true_type {};

template <class T>
inline constexpr bool is_reflected_struct_v =
	std::is_class_v<T> && !std::is_same_v<T, std::string> && !std::is_same_v<T, rfl::json::Raw> &&
	!std::is_same_v<T, rfl::Generic> && !std::is_same_v<T, rfl::Nothing> && !is_std_vector<T>::value &&
	!is_rfl_literal<T>::value && !is_rfl_object<T>::value;

} // namespace detail

template <class ValidatedT, class ValueT>
constexpr std::string_view obs_value_type_name() noexcept
{
	using V = std::remove_cvref_t<ValidatedT>;
	using U = rfl::unwrap_readonly_t<std::remove_cvref_t<ValueT>>;

	// Validated dynamic JSON objects map to "Object" (distinct from bare Raw/Generic -> "Any")
	if constexpr (std::is_same_v<V, RawJsonObject> || std::is_same_v<V, NonEmptyRawJsonObject>) {
		return "Object";
	} else if constexpr (std::is_same_v<V, NonNullRawJson> || std::is_same_v<U, rfl::json::Raw> ||
			     std::is_same_v<U, rfl::Generic>) {
		return "Any";
	} else if constexpr (std::is_same_v<U, bool>) {
		return "Boolean";
	} else if constexpr (std::is_arithmetic_v<U>) {
		return "Number";
	} else if constexpr (std::is_same_v<U, std::string> || std::is_enum_v<U> || detail::is_rfl_literal<U>::value) {
		return "String";
	} else if constexpr (detail::is_std_vector<U>::value) {
		using Elem = typename detail::is_std_vector<U>::element_type;
		using ElemInfo = rfl::FieldTypeInfo<Elem>;
		using ElemVal = rfl::unwrap_readonly_t<typename ElemInfo::ValueType>;
		if constexpr (std::is_same_v<ElemVal, std::string> || std::is_enum_v<ElemVal>) {
			return "Array<String>";
		} else {
			return "Array<Object>";
		}
	} else if constexpr (detail::is_rfl_object<U>::value || detail::is_rfl_named_tuple<U>::value ||
			     detail::is_reflected_struct_v<U>) {
		return "Object";
	} else {
		return "Any";
	}
}

inline std::string format_bound_value(const rfl::BoundValue &b)
{
	if (b.is_unsigned())
		return std::to_string(b.unsigned_val);
	if (!b.is_floating())
		return std::to_string(b.signed_val);

	// Preserve clean single decimal place for whole floating bounds like 0.0 and 1.0
	double intPart = 0.0;
	if (std::modf(b.floating_val, &intPart) == 0.0) {
		std::ostringstream oss;
		oss << std::fixed << std::setprecision(1) << b.floating_val;
		return oss.str();
	}
	std::ostringstream oss;
	oss << b.floating_val;
	return oss.str();
}

inline std::optional<std::string> format_obs_restrictions(const rfl::NumericBounds &v)
{
	std::vector<std::string> parts;
	if (v.minimum)
		parts.push_back(">= " + format_bound_value(*v.minimum));
	if (v.exclusive_minimum)
		parts.push_back("> " + format_bound_value(*v.exclusive_minimum));
	if (v.maximum)
		parts.push_back("<= " + format_bound_value(*v.maximum));
	if (v.exclusive_maximum)
		parts.push_back("< " + format_bound_value(*v.exclusive_maximum));
	if (v.equal_to)
		parts.push_back("== " + format_bound_value(*v.equal_to));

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

inline std::optional<std::string> format_obs_restrictions(const rfl::FieldConstraints &c)
{
	return format_obs_restrictions(c.value);
}

// ----------------------------------------------------------------------------
// Compile-time POD catalog tables (consteval: zero per-field / per-proc codegen)
// ----------------------------------------------------------------------------

namespace detail {

template <class ValidatedT>
struct SharedValueBounds {
	static constexpr rfl::NumericBounds value = rfl::extract_constraints<ValidatedT>().value;
	static constexpr const rfl::NumericBounds *ptr = value.empty() ? nullptr : &value;
};

struct CatalogFieldSpec {
	std::string_view wireName;
	std::string_view valueType;
	std::string_view description;
	const rfl::NumericBounds *valueBounds = nullptr;
	std::string_view restrictionsOverride;
	std::string_view optionalBehavior;
	const CatalogFieldSpec *nestedData = nullptr;
	std::size_t nestedSize = 0;
	bool isOptional = false;
	bool hiddenFromCatalog = false;
	bool hasRestrictionsOverride = false;
};

template <class Struct, bool IsEmpty = (std::is_same_v<rfl::unwrap_readonly_t<std::remove_cvref_t<Struct>>, rfl::Nothing> ||
					std::is_empty_v<rfl::unwrap_readonly_t<std::remove_cvref_t<Struct>>>)>
struct StructFieldTable {
	static constexpr const CatalogFieldSpec *data = nullptr;
	static constexpr std::size_t size = 0;
};

template <class Struct>
struct StructFieldTable<Struct, false> {
	using U = rfl::unwrap_readonly_t<std::remove_cvref_t<Struct>>;
	using NT = rfl::named_tuple_t<U>;
	static constexpr std::size_t size = NT::size();

	template <class Field>
	static consteval CatalogFieldSpec build_one(std::span<const rfl::FieldDoc> docs,
						    std::span<const rfl::FieldWireMeta> wireMeta,
						    bool structDefaultIfMissing) noexcept
	{
		using RawT = typename Field::Type;
		using Info = rfl::FieldTypeInfo<RawT>;

		constexpr std::string_view wireName = Field::name();
		const auto *wm = rfl::find_field_wire_metadata(wireMeta, wireName);
		auto doc = rfl::find_field_doc(docs, wireName, {}, wireMeta);
		if (!doc || doc->description.empty()) {
			if (const auto subDoc = find_flattened_selector_doc<U>(wireName);
			    subDoc && !subDoc->description.empty())
				doc = subDoc;
		}

		rfl::FieldPresence pres = Info::presence;
		if ((structDefaultIfMissing || (wm && wm->default_if_missing)) && pres == rfl::FieldPresence::Required)
			pres = rfl::FieldPresence::DefaultVal;

		std::string_view desc = Info::inline_description;
		if (doc && !doc->description.empty())
			desc = doc->description;

		const rfl::NumericBounds *valueBounds = nullptr;
		if constexpr (Info::has_validator) {
			valueBounds = SharedValueBounds<typename Info::ValidatedType>::ptr;
		}

		constexpr auto extra = find_field_catalog_extra<U>(wireName);
		constexpr bool hidden = extra && extra->hiddenFromCatalog;
		const bool isOptional =
			(extra && extra->forceRequiredInCatalog) ? false : (pres != rfl::FieldPresence::Required);
		constexpr bool hasRestrOverride = extra && extra->hasRestrictionsOverride;
		constexpr std::string_view restrOverride = extra ? extra->restrictionsOverride : std::string_view{};
		constexpr std::string_view optBehavior = extra ? extra->optionalBehavior : std::string_view{};

		const CatalogFieldSpec *nestedData = nullptr;
		std::size_t nestedSize = 0;
		if constexpr (extra && extra->expandNested && is_reflected_struct_v<typename Info::ValueType>) {
			using NestedTable = StructFieldTable<typename Info::ValueType>;
			nestedData = NestedTable::data;
			nestedSize = NestedTable::size;
		}

		return CatalogFieldSpec{
			.wireName = wireName,
			.valueType = obs_value_type_name<typename Info::ValidatedType, typename Info::ValueType>(),
			.description = desc,
			.valueBounds = valueBounds,
			.restrictionsOverride = restrOverride,
			.optionalBehavior = optBehavior,
			.nestedData = nestedData,
			.nestedSize = nestedSize,
			.isOptional = isOptional,
			.hiddenFromCatalog = hidden,
			.hasRestrictionsOverride = hasRestrOverride,
		};
	}

	template <class FieldTuple, std::size_t... Is>
	static consteval std::array<CatalogFieldSpec, sizeof...(Is)> build_all(std::index_sequence<Is...>) noexcept
	{
		constexpr auto docs = rfl::constexpr_field_docs<Struct, ObsDocs>();
		constexpr auto wireMeta = rfl::wire_metadata<Struct>();
		constexpr bool structDefaultIfMissing = rfl::struct_default_if_missing_v<Struct>;
		return {build_one<rfl::tuple_element_t<Is, FieldTuple>>(docs, wireMeta, structDefaultIfMissing)...};
	}

	static constexpr std::array<CatalogFieldSpec, size> table =
		build_all<typename NT::Fields>(std::make_index_sequence<size>{});
	static constexpr const CatalogFieldSpec *data = size == 0 ? nullptr : table.data();
};

struct RequestExportEntry {
	std::string_view requestType;
	const RequestContractMeta *meta;
	const CatalogFieldSpec *reqFields;
	std::size_t reqFieldCount;
	const rfl::FieldDoc *reqFieldDocOverrides = nullptr;
	std::size_t reqFieldDocOverrideCount = 0;
	const std::string_view *reqHiddenFields = nullptr;
	std::size_t reqHiddenFieldCount = 0;
	const CatalogFieldSpec *respFields;
	std::size_t respFieldCount;
};

struct EventExportEntry {
	const EventContractMeta *meta;
	const CatalogFieldSpec *dataFields;
	std::size_t dataFieldCount;
};

struct EnumReflectedPair {
	std::string name;
	int64_t value;
};

struct EnumExportEntry {
	std::string_view enumType;
	const EnumIdentifierMeta *entriesData;
	std::size_t entriesSize;
	bool isStringEnum;
	std::vector<EnumReflectedPair> (*collectReflected)();
};

template <class EnumT>
inline std::vector<EnumReflectedPair> collect_reflected_enum_pairs()
{
	// Resolve enum identifiers & numeric values via reflect-cpp's public wire-name table
	// (honors `rfl::EnumNames<EnumT>` overrides for wide-range/bitmask enums).
	const auto reflected = rfl::get_enum_wire_names<EnumT>();
	std::vector<EnumReflectedPair> out;
	out.reserve(reflected.size());
	for (const auto &[name, enumerator] : reflected) {
		out.push_back(EnumReflectedPair{name, static_cast<int64_t>(enumerator)});
	}
	return out;
}

template <class EnumT>
consteval EnumExportEntry make_enum_entry() noexcept
{
	using Catalog = ProtocolEnumCatalog<EnumT>;
	return EnumExportEntry{
		.enumType = Catalog::enumType,
		.entriesData = Catalog::entries.data(),
		.entriesSize = Catalog::entries.size(),
		.isStringEnum = Catalog::isStringEnum,
		.collectReflected = &collect_reflected_enum_pairs<EnumT>,
	};
}

template <class Proc>
consteval RequestExportEntry make_request_entry() noexcept
{
	using Traits = rfl::rpc::ProcedureTraits<Proc>;
	using ReqTable = StructFieldTable<typename Traits::Payload>;
	using RespTable = StructFieldTable<typename Traits::Success>;
	constexpr std::span<const rfl::FieldDoc> overrides = RequestFieldDocOverrides<Proc>::fields;
	constexpr std::span<const std::string_view> hiddenFields = RequestHiddenFields<Proc>::fields;
	return RequestExportEntry{
		.requestType = Traits::name(),
		.meta = &RequestContract<Proc>::meta,
		.reqFields = ReqTable::data,
		.reqFieldCount = ReqTable::size,
		.reqFieldDocOverrides = overrides.empty() ? nullptr : overrides.data(),
		.reqFieldDocOverrideCount = overrides.size(),
		.reqHiddenFields = hiddenFields.empty() ? nullptr : hiddenFields.data(),
		.reqHiddenFieldCount = hiddenFields.size(),
		.respFields = RespTable::data,
		.respFieldCount = RespTable::size,
	};
}

template <class EventProc>
consteval EventExportEntry make_event_entry() noexcept
{
	using DataTable = StructFieldTable<typename EventProc::Data>;
	return EventExportEntry{
		.meta = &EventContract<EventProc>::meta,
		.dataFields = DataTable::data,
		.dataFieldCount = DataTable::size,
	};
}

template <class Tuple, std::size_t... Is>
consteval std::array<EnumExportEntry, sizeof...(Is)> make_enum_table_impl(std::index_sequence<Is...>) noexcept
{
	return {make_enum_entry<std::tuple_element_t<Is, Tuple>>()...};
}

template <class Tuple>
consteval auto make_enum_table() noexcept
{
	return make_enum_table_impl<Tuple>(std::make_index_sequence<std::tuple_size_v<Tuple>>{});
}

template <class Tuple, std::size_t... Is>
consteval std::array<RequestExportEntry, sizeof...(Is)> make_request_table_impl(std::index_sequence<Is...>) noexcept
{
	return {make_request_entry<std::tuple_element_t<Is, Tuple>>()...};
}

template <class Tuple>
consteval auto make_request_table() noexcept
{
	return make_request_table_impl<Tuple>(std::make_index_sequence<std::tuple_size_v<Tuple>>{});
}

template <class Tuple, std::size_t... Is>
consteval std::array<EventExportEntry, sizeof...(Is)> make_event_table_impl(std::index_sequence<Is...>) noexcept
{
	return {make_event_entry<std::tuple_element_t<Is, Tuple>>()...};
}

template <class Tuple>
consteval auto make_event_table() noexcept
{
	return make_event_table_impl<Tuple>(std::make_index_sequence<std::tuple_size_v<Tuple>>{});
}

// ----------------------------------------------------------------------------
// Non-templated runtime catalog builders consuming the constexpr POD tables
// ----------------------------------------------------------------------------

inline void append_request_fields(std::span<const CatalogFieldSpec> specs,
				  std::span<const rfl::FieldDoc> overrides,
				  std::span<const std::string_view> hiddenFields, std::string_view prefix,
				  std::vector<CatalogRequestField> &out)
{
	for (const auto &spec : specs) {
		if (spec.hiddenFromCatalog)
			continue;

		std::string fullName;
		if (!prefix.empty()) {
			fullName.reserve(prefix.size() + 1 + spec.wireName.size());
			fullName.append(prefix);
			fullName.push_back('.');
			fullName.append(spec.wireName);
		} else {
			fullName.assign(spec.wireName);
		}

		bool hiddenByProc = false;
		for (const auto hiddenName : hiddenFields) {
			if (hiddenName == fullName) {
				hiddenByProc = true;
				break;
			}
		}
		if (hiddenByProc)
			continue;

		std::string_view desc = spec.description;
		for (const auto &ov : overrides) {
			if (ov.name == fullName && !ov.description.empty()) {
				desc = ov.description;
				break;
			}
		}

		std::optional<std::string> restrictions;
		if (spec.hasRestrictionsOverride) {
			if (!spec.restrictionsOverride.empty())
				restrictions = std::string(spec.restrictionsOverride);
		} else if (spec.valueBounds) {
			restrictions = format_obs_restrictions(*spec.valueBounds);
		}

		std::optional<std::string> optionalBehavior;
		if (spec.isOptional) {
			if (!spec.optionalBehavior.empty())
				optionalBehavior = std::string(spec.optionalBehavior);
			else
				optionalBehavior = "Unknown";
		}

		out.push_back(CatalogRequestField{
			.valueName = fullName,
			.valueType = std::string(spec.valueType),
			.valueDescription = std::string(desc),
			.valueRestrictions = std::move(restrictions),
			.valueOptional = spec.isOptional,
			.valueOptionalBehavior = std::move(optionalBehavior),
		});

		// Dotted child field expansion (e.g. `TriggerHotkeyByKeySequence.keyModifiers.*`)
		if (spec.nestedData && spec.nestedSize > 0) {
			append_request_fields({spec.nestedData, spec.nestedSize}, overrides, hiddenFields, fullName, out);
		}
	}
}

inline void append_value_fields(std::span<const CatalogFieldSpec> specs, std::vector<CatalogValueField> &out)
{
	for (const auto &spec : specs) {
		if (spec.hiddenFromCatalog)
			continue;

		out.push_back(CatalogValueField{
			.valueName = std::string(spec.wireName),
			.valueType = std::string(spec.valueType),
			.valueDescription = std::string(spec.description),
		});
	}
}

inline CatalogRequest build_catalog_request(const RequestExportEntry &entry, std::string_view latestRpcVersion)
{
	const auto &meta = *entry.meta;
	CatalogRequest req{
		.description = std::string(meta.description),
		.requestType = std::string(entry.requestType),
		.complexity = meta.complexity,
		.rpcVersion = resolve_rpc_version(meta.rpcVersion, latestRpcVersion),
		.deprecated = is_deprecated_version(meta.rpcVersion),
		.initialVersion = std::string(meta.initialVersion),
		.category = std::string(meta.category),
		.requestFields = {},
		.responseFields = {},
	};

	if (entry.reqFields && entry.reqFieldCount > 0)
		append_request_fields({entry.reqFields, entry.reqFieldCount},
				      {entry.reqFieldDocOverrides, entry.reqFieldDocOverrideCount},
				      {entry.reqHiddenFields, entry.reqHiddenFieldCount}, {}, req.requestFields);
	if (entry.respFields && entry.respFieldCount > 0)
		append_value_fields({entry.respFields, entry.respFieldCount}, req.responseFields);

	return req;
}

inline CatalogEvent build_catalog_event(const EventExportEntry &entry, std::string_view latestRpcVersion)
{
	const auto &meta = *entry.meta;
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

	if (entry.dataFields && entry.dataFieldCount > 0)
		append_value_fields({entry.dataFields, entry.dataFieldCount}, evt.dataFields);

	return evt;
}

inline CatalogEnum build_catalog_enum(const EnumExportEntry &entry, std::string_view latestRpcVersion)
{
	const auto reflected = entry.collectReflected();

	CatalogEnum out{
		.enumType = std::string(entry.enumType),
		.enumIdentifiers = {},
	};
	out.enumIdentifiers.reserve(entry.entriesSize);

	const std::span<const EnumIdentifierMeta> entries(entry.entriesData, entry.entriesSize);
	for (const auto &ident : entries) {
		std::variant<int64_t, std::string> val;
		if (!ident.valueExpression.empty()) {
			val = std::string(ident.valueExpression);
		} else if (entry.isStringEnum) {
			bool found = false;
			for (const auto &pair : reflected) {
				if (pair.name == ident.identifier) {
					val = pair.name;
					found = true;
					break;
				}
			}
			if (!found)
				val = std::string(ident.identifier);
		} else {
			bool found = false;
			for (const auto &pair : reflected) {
				if (pair.name == ident.identifier) {
					val = pair.value;
					found = true;
					break;
				}
			}
			if (!found)
				val = static_cast<int64_t>(0);
		}

		out.enumIdentifiers.push_back(CatalogEnumIdentifier{
			.description = std::string(ident.description),
			.enumIdentifier = std::string(ident.identifier),
			.rpcVersion = resolve_rpc_version(ident.rpcVersion, latestRpcVersion),
			.deprecated = is_deprecated_version(ident.rpcVersion),
			.initialVersion = std::string(ident.initialVersion),
			.enumValue = std::move(val),
		});
	}

	return out;
}

inline CatalogDocument build_catalog_document(std::span<const EnumExportEntry> enums,
					      std::span<const RequestExportEntry> requests,
					      std::span<const EventExportEntry> events, std::string_view latestRpcVersion)
{
	CatalogDocument doc;

	doc.enums.reserve(enums.size());
	for (const auto &entry : enums)
		doc.enums.push_back(build_catalog_enum(entry, latestRpcVersion));

	doc.requests.reserve(requests.size());
	for (const auto &entry : requests)
		doc.requests.push_back(build_catalog_request(entry, latestRpcVersion));

	doc.events.reserve(events.size());
	for (const auto &entry : events)
		doc.events.push_back(build_catalog_event(entry, latestRpcVersion));

	return doc;
}

} // namespace detail

// ----------------------------------------------------------------------------
// Public catalog descriptors & exporter entrypoints
// ----------------------------------------------------------------------------

template <class Proc>
CatalogRequest describe_request(std::string_view latestRpcVersion)
{
	constexpr auto entry = detail::make_request_entry<Proc>();
	return detail::build_catalog_request(entry, latestRpcVersion);
}

template <class EventProc>
CatalogEvent describe_event(std::string_view latestRpcVersion)
{
	constexpr auto entry = detail::make_event_entry<EventProc>();
	return detail::build_catalog_event(entry, latestRpcVersion);
}

template <class EnumT>
CatalogEnum describe_enum(std::string_view latestRpcVersion)
{
	constexpr auto entry = detail::make_enum_entry<EnumT>();
	return detail::build_catalog_enum(entry, latestRpcVersion);
}

template <class Api = ObsApi>
CatalogDocument export_catalog(std::string_view latestRpcVersion = "1")
{
	static constexpr auto kEnums = detail::make_enum_table<typename Api::Enums>();
	static constexpr auto kRequests = detail::make_request_table<typename Api::Procedures>();
	static constexpr auto kEvents = detail::make_event_table<typename Api::Events>();
	return detail::build_catalog_document(kEnums, kRequests, kEvents, latestRpcVersion);
}

template <class Api = ObsApi>
std::string export_catalog_json(std::string_view latestRpcVersion = "1")
{
	const auto doc = export_catalog<Api>(latestRpcVersion);
	return rfl::json::write(doc, rfl::json::pretty_two_spaces);
}

} // namespace ObsWebSocket::Protocol::CatalogExport
