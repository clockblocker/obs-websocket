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
#include <string>
#include <string_view>
#include <vector>

#include <rfl/Omittable.hpp>
#include <rfl/SchemaName.hpp>
#include <rfl/Size.hpp>
#include <rfl/Validator.hpp>
#include <rfl/WireMetadata.hpp>
#include <rfl/comparisons.hpp>
#include <rfl/json/Raw.hpp>

#include "EnumWireNames.h"

namespace ObsWebSocket::Protocol {

using NonEmptyWireString = rfl::Validator<std::string, rfl::Size<rfl::Minimum<1>>>;

// ============================================================================
// WebSocket v5 Wire Envelopes (zero-DOM native rfl::json + rfl::json::Raw)
// ============================================================================

/// Zero-DOM incoming envelope: captures raw `op`, `d`, and optional pre-5.0
/// `request-type` sentinel in a single pass so WebSocketServer_Protocol can
/// emit exact OBS v5 WebSocketCloseCode errors.
struct IncomingWireEnvelope {
	rfl::Omittable<rfl::json::Raw> op;
	rfl::Omittable<rfl::json::Raw> d;
	rfl::Omittable<rfl::json::Raw> requestTypeLegacy;
};

/// Outgoing zero-DOM envelope wrapping any typed OpCode payload `D`.
template <class PayloadT>
struct OutgoingEnvelope {
	uint8_t op;
	PayloadT d;
};

/// Generic raw wire envelope (`{"op": ..., "d": ...}`) for transport forwarding.
struct WireEnvelope {
	uint8_t op = 0;
	rfl::json::Raw d;
};

// ============================================================================
// OpCode 0: Hello
// ============================================================================

struct HelloAuthentication {
	std::string challenge;
	std::string salt;
};

struct HelloData {
	std::string obsStudioVersion;
	std::string obsWebSocketVersion;
	uint8_t rpcVersion = 1;
	rfl::Omittable<HelloAuthentication> authentication;
};

// ============================================================================
// OpCode 1: Identify
// ============================================================================

struct IdentifyData {
	uint8_t rpcVersion = 1;
	rfl::Omittable<std::string> authentication;
	rfl::Omittable<uint64_t> eventSubscriptions;
};

// ============================================================================
// OpCode 2: Identified
// ============================================================================

struct IdentifiedData {
	uint8_t negotiatedRpcVersion = 1;
};

// ============================================================================
// OpCode 3: Reidentify
// ============================================================================

struct ReidentifyData {
	rfl::Omittable<uint64_t> eventSubscriptions;
};

// ============================================================================
// OpCode 5: Event
// ============================================================================

struct EventData {
	NonEmptyWireString eventType;
	uint64_t eventIntent = 0;
	rfl::Omittable<rfl::json::Raw> eventData;
};

// ============================================================================
// OpCode 6: Request
// ============================================================================

struct RequestEnvelopeData {
	std::string requestType;
	rfl::json::Raw requestId;
	rfl::Omittable<rfl::json::Raw> requestData;
};

// ============================================================================
// OpCode 7: RequestResponse
// ============================================================================

struct RequestStatusPayload {
	bool result = false;
	uint16_t code = 0;
	rfl::Omittable<std::string> comment;
};

struct RequestResponseData {
	std::string requestType;
	rfl::Omittable<rfl::json::Raw> requestId;
	RequestStatusPayload requestStatus;
	rfl::Omittable<rfl::json::Raw> responseData;
};

// ============================================================================
// OpCode 8: RequestBatch
// ============================================================================

struct RequestBatchItem {
	/// Kept as raw JSON because OBS handles missing/non-string requestType per
	/// batch item (emitting MissingRequestType in results rather than closing).
	rfl::Omittable<rfl::json::Raw> requestType;
	rfl::Omittable<rfl::json::Raw> requestId;
	rfl::Omittable<rfl::json::Raw> requestData;
	rfl::Omittable<rfl::json::Raw> inputVariables;
	rfl::Omittable<rfl::json::Raw> outputVariables;
};

struct RequestBatchData {
	rfl::json::Raw requestId;
	std::optional<bool> haltOnFailure;
	std::optional<int8_t> executionType;
	std::optional<rfl::json::Raw> variables;
	std::vector<RequestBatchItem> requests;
};

// ============================================================================
// OpCode 9: RequestBatchResponse
// ============================================================================

struct RequestBatchResponseData {
	rfl::json::Raw requestId;
	std::vector<RequestResponseData> results;
};

} // namespace ObsWebSocket::Protocol

namespace rfl {

// Wire-only rename for pre-5.0 `request-type` sentinel detection.
// Catalog descriptions for all envelope DTOs live in exporter-only
// `src/protocol/catalog/CommonProse.h` via `rfl::Documentation<T, ObsCatalog>`.
template <>
struct WireMetadata<ObsWebSocket::Protocol::IncomingWireEnvelope> {
	static constexpr std::array<FieldWireMeta, 1> fields = {{
		{.name = "requestTypeLegacy", .rename = "request-type"},
	}};
};

template <> struct SchemaName<ObsWebSocket::Protocol::HelloAuthentication> { static constexpr std::string_view value = "HelloAuthentication"; };
template <> struct SchemaName<ObsWebSocket::Protocol::HelloData> { static constexpr std::string_view value = "HelloData"; };
template <> struct SchemaName<ObsWebSocket::Protocol::IdentifyData> { static constexpr std::string_view value = "IdentifyData"; };
template <> struct SchemaName<ObsWebSocket::Protocol::IdentifiedData> { static constexpr std::string_view value = "IdentifiedData"; };
template <> struct SchemaName<ObsWebSocket::Protocol::ReidentifyData> { static constexpr std::string_view value = "ReidentifyData"; };
template <> struct SchemaName<ObsWebSocket::Protocol::EventData> { static constexpr std::string_view value = "EventData"; };
template <> struct SchemaName<ObsWebSocket::Protocol::RequestEnvelopeData> { static constexpr std::string_view value = "RequestEnvelopeData"; };
template <> struct SchemaName<ObsWebSocket::Protocol::RequestStatusPayload> { static constexpr std::string_view value = "RequestStatusPayload"; };
template <> struct SchemaName<ObsWebSocket::Protocol::RequestResponseData> { static constexpr std::string_view value = "RequestResponseData"; };
template <> struct SchemaName<ObsWebSocket::Protocol::RequestBatchItem> { static constexpr std::string_view value = "RequestBatchItem"; };
template <> struct SchemaName<ObsWebSocket::Protocol::RequestBatchData> { static constexpr std::string_view value = "RequestBatchData"; };
template <> struct SchemaName<ObsWebSocket::Protocol::RequestBatchResponseData> { static constexpr std::string_view value = "RequestBatchResponseData"; };

} // namespace rfl
