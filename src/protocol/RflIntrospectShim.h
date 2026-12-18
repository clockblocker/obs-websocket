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
// Isolated public-only reflect-cpp introspection shim
// ============================================================================
//
// This header builds a small, reusable introspection layer strictly on top of
// PUBLIC `rfl::` APIs (zero `rfl::internal::` usage, zero JSON Schema
// serialize-and-reparse).
//
// Each helper below marks the concrete public introspection API currently
// missing from the combined reflect-cpp NVIDIA + RPC lane (public commits
// `672404f0` + `a3d2a6e0` + `cmake/reflect-cpp-integration.patch`) so it can
// be deleted mechanically once upstream exposes these operations publicly:
//
//   1. `rfl::metadata_fields<T>()` / `rfl::struct_description<T>()` /
//      `rfl::schema_name<T>()`
//      (currently `get_field_metadata`, `get_struct_description`,
//       `find_field_metadata`, and `get_schema_name` live in `rfl::internal`).
//   2. `rfl::for_each_field<T, Ps...>(visitor)` with a public `FieldDescriptor`
//      exposing wire name, presence (`Required` / `Omittable` / `Optional` /
//      `DefaultVal` / `Present`), nullability, unwrapped value type, attached
//      `rfl::Metadata<T>` entry (description / deprecation / skip flags), and
//      extracted validator constraints.
//   3. Public validator constraint introspection:
//      - `rfl::Minimum<V>::value`, `rfl::Maximum<V>::value`,
//        `rfl::ExclusiveMinimum<V>::value`, `rfl::ExclusiveMaximum<V>::value`,
//        `rfl::EqualTo<V>::value`, `rfl::NotEqualTo<V>::value`
//      - `rfl::Size<V>::Validator`
//      - `rfl::AllOf<Cs...>::Constraints`
//   4. `rfl::rpc::for_each_procedure<Group>(visitor)` and public
//      `rfl::rpc::ProcedureTraits<P>` (`name()`, `is_stream`, `Payload`,
//      `Success`, `Errors`).
// ============================================================================

#include <array>
#include <cstddef>
#include <cstdint>
#include <optional>
#include <span>
#include <string>
#include <string_view>
#include <tuple>
#include <type_traits>
#include <utility>
#include <variant>
#include <vector>

// Interim Qt keyword collision guard: upstream reflect-cpp headers
// (DirectJsonReader.hpp, JsonFrame.hpp, Manifest.hpp, jsonrpc.hpp) use
// `slots` and `emit` as identifiers, which collide with Qt macros.
#pragma push_macro("slots")
#pragma push_macro("emit")
#undef slots
#undef emit
#include <rfl/AllOf.hpp>
#include <rfl/DefaultVal.hpp>
#include <rfl/Deprecated.hpp>
#include <rfl/Description.hpp>
#include <rfl/Generic.hpp>
#include <rfl/Literal.hpp>
#include <rfl/Metadata.hpp>
#include <rfl/NamedTuple.hpp>
#include <rfl/Object.hpp>
#include <rfl/Omittable.hpp>
#include <rfl/Present.hpp>
#include <rfl/Readonly.hpp>
#include <rfl/Rename.hpp>
#include <rfl/Result.hpp>
#include <rfl/SchemaName.hpp>
#include <rfl/Size.hpp>
#include <rfl/Tuple.hpp>
#include <rfl/Validator.hpp>
#include <rfl/comparisons.hpp>
#include <rfl/enums.hpp>
#include <rfl/json/Raw.hpp>
#include <rfl/named_tuple_t.hpp>
#include <rfl/rpc/Types.hpp>
#pragma pop_macro("emit")
#pragma pop_macro("slots")

