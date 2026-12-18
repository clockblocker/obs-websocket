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

#include <array>
#include <cstdint>
#include <optional>
#include <span>
#include <string>
#include <vector>

// Interim Qt keyword collision guard (see Envelopes.h; fixed in reflect-cpp #375).
#pragma push_macro("emit")
#undef emit
#include <rfl/rpc/Types.hpp>
#pragma pop_macro("emit")

#include "../CommonTypes.h"
#include "../ContractMeta.h"

namespace ObsWebSocket::Protocol {

struct GetCanvasListResponse {
	std::vector<CanvasEntry> canvases;
};

} // namespace ObsWebSocket::Protocol

namespace rfl {

template <>
struct Metadata<ObsWebSocket::Protocol::GetCanvasListResponse> {
	static constexpr std::array<FieldMeta, 1> fields = {{
		{.name = "canvases", .description = "Array of canvases"},
	}};
};

template <> struct SchemaName<ObsWebSocket::Protocol::GetCanvasListResponse> { static constexpr std::string_view value = "GetCanvasListResponse"; };

} // namespace rfl

namespace ObsWebSocket::Protocol {

using GetCanvasListProc = rfl::rpc::Procedure<"GetCanvasList", EmptyPayload, GetCanvasListResponse>;
template <>
struct RequestContract<GetCanvasListProc> {
	static constexpr RequestContractMeta meta{
		.description = "Gets an array of canvases in OBS.",
		.category = "canvases",
		.complexity = 3,
		.initialVersion = "5.7.0",
		.rpcVersion = -1,
	};
};

using CanvasesRequestProcedures = rfl::rpc::Group<
	GetCanvasListProc
>;

} // namespace ObsWebSocket::Protocol
