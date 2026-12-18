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
#include <string_view>

#include "../Envelopes.h"
#include "../types/Audio.h"
#include "../types/Ui.h"
#include "../types/Video.h"
#include "CatalogMeta.h"

namespace ObsWebSocket::Protocol::CatalogMeta {

// ============================================================================
// Exporter-only prose for shared domain DTOs and WebSocket v5 wire envelopes
// ============================================================================

template <>
struct StructProse<KeyModifiers> {
	static constexpr std::string_view description = "Object containing key modifiers to apply";
	static constexpr std::array<FieldProse, 4> fields = {{
		{.name = "shift", .description = "Press Shift"},
		{.name = "control", .description = "Press CTRL"},
		{.name = "alt", .description = "Press ALT"},
		{.name = "command", .description = "Press CMD (Mac)"},
	}};
};

template <>
struct StructProse<CanvasVideoSettings> {
	static constexpr std::string_view description = "Video settings of an OBS canvas";
	static constexpr std::array<FieldProse, 6> fields = {{
		{.name = "fpsNumerator", .description = "Numerator of the fractional FPS value"},
		{.name = "fpsDenominator", .description = "Denominator of the fractional FPS value"},
		{.name = "baseWidth", .description = "Width of the base (canvas) resolution in pixels"},
		{.name = "baseHeight", .description = "Height of the base (canvas) resolution in pixels"},
		{.name = "outputWidth", .description = "Width of the output resolution in pixels"},
		{.name = "outputHeight", .description = "Height of the output resolution in pixels"},
	}};
};

template <>
struct StructProse<InputAudioTracks> {
	static constexpr std::string_view description = "Enable states of OBS audio mixer tracks 1-6";
	static constexpr std::array<FieldProse, 6> fields = {{
		{.name = "1", .description = "Audio track 1 enabled"},
		{.name = "2", .description = "Audio track 2 enabled"},
		{.name = "3", .description = "Audio track 3 enabled"},
		{.name = "4", .description = "Audio track 4 enabled"},
		{.name = "5", .description = "Audio track 5 enabled"},
		{.name = "6", .description = "Audio track 6 enabled"},
	}};
};

template <>
struct StructProse<InputAudioTracksPatch> {
	static constexpr std::string_view description = "Partial audio track enable states to apply";
	static constexpr std::array<FieldProse, 6> fields = {{
		{.name = "1", .description = "Audio track 1 enabled"},
		{.name = "2", .description = "Audio track 2 enabled"},
		{.name = "3", .description = "Audio track 3 enabled"},
		{.name = "4", .description = "Audio track 4 enabled"},
		{.name = "5", .description = "Audio track 5 enabled"},
		{.name = "6", .description = "Audio track 6 enabled"},
	}};
};

template <>
struct StructProse<IncomingWireEnvelope> {
	static constexpr std::string_view description{};
	static constexpr std::array<FieldProse, 3> fields = {{
		{.name = "op", .description = "WebSocketOpCode operation code"},
		{.name = "d", .description = "Raw JSON object payload for the operation"},
		{.name = "request-type", .description = "Legacy 4.x sentinel"},
	}};
};

template <>
struct StructProse<HelloAuthentication> {
	static constexpr std::string_view description = "Authentication challenge parameters sent in OpCode 0 Hello";
	static constexpr std::array<FieldProse, 2> fields = {{
		{.name = "challenge", .description = "Base64-encoded challenge string"},
		{.name = "salt", .description = "Base64-encoded salt string"},
	}};
};

template <>
struct StructProse<HelloData> {
	static constexpr std::string_view description = "OpCode 0 Hello message payload";
	static constexpr std::array<FieldProse, 4> fields = {{
		{.name = "obsStudioVersion", .description = "Current OBS Studio version"},
		{.name = "obsWebSocketVersion", .description = "Current obs-websocket version"},
		{.name = "rpcVersion", .description = "Current obs-websocket RPC version"},
		{.name = "authentication", .description = "Authentication parameters if authentication is required"},
	}};
};

template <>
struct StructProse<IdentifyData> {
	static constexpr std::string_view description = "OpCode 1 Identify message payload";
	static constexpr std::array<FieldProse, 3> fields = {{
		{.name = "rpcVersion", .description = "Requested obs-websocket RPC version"},
		{.name = "authentication", .description = "Authentication string computed from challenge and salt"},
		{.name = "eventSubscriptions", .description = "Bitmask of EventSubscription values to subscribe to"},
	}};
};

template <>
struct StructProse<IdentifiedData> {
	static constexpr std::string_view description = "OpCode 2 Identified message payload";
	static constexpr std::array<FieldProse, 1> fields = {{
		{.name = "negotiatedRpcVersion", .description = "Negotiated obs-websocket RPC version"},
	}};
};

template <>
struct StructProse<ReidentifyData> {
	static constexpr std::string_view description = "OpCode 3 Reidentify message payload";
	static constexpr std::array<FieldProse, 1> fields = {{
		{.name = "eventSubscriptions", .description = "Updated bitmask of EventSubscription values"},
	}};
};

template <>
struct StructProse<EventData> {
	static constexpr std::string_view description = "OpCode 5 Event message payload";
	static constexpr std::array<FieldProse, 3> fields = {{
		{.name = "eventType", .description = "Name of the emitted event"},
		{.name = "eventIntent", .description = "EventSubscription intent bit for this event"},
		{.name = "eventData", .description = "Event-specific data object, omitted when empty"},
	}};
};

template <>
struct StructProse<RequestEnvelopeData> {
	static constexpr std::string_view description = "OpCode 6 Request message payload";
	static constexpr std::array<FieldProse, 3> fields = {{
		{.name = "requestType", .description = "Name of the request to execute"},
		{.name = "requestId", .description = "Client-supplied request correlation identifier"},
		{.name = "requestData", .description = "Optional request parameters object"},
	}};
};

template <>
struct StructProse<RequestStatusPayload> {
	static constexpr std::string_view description = "Status object returned in OpCode 7/9 responses";
	static constexpr std::array<FieldProse, 3> fields = {{
		{.name = "result", .description = "True if the request succeeded, false otherwise"},
		{.name = "code", .description = "RequestStatus numeric code"},
		{.name = "comment", .description = "Optional human-readable comment for errors or notes"},
	}};
};

template <>
struct StructProse<RequestResponseData> {
	static constexpr std::string_view description = "OpCode 7 RequestResponse message payload";
	static constexpr std::array<FieldProse, 4> fields = {{
		{.name = "requestType", .description = "Echoed request type name"},
		{.name = "requestId", .description = "Echoed request identifier"},
		{.name = "requestStatus", .description = "Execution status of the request"},
		{.name = "responseData", .description = "Optional response payload object"},
	}};
};

template <>
struct StructProse<RequestBatchItem> {
	static constexpr std::string_view description = "Single request entry inside an OpCode 8 RequestBatch";
	static constexpr std::array<FieldProse, 5> fields = {{
		{.name = "requestType", .description = "Name of the request to execute"},
		{.name = "requestId", .description = "Optional per-item correlation identifier"},
		{.name = "requestData", .description = "Optional request parameters object"},
		{.name = "inputVariables", .description = "Optional batch variable substitutions into requestData"},
		{.name = "outputVariables", .description = "Optional batch variable captures from responseData"},
	}};
};

template <>
struct StructProse<RequestBatchData> {
	static constexpr std::string_view description = "OpCode 8 RequestBatch message payload";
	static constexpr std::array<FieldProse, 5> fields = {{
		{.name = "requestId", .description = "Batch correlation identifier"},
		{.name = "haltOnFailure", .description = "When true, stop executing remaining requests after a failure"},
		{.name = "executionType", .description = "RequestBatchExecutionType mode (defaults to SerialRealtime)"},
		{.name = "variables", .description = "Optional initial batch variables object (unsupported in Parallel mode)"},
		{.name = "requests", .description = "Ordered list of requests to execute"},
	}};
};

template <>
struct StructProse<RequestBatchResponseData> {
	static constexpr std::string_view description = "OpCode 9 RequestBatchResponse message payload";
	static constexpr std::array<FieldProse, 2> fields = {{
		{.name = "requestId", .description = "Echoed batch correlation identifier"},
		{.name = "results", .description = "Ordered list of RequestResponse results"},
	}};
};

} // namespace ObsWebSocket::Protocol::CatalogMeta
