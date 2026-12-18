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

#include <string_view>

#include <rfl/json/Raw.hpp>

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

} // namespace ObsWebSocket::Protocol
