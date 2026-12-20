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

#include "MsgPack.h"

#include <rfl/msgpack/transcode.hpp>

namespace ObsWebSocket::Protocol::MsgPack {

rfl::Result<std::string> DecodeToJson(std::string_view msgpackBytes, int maxDepth)
{
	return rfl::msgpack::native::to_json_string(msgpackBytes, maxDepth);
}

rfl::Result<std::string> EncodeFromJson(std::string_view jsonText, int maxDepth)
{
	return rfl::msgpack::native::from_json_to_string(jsonText, maxDepth);
}

} // namespace ObsWebSocket::Protocol::MsgPack
