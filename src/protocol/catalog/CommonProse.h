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

#include "../Envelopes.h"
#include "../types/Audio.h"
#include "../types/Ui.h"
#include "../types/Video.h"
#include "CatalogMeta.h"
#include "SelectorProse.h"

namespace ObsWebSocket::Protocol {

// ============================================================================
// Exporter-only `rfl::Documentation<T, ObsCatalog>` for shared domain DTOs
// and WebSocket v5 wire envelopes. Renamed fields (`track1`..`track6`,
// `requestTypeLegacy`) are keyed by C++ member name and resolved cleanly
// through `rfl::WireMetadata<T>` via `rfl::find_field_doc` / `rfl::CatalogDocs`.
// ============================================================================

consteval auto DescribeFields(DocFor<KeyModifiers>)
{
	return rfl::doc("Object containing key modifiers to apply", {
		{.name = "shift", .description = "Press Shift"},
		{.name = "control", .description = "Press CTRL"},
		{.name = "alt", .description = "Press ALT"},
		{.name = "command", .description = "Press CMD (Mac)"},
	});
}

consteval auto DescribeFields(DocFor<CanvasVideoSettings>)
{
	return rfl::doc("Video settings of an OBS canvas", {
		{.name = "fpsNumerator", .description = "Numerator of the fractional FPS value"},
		{.name = "fpsDenominator", .description = "Denominator of the fractional FPS value"},
		{.name = "baseWidth", .description = "Width of the base (canvas) resolution in pixels"},
		{.name = "baseHeight", .description = "Height of the base (canvas) resolution in pixels"},
		{.name = "outputWidth", .description = "Width of the output resolution in pixels"},
		{.name = "outputHeight", .description = "Height of the output resolution in pixels"},
	});
}

consteval auto DescribeFields(DocFor<InputAudioTracks>)
{
	return rfl::doc("Enable states of OBS audio mixer tracks 1-6", {
		{.name = "track1", .description = "Audio track 1 enabled"},
		{.name = "track2", .description = "Audio track 2 enabled"},
		{.name = "track3", .description = "Audio track 3 enabled"},
		{.name = "track4", .description = "Audio track 4 enabled"},
		{.name = "track5", .description = "Audio track 5 enabled"},
		{.name = "track6", .description = "Audio track 6 enabled"},
	});
}

consteval auto DescribeFields(DocFor<InputAudioTracksPatch>)
{
	return rfl::doc("Partial audio track enable states to apply", {
		{.name = "track1", .description = "Audio track 1 enabled"},
		{.name = "track2", .description = "Audio track 2 enabled"},
		{.name = "track3", .description = "Audio track 3 enabled"},
		{.name = "track4", .description = "Audio track 4 enabled"},
		{.name = "track5", .description = "Audio track 5 enabled"},
		{.name = "track6", .description = "Audio track 6 enabled"},
	});
}

consteval auto DescribeFields(DocFor<IncomingWireEnvelope>)
{
	return rfl::doc({
		{.name = "op", .description = "WebSocketOpCode operation code"},
		{.name = "d", .description = "Raw JSON object payload for the operation"},
		{.name = "requestTypeLegacy", .description = "Legacy 4.x sentinel"},
	});
}

consteval auto DescribeFields(DocFor<HelloAuthentication>)
{
	return rfl::doc("Authentication challenge parameters sent in OpCode 0 Hello", {
		{.name = "challenge", .description = "Base64-encoded challenge string"},
		{.name = "salt", .description = "Base64-encoded salt string"},
	});
}

consteval auto DescribeFields(DocFor<HelloData>)
{
	return rfl::doc("OpCode 0 Hello message payload", {
		{.name = "obsStudioVersion", .description = "Current OBS Studio version"},
		{.name = "obsWebSocketVersion", .description = "Current obs-websocket version"},
		{.name = "rpcVersion", .description = "Current obs-websocket RPC version"},
		{.name = "authentication", .description = "Authentication parameters if authentication is required"},
	});
}

consteval auto DescribeFields(DocFor<IdentifyData>)
{
	return rfl::doc("OpCode 1 Identify message payload", {
		{.name = "rpcVersion", .description = "Requested obs-websocket RPC version"},
		{.name = "authentication", .description = "Authentication string computed from challenge and salt"},
		{.name = "eventSubscriptions", .description = "Bitmask of EventSubscription values to subscribe to"},
	});
}

consteval auto DescribeFields(DocFor<IdentifiedData>)
{
	return rfl::doc("OpCode 2 Identified message payload", {
		{.name = "negotiatedRpcVersion", .description = "Negotiated obs-websocket RPC version"},
	});
}

consteval auto DescribeFields(DocFor<ReidentifyData>)
{
	return rfl::doc("OpCode 3 Reidentify message payload", {
		{.name = "eventSubscriptions", .description = "Updated bitmask of EventSubscription values"},
	});
}

consteval auto DescribeFields(DocFor<EventData>)
{
	return rfl::doc("OpCode 5 Event message payload", {
		{.name = "eventType", .description = "Name of the emitted event"},
		{.name = "eventIntent", .description = "EventSubscription intent bit for this event"},
		{.name = "eventData", .description = "Event-specific data object, omitted when empty"},
	});
}

consteval auto DescribeFields(DocFor<RequestEnvelopeData>)
{
	return rfl::doc("OpCode 6 Request message payload", {
		{.name = "requestType", .description = "Name of the request to execute"},
		{.name = "requestId", .description = "Client-supplied request correlation identifier"},
		{.name = "requestData", .description = "Optional request parameters object"},
	});
}

consteval auto DescribeFields(DocFor<RequestStatusPayload>)
{
	return rfl::doc("Status object returned in OpCode 7/9 responses", {
		{.name = "result", .description = "True if the request succeeded, false otherwise"},
		{.name = "code", .description = "RequestStatus numeric code"},
		{.name = "comment", .description = "Optional human-readable comment for errors or notes"},
	});
}

consteval auto DescribeFields(DocFor<RequestResponseData>)
{
	return rfl::doc("OpCode 7 RequestResponse message payload", {
		{.name = "requestType", .description = "Echoed request type name"},
		{.name = "requestId", .description = "Echoed request identifier"},
		{.name = "requestStatus", .description = "Execution status of the request"},
		{.name = "responseData", .description = "Optional response payload object"},
	});
}

consteval auto DescribeFields(DocFor<RequestBatchItem>)
{
	return rfl::doc("Single request entry inside an OpCode 8 RequestBatch", {
		{.name = "requestType", .description = "Name of the request to execute"},
		{.name = "requestId", .description = "Optional per-item correlation identifier"},
		{.name = "requestData", .description = "Optional request parameters object"},
		{.name = "inputVariables", .description = "Optional batch variable substitutions into requestData"},
		{.name = "outputVariables", .description = "Optional batch variable captures from responseData"},
	});
}

consteval auto DescribeFields(DocFor<RequestBatchData>)
{
	return rfl::doc("OpCode 8 RequestBatch message payload", {
		{.name = "requestId", .description = "Batch correlation identifier"},
		{.name = "haltOnFailure", .description = "When true, stop executing remaining requests after a failure"},
		{.name = "executionType", .description = "RequestBatchExecutionType mode (defaults to SerialRealtime)"},
		{.name = "variables", .description = "Optional initial batch variables object (unsupported in Parallel mode)"},
		{.name = "requests", .description = "Ordered list of requests to execute"},
	});
}

consteval auto DescribeFields(DocFor<RequestBatchResponseData>)
{
	return rfl::doc("OpCode 9 RequestBatchResponse message payload", {
		{.name = "requestId", .description = "Echoed batch correlation identifier"},
		{.name = "results", .description = "Ordered list of RequestResponse results"},
	});
}

} // namespace ObsWebSocket::Protocol
