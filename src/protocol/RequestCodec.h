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

#include <cctype>
#include <cstddef>
#include <optional>
#include <string>
#include <string_view>
#include <utility>
#include <variant>
#include <vector>

// Interim Qt keyword collision guard (see Envelopes.h).
#pragma push_macro("slots")
#pragma push_macro("emit")
#undef slots
#undef emit
#include <rfl.hpp>
#include <rfl/EnumNamesOnly.hpp>
#include <rfl/Generic.hpp>
#include <rfl/json.hpp>
#include <rfl/json/Raw.hpp>
#include <rfl/rpc/Validation.hpp>
#pragma pop_macro("emit")
#pragma pop_macro("slots")

#include "../requesthandler/types/RequestStatus.h"
#include "Envelopes.h"
#include "RflIntrospectShim.h"

namespace ObsWebSocket::Protocol {

// ============================================================================
// Zero-DOM raw JSON classification helpers
// ============================================================================

inline std::string_view TrimJsonWs(std::string_view s) noexcept
{
	while (!s.empty() && (s.front() == ' ' || s.front() == '\t' || s.front() == '\n' || s.front() == '\r'))
		s.remove_prefix(1);
	while (!s.empty() && (s.back() == ' ' || s.back() == '\t' || s.back() == '\n' || s.back() == '\r'))
		s.remove_suffix(1);
	return s;
}

inline std::string_view TrimJsonWhitespace(std::string_view s) noexcept
{
	return TrimJsonWs(s);
}

inline bool IsRawJsonNull(std::string_view s) noexcept
{
	const auto t = TrimJsonWs(s);
	return t.empty() || t == "null";
}

inline bool IsRawJsonObject(std::string_view s) noexcept
{
	const auto t = TrimJsonWs(s);
	return t.size() >= 2 && t.front() == '{' && t.back() == '}';
}

inline bool IsRawJsonEmptyObject(std::string_view s) noexcept
{
	const auto t = TrimJsonWs(s);
	if (t.size() < 2 || t.front() != '{' || t.back() != '}')
		return false;
	return TrimJsonWs(t.substr(1, t.size() - 2)).empty();
}

inline bool IsRawJsonArray(std::string_view s) noexcept
{
	const auto t = TrimJsonWs(s);
	return t.size() >= 2 && t.front() == '[' && t.back() == ']';
}

inline bool IsRawJsonString(std::string_view s) noexcept
{
	const auto t = TrimJsonWs(s);
	return t.size() >= 2 && t.front() == '"' && t.back() == '"';
}

inline bool IsRawJsonBool(std::string_view s) noexcept
{
	const auto t = TrimJsonWs(s);
	return t == "true" || t == "false";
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

// ============================================================================
// Structured error mapping: rfl::Error -> OBS RequestStatus + field issues
// ============================================================================

struct MappedRequestError {
	RequestStatus::RequestStatus statusCode = RequestStatus::InvalidRequestField;
	std::string comment;
	std::vector<rfl::rpc::Issue> issues;
};

std::string FormatIssuePath(const std::vector<rfl::rpc::PathSegment> &path);

namespace detail {

/// Inspects whether a top-level field in `rawJson` is explicitly `null`.
/// Used only on the error cold path so required fields given explicit `null`
/// preserve OBS v5's `RequestStatus::MissingRequestField (300)` contract
/// (matching legacy `Request::ValidateBasic`).
bool IsPathExplicitlyNull(std::string_view rawJson, const std::vector<rfl::rpc::PathSegment> &path);

} // namespace detail

/// Maps a reflect-cpp native JSON parse/validation error into an exact OBS v5
/// `RequestStatus` code, human-readable comment, and structured `rfl::rpc::Issue`
/// list with exact field paths.
MappedRequestError MapErrorToRequestStatus(const rfl::Error &err, std::string_view rawJson = {});

/// Shared cold-path error constructors (out-of-line in RequestCodec.cpp so
/// per-DTO ParseRequest / ParseRequestData templates stay compact).
MappedRequestError MakeNonObjectRequestDataError();
MappedRequestError MakeParseRequestDataError(bool hasRequestData, const rfl::Error &err, std::string_view rawRequestData);
void PopulateNonObjectRequestError(RequestStatus::RequestStatus &statusCode, std::string &comment);
void PopulateParseRequestError(bool hasRequestData, const rfl::Error &err, std::string_view rawRequestData,
			       RequestStatus::RequestStatus &statusCode, std::string &comment);

// ============================================================================
// Native zero-DOM request decode & response/event encode
// ============================================================================

/// Parses and validates `rawRequestData` directly into typed C++ struct `T`
/// via reflect-cpp's native zero-DOM JSON reader (no runtime yyjson, no
/// nlohmann::json intermediate). Always enforces `rfl::EnumNamesOnly` so
/// string enums strictly reject numeric fallback strings.
template <class T, class... Ps>
inline std::variant<T, MappedRequestError> ParseRequestData(bool hasRequestData, std::string_view rawRequestData)
{
	if (hasRequestData && !IsRawJsonObject(rawRequestData)) [[unlikely]]
		return MakeNonObjectRequestDataError();

	const std::string_view payload = hasRequestData ? rawRequestData : std::string_view("{}");
	auto parsed = rfl::json::read<T, rfl::EnumNamesOnly, Ps...>(payload);
	if (!parsed) [[unlikely]]
		return MakeParseRequestDataError(hasRequestData, parsed.error(), rawRequestData);
	return std::move(*parsed);
}

template <class T, class... Ps>
inline std::variant<T, MappedRequestError> ParseRequestData(bool hasRequestData, const rfl::json::Raw &rawRequestData)
{
	return ParseRequestData<T, Ps...>(hasRequestData, rawRequestData.str());
}

/// Serializes any typed C++ protocol DTO directly into a compact `rfl::json::Raw`
/// via reflect-cpp's native zero-DOM JSON writer.
template <class T, class... Ps>
inline rfl::json::Raw EncodeRaw(const T &value)
{
	return rfl::json::Raw::from_trusted_string(rfl::json::write<Ps...>(value));
}

/// Serializes an OutgoingEnvelope<PayloadT> directly to a compact JSON string.
template <class PayloadT, class... Ps>
inline std::string EncodeEnvelope(WebSocketOpCode::WebSocketOpCode opCode, const PayloadT &payload)
{
	return rfl::json::write<Ps...>(OutgoingEnvelope<PayloadT>{static_cast<uint8_t>(opCode), payload});
}

/// Helper for handlers to construct a typed validation failure using
/// compile-time-checked `rfl::rpc::FieldIssues<T>`.
template <class T>
inline MappedRequestError MakeFieldError(RequestStatus::RequestStatus statusCode, const rfl::rpc::FieldIssues<T> &fieldIssues,
					 std::string commentOverride = {})
{
	auto invalid = fieldIssues.to_invalid_params();
	return MappedRequestError{
		.statusCode = statusCode,
		.comment = commentOverride.empty() ? invalid.summary() : std::move(commentOverride),
		.issues = std::move(invalid.issues.value()),
	};
}

} // namespace ObsWebSocket::Protocol
