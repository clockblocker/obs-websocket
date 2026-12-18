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

#include <rfl/json/Raw.hpp>
#include <rfl/json/write.hpp>

#include "Envelopes.h"

namespace ObsWebSocket::Protocol {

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

} // namespace ObsWebSocket::Protocol
