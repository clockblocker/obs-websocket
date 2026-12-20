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

#include <string>
#include <utility>

#include <rfl/Ref.hpp>
#include <rfl/Result.hpp>
#include <rfl/Validator.hpp>
#include <rfl/json/Raw.hpp>

#include "../RawJsonHelpers.h"

namespace ObsWebSocket::Protocol {

// ============================================================================
// Zero-DOM validated dynamic JSON object wrappers
// ============================================================================
// Distinct from bare `rfl::json::Raw` (which represents `Any`, e.g. persistent
// data slot values): these validate at parse time that the JSON value is an
// object (and optionally non-empty) without allocating any intermediate DOM.

struct NonNullJsonConstraint {
	static rfl::Result<rfl::json::Raw> validate(rfl::json::Raw raw) noexcept
	{
		if (IsRawJsonNull(raw.str()))
			return rfl::error("Field is required.");
		return raw;
	}

	template <class T>
	static rfl::parsing::schema::ValidationType to_schema()
	{
		return rfl::parsing::schema::ValidationType{rfl::parsing::schema::ValidationType::AllOf{}};
	}
	template <class T, class Type>
	static Type to_schema_type()
	{
		auto any = rfl::Ref<Type>::make(Type{typename Type::Any{}});
		return Type{typename Type::AnyOf{{Type{typename Type::Boolean{}}, Type{typename Type::Double{}},
			Type{typename Type::String{}}, Type{typename Type::TypedArray{any}}, Type{typename Type::StringMap{any}}}}};
	}
};

struct JsonObjectConstraint {
	static rfl::Result<rfl::json::Raw> validate(rfl::json::Raw raw) noexcept
	{
		if (!IsRawJsonObject(raw.str()))
			return rfl::error("Could not cast to Object.");
		return raw;
	}

	template <class T>
	static rfl::parsing::schema::ValidationType to_schema()
	{
		return rfl::parsing::schema::ValidationType{rfl::parsing::schema::ValidationType::AllOf{}};
	}
	template <class T, class Type>
	static Type to_schema_type()
	{
		return Type{typename Type::StringMap{rfl::Ref<Type>::make(Type{typename Type::Any{}})}};
	}
};

struct NonEmptyJsonObjectConstraint {
	static rfl::Result<rfl::json::Raw> validate(rfl::json::Raw raw) noexcept
	{
		if (!IsRawJsonObject(raw.str()))
			return rfl::error("Could not cast to Object.");
		if (IsRawJsonEmptyObject(raw.str()))
			return rfl::error("Size validation failed: object must not be empty.");
		return raw;
	}

	template <class T>
	static rfl::parsing::schema::ValidationType to_schema()
	{
		return rfl::parsing::schema::ValidationType{rfl::parsing::schema::ValidationType::Size{
			.size_limit_ = rfl::Ref<rfl::parsing::schema::ValidationType>::make(
				rfl::parsing::schema::ValidationType{rfl::parsing::schema::ValidationType::Minimum{
					.value_ = rfl::parsing::schema::ValidationType::BoundValue(1),
				}})}};
	}
	template <class T, class Type>
	static Type to_schema_type()
	{
		return JsonObjectConstraint::template to_schema_type<T, Type>();
	}
};

using NonNullRawJson = rfl::Validator<rfl::json::Raw, NonNullJsonConstraint>;
using RawJsonObject = rfl::Validator<rfl::json::Raw, JsonObjectConstraint>;
using NonEmptyRawJsonObject = rfl::Validator<rfl::json::Raw, NonEmptyJsonObjectConstraint>;

inline RawJsonObject MakeEmptyRawJsonObject()
{
	return RawJsonObject(rfl::json::Raw::from_trusted_string("{}"));
}

inline RawJsonObject MakeRawJsonObjectFromTrusted(std::string jsonObj)
{
	if (!IsRawJsonObject(jsonObj))
		return MakeEmptyRawJsonObject();
	return RawJsonObject(rfl::json::Raw::from_trusted_string(std::move(jsonObj)));
}

/// Validates that a raw JSON value is a JSON object (and optionally non-empty).
inline bool ValidateRawJsonObject(const rfl::json::Raw &raw, bool allowEmpty) noexcept
{
	if (!IsRawJsonObject(raw.str()))
		return false;
	if (!allowEmpty && IsRawJsonEmptyObject(raw.str()))
		return false;
	return true;
}

} // namespace ObsWebSocket::Protocol