namespace ObsWebSocket::Protocol::Introspect {

// ----------------------------------------------------------------------------
// 1. Public-only rfl::Metadata<T> and rfl::SchemaName<T> queries
// ----------------------------------------------------------------------------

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

namespace detail {

template <class T>
struct is_field_meta_span : std::false_type {};

template <std::size_t Extent>
struct is_field_meta_span<std::span<const rfl::FieldMeta, Extent>> : std::true_type {};

template <std::size_t Extent>
struct is_field_meta_span<std::span<rfl::FieldMeta, Extent>> : std::true_type {};

template <class T>
struct is_field_meta_c_array : std::false_type {};

template <std::size_t N>
struct is_field_meta_c_array<rfl::FieldMeta[N]> : std::true_type {};

template <std::size_t N>
struct is_field_meta_c_array<const rfl::FieldMeta[N]> : std::true_type {};

template <class R>
concept ContiguousFieldMetaCollection =
	is_field_meta_c_array<std::remove_reference_t<R>>::value || requires(const std::remove_reference_t<R> &r) {
		{ r.data() };
		{ r.size() };
		requires std::is_pointer_v<decltype(r.data())>;
		requires std::is_same_v<std::remove_cv_t<std::remove_pointer_t<decltype(r.data())>>, rfl::FieldMeta>;
		requires std::is_convertible_v<decltype(r.size()), std::size_t>;
	};

template <class R>
constexpr std::span<const rfl::FieldMeta> to_field_meta_span(const R &r) noexcept
{
	if constexpr (is_field_meta_c_array<std::remove_reference_t<R>>::value) {
		return std::span<const rfl::FieldMeta>(r, std::extent_v<std::remove_reference_t<R>>);
	} else {
		return std::span<const rfl::FieldMeta>(r.data(), static_cast<std::size_t>(r.size()));
	}
}

template <class T>
concept HasFieldMetaVar = requires {
	{ rfl::Metadata<T>::fields } -> ContiguousFieldMetaCollection;
	requires !std::is_member_object_pointer_v<decltype(&rfl::Metadata<T>::fields)>;
};

template <class T>
concept HasAnyFieldMetaFn = requires {
	{ rfl::Metadata<T>::fields() } -> ContiguousFieldMetaCollection;
};

template <class T>
concept HasBorrowedFieldMetaFn =
	HasAnyFieldMetaFn<T> &&
	(std::is_lvalue_reference_v<decltype(rfl::Metadata<T>::fields())> ||
	 is_field_meta_span<std::remove_cvref_t<decltype(rfl::Metadata<T>::fields())>>::value);

template <class T>
concept HasStructDescriptionVar = requires {
	rfl::Metadata<T>::description;
	requires std::is_convertible_v<decltype(rfl::Metadata<T>::description), std::string_view>;
	requires !std::is_member_object_pointer_v<decltype(&rfl::Metadata<T>::description)>;
};

template <class T>
concept HasStructDescriptionFn = requires {
	rfl::Metadata<T>::description();
	requires std::is_convertible_v<decltype(rfl::Metadata<T>::description()), std::string_view>;
};

template <class T>
concept HasStructDefaultIfMissing = requires {
	rfl::Metadata<T>::default_if_missing;
	requires std::is_same_v<std::remove_cvref_t<decltype(rfl::Metadata<T>::default_if_missing)>, bool>;
	requires !std::is_member_object_pointer_v<decltype(&rfl::Metadata<T>::default_if_missing)>;
};

template <class T>
concept HasSchemaNameVar = requires {
	{ rfl::SchemaName<T>::value } -> std::convertible_to<std::string_view>;
	requires !std::is_member_object_pointer_v<decltype(&rfl::SchemaName<T>::value)>;
};

template <class T>
concept HasSchemaNameFn = requires {
	{ rfl::SchemaName<T>::value() } -> std::convertible_to<std::string_view>;
};

template <class S>
inline std::string to_owned_string(S &&s)
{
	using Raw = std::remove_cvref_t<S>;
	if constexpr (std::is_same_v<Raw, std::string>) {
		return std::forward<S>(s);
	} else if constexpr (std::is_pointer_v<Raw>) {
		return s ? std::string(s) : std::string{};
	} else {
		return std::string(std::string_view(s));
	}
}

} // namespace detail

template <class T>
inline constexpr bool has_borrowed_field_meta_fn_v =
	detail::HasBorrowedFieldMetaFn<std::remove_cvref_t<T>> || detail::HasBorrowedFieldMetaFn<unwrap_readonly_t<T>>;

template <class T>
inline constexpr bool has_owning_field_meta_fn_v =
	(detail::HasAnyFieldMetaFn<std::remove_cvref_t<T>> && !detail::HasBorrowedFieldMetaFn<std::remove_cvref_t<T>>) ||
	(detail::HasAnyFieldMetaFn<unwrap_readonly_t<T>> && !detail::HasBorrowedFieldMetaFn<unwrap_readonly_t<T>>);

template <class T>
inline constexpr std::span<const rfl::FieldMeta> field_metadata_of()
{
	using Raw = std::remove_cvref_t<T>;
	using U = unwrap_readonly_t<Raw>;
	static_assert(
		!detail::HasAnyFieldMetaFn<Raw> || detail::HasBorrowedFieldMetaFn<Raw>,
		"rfl::Metadata<T>::fields() must return a borrowed contiguous range (e.g. std::span<const rfl::FieldMeta> or const auto&) so the returned span cannot dangle.");
	static_assert(
		!detail::HasAnyFieldMetaFn<U> || detail::HasBorrowedFieldMetaFn<U>,
		"rfl::Metadata<T>::fields() must return a borrowed contiguous range (e.g. std::span<const rfl::FieldMeta> or const auto&) so the returned span cannot dangle.");

	if constexpr (detail::HasBorrowedFieldMetaFn<Raw>) {
		auto &&r = rfl::Metadata<Raw>::fields();
		return detail::to_field_meta_span(r);
	} else if constexpr (detail::HasFieldMetaVar<Raw>) {
		return detail::to_field_meta_span(rfl::Metadata<Raw>::fields);
	} else if constexpr (!std::is_same_v<Raw, U> && detail::HasBorrowedFieldMetaFn<U>) {
		auto &&r = rfl::Metadata<U>::fields();
		return detail::to_field_meta_span(r);
	} else if constexpr (!std::is_same_v<Raw, U> && detail::HasFieldMetaVar<U>) {
		return detail::to_field_meta_span(rfl::Metadata<U>::fields);
	} else {
		return {};
	}
}

template <class T>
inline std::string struct_description_of()
{
	using Raw = std::remove_cvref_t<T>;
	using U = unwrap_readonly_t<Raw>;
	if constexpr (detail::HasStructDescriptionFn<Raw>) {
		return detail::to_owned_string(rfl::Metadata<Raw>::description());
	} else if constexpr (detail::HasStructDescriptionVar<Raw>) {
		return detail::to_owned_string(rfl::Metadata<Raw>::description);
	} else if constexpr (!std::is_same_v<Raw, U> && detail::HasStructDescriptionFn<U>) {
		return detail::to_owned_string(rfl::Metadata<U>::description());
	} else if constexpr (!std::is_same_v<Raw, U> && detail::HasStructDescriptionVar<U>) {
		return detail::to_owned_string(rfl::Metadata<U>::description);
	} else {
		return {};
	}
}

template <class T>
inline std::string schema_name_of()
{
	using Raw = std::remove_cvref_t<T>;
	using U = unwrap_readonly_t<Raw>;
	if constexpr (detail::HasSchemaNameFn<Raw>) {
		return detail::to_owned_string(rfl::SchemaName<Raw>::value());
	} else if constexpr (detail::HasSchemaNameVar<Raw>) {
		return detail::to_owned_string(rfl::SchemaName<Raw>::value);
	} else if constexpr (!std::is_same_v<Raw, U> && detail::HasSchemaNameFn<U>) {
		return detail::to_owned_string(rfl::SchemaName<U>::value());
	} else if constexpr (!std::is_same_v<Raw, U> && detail::HasSchemaNameVar<U>) {
		return detail::to_owned_string(rfl::SchemaName<U>::value);
	} else {
		return {};
	}
}

template <class T>
inline constexpr bool struct_default_if_missing_of() noexcept
{
	using Raw = std::remove_cvref_t<T>;
	using U = unwrap_readonly_t<Raw>;
	if constexpr (detail::HasStructDefaultIfMissing<Raw>) {
		return rfl::Metadata<Raw>::default_if_missing;
	} else if constexpr (!std::is_same_v<Raw, U> && detail::HasStructDefaultIfMissing<U>) {
		return rfl::Metadata<U>::default_if_missing;
	} else {
		return false;
	}
}

inline constexpr std::optional<rfl::FieldMeta> find_field_meta(std::span<const rfl::FieldMeta> entries,
							       std::string_view wireName) noexcept
{
	for (const auto &entry : entries) {
		if (!entry.rename.empty() && entry.rename == wireName)
			return entry;
		if (entry.name == wireName)
			return entry;
	}
	return std::nullopt;
}

// ----------------------------------------------------------------------------
// 2. Public-only validator constraint extraction
// ----------------------------------------------------------------------------

struct BoundValue {
	bool isFloating = false;
	int64_t intVal = 0;
	double floatVal = 0.0;

