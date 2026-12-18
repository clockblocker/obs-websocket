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

// Interim Qt keyword collision guard: upstream reflect-cpp headers
// (rfl/json/internal/DirectJsonReader.hpp, rfl/rpc/internal/JsonFrame.hpp)
// use `slots` and `emit` as identifiers, which collide with Qt's macros when
// QT_NO_KEYWORDS is not defined.
#pragma push_macro("slots")
#pragma push_macro("emit")
#undef slots
#undef emit
#include <rfl/Metadata.hpp>
#include <rfl/Omittable.hpp>
#include <rfl/SchemaName.hpp>
#include <rfl/Size.hpp>
#include <rfl/Validator.hpp>
#include <rfl/comparisons.hpp>
#include <rfl/json/Raw.hpp>
#pragma pop_macro("emit")
#pragma pop_macro("slots")

#include "Enums.h"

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

template <>
struct Metadata<ObsWebSocket::Protocol::IncomingWireEnvelope> {
	static constexpr std::array<FieldMeta, 3> fields = {{
		{.name = "op", .description = "WebSocketOpCode operation code"},
		{.name = "d", .description = "Raw JSON object payload for the operation"},
		{.name = "requestTypeLegacy", .description = "Legacy 4.x sentinel", .rename = "request-type"},
	}};
};

template <>
struct Metadata<ObsWebSocket::Protocol::HelloAuthentication> {
	static constexpr std::string_view description = "Authentication challenge parameters sent in OpCode 0 Hello";
	static constexpr std::array<FieldMeta, 2> fields = {{
		{.name = "challenge", .description = "Base64-encoded challenge string"},
		{.name = "salt", .description = "Base64-encoded salt string"},
	}};
};

template <>
struct Metadata<ObsWebSocket::Protocol::HelloData> {
	static constexpr std::string_view description = "OpCode 0 Hello message payload";
	static constexpr std::array<FieldMeta, 4> fields = {{
		{.name = "obsStudioVersion", .description = "Current OBS Studio version"},
		{.name = "obsWebSocketVersion", .description = "Current obs-websocket version"},
		{.name = "rpcVersion", .description = "Current obs-websocket RPC version"},
		{.name = "authentication", .description = "Authentication parameters if authentication is required"},
	}};
};

template <>
struct Metadata<ObsWebSocket::Protocol::IdentifyData> {
	static constexpr std::string_view description = "OpCode 1 Identify message payload";
	static constexpr std::array<FieldMeta, 3> fields = {{
		{.name = "rpcVersion", .description = "Requested obs-websocket RPC version"},
		{.name = "authentication", .description = "Authentication string computed from challenge and salt"},
		{.name = "eventSubscriptions", .description = "Bitmask of EventSubscription values to subscribe to"},
	}};
};

template <>
struct Metadata<ObsWebSocket::Protocol::IdentifiedData> {
	static constexpr std::string_view description = "OpCode 2 Identified message payload";
	static constexpr std::array<FieldMeta, 1> fields = {{
		{.name = "negotiatedRpcVersion", .description = "Negotiated obs-websocket RPC version"},
	}};
};

template <>
struct Metadata<ObsWebSocket::Protocol::ReidentifyData> {
	static constexpr std::string_view description = "OpCode 3 Reidentify message payload";
	static constexpr std::array<FieldMeta, 1> fields = {{
		{.name = "eventSubscriptions", .description = "Updated bitmask of EventSubscription values"},
	}};
};

template <>
struct Metadata<ObsWebSocket::Protocol::EventData> {
	static constexpr std::string_view description = "OpCode 5 Event message payload";
	static constexpr std::array<FieldMeta, 3> fields = {{
		{.name = "eventType", .description = "Name of the emitted event"},
		{.name = "eventIntent", .description = "EventSubscription intent bit for this event"},
		{.name = "eventData", .description = "Event-specific data object, omitted when empty"},
	}};
};

template <>
struct Metadata<ObsWebSocket::Protocol::RequestEnvelopeData> {
	static constexpr std::string_view description = "OpCode 6 Request message payload";
	static constexpr std::array<FieldMeta, 3> fields = {{
		{.name = "requestType", .description = "Name of the request to execute"},
		{.name = "requestId", .description = "Client-supplied request correlation identifier"},
		{.name = "requestData", .description = "Optional request parameters object"},
	}};
};

template <>
struct Metadata<ObsWebSocket::Protocol::RequestStatusPayload> {
	static constexpr std::string_view description = "Status object returned in OpCode 7/9 responses";
	static constexpr std::array<FieldMeta, 3> fields = {{
		{.name = "result", .description = "True if the request succeeded, false otherwise"},
		{.name = "code", .description = "RequestStatus numeric code"},
		{.name = "comment", .description = "Optional human-readable comment for errors or notes"},
	}};
};

template <>
struct Metadata<ObsWebSocket::Protocol::RequestResponseData> {
	static constexpr std::string_view description = "OpCode 7 RequestResponse message payload";
	static constexpr std::array<FieldMeta, 4> fields = {{
		{.name = "requestType", .description = "Echoed request type name"},
		{.name = "requestId", .description = "Echoed request identifier"},
		{.name = "requestStatus", .description = "Execution status of the request"},
		{.name = "responseData", .description = "Optional response payload object"},
	}};
};

template <>
struct Metadata<ObsWebSocket::Protocol::RequestBatchItem> {
	static constexpr std::string_view description = "Single request entry inside an OpCode 8 RequestBatch";
	static constexpr std::array<FieldMeta, 5> fields = {{
		{.name = "requestType", .description = "Name of the request to execute"},
		{.name = "requestId", .description = "Optional per-item correlation identifier"},
		{.name = "requestData", .description = "Optional request parameters object"},
		{.name = "inputVariables", .description = "Optional batch variable substitutions into requestData"},
		{.name = "outputVariables", .description = "Optional batch variable captures from responseData"},
	}};
};

template <>
struct Metadata<ObsWebSocket::Protocol::RequestBatchData> {
	static constexpr std::string_view description = "OpCode 8 RequestBatch message payload";
	static constexpr std::array<FieldMeta, 5> fields = {{
		{.name = "requestId", .description = "Batch correlation identifier"},
		{.name = "haltOnFailure", .description = "When true, stop executing remaining requests after a failure"},
		{.name = "executionType", .description = "RequestBatchExecutionType mode (defaults to SerialRealtime)"},
		{.name = "variables", .description = "Optional initial batch variables object (unsupported in Parallel mode)"},
		{.name = "requests", .description = "Ordered list of requests to execute"},
	}};
};

template <>
struct Metadata<ObsWebSocket::Protocol::RequestBatchResponseData> {
	static constexpr std::string_view description = "OpCode 9 RequestBatchResponse message payload";
	static constexpr std::array<FieldMeta, 2> fields = {{
		{.name = "requestId", .description = "Echoed batch correlation identifier"},
		{.name = "results", .description = "Ordered list of RequestResponse results"},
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
