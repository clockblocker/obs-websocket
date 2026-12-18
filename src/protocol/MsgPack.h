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
#include <string>
#include <string_view>
#include <vector>

#include <rfl/Result.hpp>

namespace ObsWebSocket::Protocol::MsgPack {

/// Maximum nesting depth permitted during MessagePack/JSON wire transcoding.
inline constexpr int kMaxDepth = 128;

/// Decodes a single RFC-compliant MessagePack value directly into compact
/// RFC 8259 JSON text without allocating an intermediate DOM tree.
///
/// Rejects truncated inputs, trailing bytes, excessive nesting depth,
/// non-string map keys, binary/ext payloads (not representable in JSON
/// without loss), and non-finite IEEE-754 floats (NaN/Infinity).
rfl::Result<std::string> DecodeToJson(std::string_view msgpackBytes, int maxDepth = kMaxDepth);

/// Encodes a single RFC 8259 JSON value directly into MessagePack binary bytes
/// without allocating an intermediate DOM tree.
///
/// Produces canonical compact MessagePack encodings compatible with
/// `@msgpack/msgpack`, `msgpack-python`, and `nlohmann::json::from_msgpack`.
rfl::Result<std::string> EncodeFromJson(std::string_view jsonText, int maxDepth = kMaxDepth);

} // namespace ObsWebSocket::Protocol::MsgPack