	template <class V>
	static constexpr BoundValue from(V v) noexcept
	{
		if constexpr (std::is_floating_point_v<std::remove_cvref_t<V>>) {
			return BoundValue{true, 0, static_cast<double>(v)};
		} else {
			return BoundValue{false, static_cast<int64_t>(v), static_cast<double>(v)};
		}
	}
};

struct Constraints {
	std::optional<BoundValue> minimum;
	std::optional<BoundValue> exclusiveMinimum;
	std::optional<BoundValue> maximum;
	std::optional<BoundValue> exclusiveMaximum;
	std::optional<BoundValue> equalTo;
	std::optional<BoundValue> minSize;
	std::optional<BoundValue> maxSize;
};

template <class V>
struct ExtractConstraint {
	static constexpr void apply(Constraints &) noexcept {}
};

template <auto Threshold>
struct ExtractConstraint<rfl::Minimum<Threshold>> {
	static constexpr void apply(Constraints &c) noexcept { c.minimum = BoundValue::from(Threshold); }
};

template <auto Threshold>
struct ExtractConstraint<rfl::ExclusiveMinimum<Threshold>> {
	static constexpr void apply(Constraints &c) noexcept { c.exclusiveMinimum = BoundValue::from(Threshold); }
};

template <auto Threshold>
struct ExtractConstraint<rfl::Maximum<Threshold>> {
	static constexpr void apply(Constraints &c) noexcept { c.maximum = BoundValue::from(Threshold); }
};

template <auto Threshold>
struct ExtractConstraint<rfl::ExclusiveMaximum<Threshold>> {
	static constexpr void apply(Constraints &c) noexcept { c.exclusiveMaximum = BoundValue::from(Threshold); }
};

template <auto Threshold>
struct ExtractConstraint<rfl::EqualTo<Threshold>> {
	static constexpr void apply(Constraints &c) noexcept { c.equalTo = BoundValue::from(Threshold); }
};

template <class Inner>
struct ExtractConstraint<rfl::Size<Inner>> {
	static constexpr void apply(Constraints &c) noexcept
	{
		Constraints sz;
		ExtractConstraint<Inner>::apply(sz);
		if (sz.minimum)
			c.minSize = sz.minimum;
		if (sz.maximum)
			c.maxSize = sz.maximum;
	}
};

template <class First, class... Rest>
struct ExtractConstraint<rfl::AllOf<First, Rest...>> {
	static constexpr void apply(Constraints &c) noexcept
	{
		ExtractConstraint<First>::apply(c);
		(ExtractConstraint<Rest>::apply(c), ...);
	}
};

// ----------------------------------------------------------------------------
// 3. Field wrapper peeling (presence, nullability, docs, deprecation, validators)
// ----------------------------------------------------------------------------

enum class Presence {
	Required,   // Plain T or rfl::Present<T> (must be present on the wire)
	Optional,   // std::optional<T> (omittable AND accepts null)
	Omittable,  // rfl::Omittable<T> (omittable; rejects null unless T is nullable)
	DefaultVal, // rfl::DefaultVal<T> or Metadata::default_if_missing
};

template <class T>
struct FieldTypeInfo {
	using ValueType = std::remove_cvref_t<T>;
	using ValidatedType = std::remove_cvref_t<T>;
	static constexpr Presence presence = Presence::Required;
	static constexpr bool nullable = false;
	static constexpr std::string_view inlineDescription = {};
	static constexpr std::string_view inlineDeprecation = {};
	static constexpr void collect_constraints(Constraints &) noexcept {}
};

template <class T>
struct FieldTypeInfo<rfl::Omittable<T>> {
	using Inner = FieldTypeInfo<T>;
	using ValueType = typename Inner::ValueType;
	using ValidatedType = typename Inner::ValidatedType;
	static constexpr Presence presence = Presence::Omittable;
	static constexpr bool nullable = Inner::nullable;
	static constexpr std::string_view inlineDescription = Inner::inlineDescription;
	static constexpr std::string_view inlineDeprecation = Inner::inlineDeprecation;
	static constexpr void collect_constraints(Constraints &c) noexcept { Inner::collect_constraints(c); }
};

template <class T>
struct FieldTypeInfo<rfl::Present<T>> {
	using Inner = FieldTypeInfo<T>;
	using ValueType = typename Inner::ValueType;
	using ValidatedType = typename Inner::ValidatedType;
	static constexpr Presence presence = Presence::Required;
	static constexpr bool nullable = Inner::nullable;
	static constexpr std::string_view inlineDescription = Inner::inlineDescription;
	static constexpr std::string_view inlineDeprecation = Inner::inlineDeprecation;
	static constexpr void collect_constraints(Constraints &c) noexcept { Inner::collect_constraints(c); }
};

template <class T>
struct FieldTypeInfo<std::optional<T>> {
	using Inner = FieldTypeInfo<T>;
	using ValueType = typename Inner::ValueType;
	using ValidatedType = typename Inner::ValidatedType;
	static constexpr Presence presence = Presence::Optional;
	static constexpr bool nullable = true;
	static constexpr std::string_view inlineDescription = Inner::inlineDescription;
	static constexpr std::string_view inlineDeprecation = Inner::inlineDeprecation;
	static constexpr void collect_constraints(Constraints &c) noexcept { Inner::collect_constraints(c); }
};

template <class T>
struct FieldTypeInfo<rfl::DefaultVal<T>> {
	using Inner = FieldTypeInfo<T>;
	using ValueType = typename Inner::ValueType;
	using ValidatedType = typename Inner::ValidatedType;
	static constexpr Presence presence = Presence::DefaultVal;
	static constexpr bool nullable = Inner::nullable;
	static constexpr std::string_view inlineDescription = Inner::inlineDescription;
	static constexpr std::string_view inlineDeprecation = Inner::inlineDeprecation;
	static constexpr void collect_constraints(Constraints &c) noexcept { Inner::collect_constraints(c); }
};

template <auto Desc, class T>
struct FieldTypeInfo<rfl::Description<Desc, T>> {
	using Inner = FieldTypeInfo<T>;
	using ValueType = typename Inner::ValueType;
	using ValidatedType = typename Inner::ValidatedType;
	static constexpr Presence presence = Inner::presence;
	static constexpr bool nullable = Inner::nullable;
	static constexpr std::string_view inlineDescription = Desc.string_view();
	static constexpr std::string_view inlineDeprecation = Inner::inlineDeprecation;
	static constexpr void collect_constraints(Constraints &c) noexcept { Inner::collect_constraints(c); }
};

template <auto Msg, auto Desc, class T>
struct FieldTypeInfo<rfl::Deprecated<Msg, Desc, T>> {
	using Inner = FieldTypeInfo<T>;
	using ValueType = typename Inner::ValueType;
	using ValidatedType = typename Inner::ValidatedType;
	static constexpr Presence presence = Inner::presence;
	static constexpr bool nullable = Inner::nullable;
	static constexpr std::string_view inlineDescription = Desc.string_view();
	static constexpr std::string_view inlineDeprecation = Msg.string_view();
	static constexpr void collect_constraints(Constraints &c) noexcept { Inner::collect_constraints(c); }
};

template <auto WireName, class T>
struct FieldTypeInfo<rfl::Rename<WireName, T>> {
	using Inner = FieldTypeInfo<T>;
	using ValueType = typename Inner::ValueType;
	using ValidatedType = typename Inner::ValidatedType;
	static constexpr Presence presence = Inner::presence;
	static constexpr bool nullable = Inner::nullable;
	static constexpr std::string_view inlineDescription = Inner::inlineDescription;
	static constexpr std::string_view inlineDeprecation = Inner::inlineDeprecation;
	static constexpr void collect_constraints(Constraints &c) noexcept { Inner::collect_constraints(c); }
};

template <class T, class V, class... Vs>
struct FieldTypeInfo<rfl::Validator<T, V, Vs...>> {
	using Inner = FieldTypeInfo<T>;
	using ValueType = typename Inner::ValueType;
	using ValidatedType = rfl::Validator<T, V, Vs...>;
	static constexpr Presence presence = Inner::presence;
	static constexpr bool nullable = Inner::nullable;
	static constexpr std::string_view inlineDescription = Inner::inlineDescription;
	static constexpr std::string_view inlineDeprecation = Inner::inlineDeprecation;
	static constexpr void collect_constraints(Constraints &c) noexcept
	{
		ExtractConstraint<V>::apply(c);
		(ExtractConstraint<Vs>::apply(c), ...);
		Inner::collect_constraints(c);
	}
};

// ----------------------------------------------------------------------------
// 4. Public-only struct field visitor: for_each_field<Struct, Ps...>(visitor)
// ----------------------------------------------------------------------------

template <class Owner, class RawFieldType>
struct FieldDescriptor {
	using OwnerType = Owner;
	using FieldType = RawFieldType;
	using Info = FieldTypeInfo<RawFieldType>;
	using ValueType = typename Info::ValueType;
	using ValidatedType = typename Info::ValidatedType;

	std::string_view wireName;
	Presence presence;
	bool nullable;
	bool skipRead;
	bool skipWrite;
	std::string_view description;
	std::string_view deprecationMessage;
	Constraints constraints;

	constexpr bool isOptional() const noexcept { return presence != Presence::Required; }
};

namespace detail {

template <class Owner, class FieldTuple, std::size_t... Is, class Fn>
void visit_fields_impl(std::span<const rfl::FieldMeta> meta, bool structDefaultIfMissing, std::index_sequence<Is...>, Fn &&fn)
{
	auto visit_one = [&]<std::size_t I>() {
		using F = rfl::tuple_element_t<I, FieldTuple>;
		using RawT = typename F::Type;
		using Info = FieldTypeInfo<RawT>;

		const std::string_view wireName = F::name();
		const auto m = find_field_meta(meta, wireName);

		Presence pres = Info::presence;
		if ((structDefaultIfMissing || (m && m->default_if_missing)) && pres == Presence::Required)
			pres = Presence::DefaultVal;

		std::string_view desc = Info::inlineDescription;
		if (m && !m->description.empty())
			desc = m->description;

		std::string_view depr = Info::inlineDeprecation;
		if (m && !m->deprecation_message.empty())
			depr = m->deprecation_message;

		Constraints constraints;
		Info::collect_constraints(constraints);

		const FieldDescriptor<Owner, RawT> fd{
			.wireName = wireName,
			.presence = pres,
			.nullable = Info::nullable,
			.skipRead = m ? m->skip_read : false,
			.skipWrite = m ? m->skip_write : false,
			.description = desc,
			.deprecationMessage = depr,
			.constraints = constraints,
		};
		fn(fd);
	};

	(visit_one.template operator()<Is>(), ...);
}

template <class T>
struct is_nothing_or_empty : std::false_type {};

template <>
struct is_nothing_or_empty<rfl::Nothing> : std::true_type {};

} // namespace detail

template <class Struct, class... Ps, class Fn>
void for_each_field(Fn &&fn)
{
	using U = unwrap_readonly_t<Struct>;
	if constexpr (std::is_same_v<U, rfl::Nothing> || std::is_empty_v<U>) {
		(void)fn;
		return;
	} else {
		using NT = rfl::named_tuple_t<U, Ps...>;
		constexpr std::size_t N = NT::size();
		if constexpr (N > 0) {
			const auto meta = field_metadata_of<Struct>();
			detail::visit_fields_impl<U, typename NT::Fields>(
				meta, struct_default_if_missing_of<Struct>(), std::make_index_sequence<N>{},
				std::forward<Fn>(fn));
		}
	}
}

// ----------------------------------------------------------------------------
// 5. Public-only procedure group visitor: for_each_procedure<Group>(visitor)
// ----------------------------------------------------------------------------

template <class P>
struct ProcedureTraits {
	using ProcedureType = P;
	using Payload = typename P::Payload;
	using Success = typename P::Success;
	using Errors = typename P::Errors;

	static constexpr std::string_view name() noexcept { return P::name.string_view(); }
};

template <class Proc>
struct ProcedureTag {
	using type = Proc;
	static constexpr std::string_view name() noexcept { return ProcedureTraits<Proc>::name(); }
};

namespace detail {

template <class Tuple, std::size_t... Is, class Fn>
void visit_procedures_impl(std::index_sequence<Is...>, Fn &&fn)
{
	(fn(ProcedureTag<std::tuple_element_t<Is, Tuple>>{}), ...);
}

} // namespace detail

template <class GroupTuple, class Fn>
void for_each_procedure(Fn &&fn)
{
	constexpr std::size_t N = std::tuple_size_v<GroupTuple>;
	detail::visit_procedures_impl<GroupTuple>(std::make_index_sequence<N>{}, std::forward<Fn>(fn));
}

// ----------------------------------------------------------------------------
// 6. Type classification helpers (public C++ type traits)
// ----------------------------------------------------------------------------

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

} // namespace ObsWebSocket::Protocol::Introspect
