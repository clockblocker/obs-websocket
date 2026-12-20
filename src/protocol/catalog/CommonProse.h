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
// Exporter-only `rfl::doc_section` for shared domain DTOs and WebSocket v5 wire
// envelopes. Renamed fields (`track1`..`track6`, `requestTypeLegacy`) are keyed
// by C++ member name and resolved cleanly through `rfl::WireMetadata<T>` via
// `rfl::find_field_doc` / `rfl::CatalogDocs`.
// ============================================================================

struct CommonProseDocs {
	static constexpr auto entries = []() consteval {
		constexpr auto d = ObsTypeBuilder();
		return rfl::doc_section(
			d.type<KeyModifiers>(
				"Object containing key modifiers to apply",
				rfl::fields({
					{"shift", "Press Shift"},
					{"control", "Press CTRL"},
					{"alt", "Press ALT"},
					{"command", "Press CMD (Mac)"},
				}),
				d.extras({
					{.wireName = "shift", .optionalBehavior = "Not pressed"},
					{.wireName = "control", .optionalBehavior = "Not pressed"},
					{.wireName = "alt", .optionalBehavior = "Not pressed"},
					{.wireName = "command", .optionalBehavior = "Not pressed"},
				})),
			d.type<CanvasVideoSettings>(
				"Video settings of an OBS canvas",
				rfl::fields({
					{"fpsNumerator", "Numerator of the fractional FPS value"},
					{"fpsDenominator", "Denominator of the fractional FPS value"},
					{"baseWidth", "Width of the base (canvas) resolution in pixels"},
					{"baseHeight", "Height of the base (canvas) resolution in pixels"},
					{"outputWidth", "Width of the output resolution in pixels"},
					{"outputHeight", "Height of the output resolution in pixels"},
				})),
			d.type<InputAudioTracks>(
				"Enable states of OBS audio mixer tracks 1-6",
				rfl::fields({
					{"track1", "Audio track 1 enabled"},
					{"track2", "Audio track 2 enabled"},
					{"track3", "Audio track 3 enabled"},
					{"track4", "Audio track 4 enabled"},
					{"track5", "Audio track 5 enabled"},
					{"track6", "Audio track 6 enabled"},
				})),
			d.type<InputAudioTracksPatch>(
				"Partial audio track enable states to apply",
				rfl::fields({
					{"track1", "Audio track 1 enabled"},
					{"track2", "Audio track 2 enabled"},
					{"track3", "Audio track 3 enabled"},
					{"track4", "Audio track 4 enabled"},
					{"track5", "Audio track 5 enabled"},
					{"track6", "Audio track 6 enabled"},
				})),
			d.type<IncomingWireEnvelope>(rfl::fields({
				{"op", "WebSocketOpCode operation code"},
				{"d", "Raw JSON object payload for the operation"},
				{"requestTypeLegacy", "Legacy 4.x sentinel"},
			})),
			d.type<HelloAuthentication>(
				"Authentication challenge parameters sent in OpCode 0 Hello",
				rfl::fields({
					{"challenge", "Base64-encoded challenge string"},
					{"salt", "Base64-encoded salt string"},
				})),
			d.type<HelloData>(
				"OpCode 0 Hello message payload",
				rfl::fields({
					{"obsStudioVersion", "Current OBS Studio version"},
					{"obsWebSocketVersion", "Current obs-websocket version"},
					{"rpcVersion", "Current obs-websocket RPC version"},
					{"authentication", "Authentication parameters if authentication is required"},
				})),
			d.type<IdentifyData>(
				"OpCode 1 Identify message payload",
				rfl::fields({
					{"rpcVersion", "Requested obs-websocket RPC version"},
					{"authentication", "Authentication string computed from challenge and salt"},
					{"eventSubscriptions", "Bitmask of EventSubscription values to subscribe to"},
				})),
			d.type<IdentifiedData>(
				"OpCode 2 Identified message payload",
				rfl::fields({
					{"negotiatedRpcVersion", "Negotiated obs-websocket RPC version"},
				})),
			d.type<ReidentifyData>(
				"OpCode 3 Reidentify message payload",
				rfl::fields({
					{"eventSubscriptions", "Updated bitmask of EventSubscription values"},
				})),
			d.type<EventData>(
				"OpCode 5 Event message payload",
				rfl::fields({
					{"eventType", "Name of the emitted event"},
					{"eventIntent", "EventSubscription intent bit for this event"},
					{"eventData", "Event-specific data object, omitted when empty"},
				})),
			d.type<RequestEnvelopeData>(
				"OpCode 6 Request message payload",
				rfl::fields({
					{"requestType", "Name of the request to execute"},
					{"requestId", "Client-supplied request correlation identifier"},
					{"requestData", "Optional request parameters object"},
				})),
			d.type<RequestStatusPayload>(
				"Status object returned in OpCode 7/9 responses",
				rfl::fields({
					{"result", "True if the request succeeded, false otherwise"},
					{"code", "RequestStatus numeric code"},
					{"comment", "Optional human-readable comment for errors or notes"},
				})),
			d.type<RequestResponseData>(
				"OpCode 7 RequestResponse message payload",
				rfl::fields({
					{"requestType", "Echoed request type name"},
					{"requestId", "Echoed request identifier"},
					{"requestStatus", "Execution status of the request"},
					{"responseData", "Optional response payload object"},
				})),
			d.type<RequestBatchItem>(
				"Single request entry inside an OpCode 8 RequestBatch",
				rfl::fields({
					{"requestType", "Name of the request to execute"},
					{"requestId", "Optional per-item correlation identifier"},
					{"requestData", "Optional request parameters object"},
					{"inputVariables", "Optional batch variable substitutions into requestData"},
					{"outputVariables", "Optional batch variable captures from responseData"},
				})),
			d.type<RequestBatchData>(
				"OpCode 8 RequestBatch message payload",
				rfl::fields({
					{"requestId", "Batch correlation identifier"},
					{"haltOnFailure", "When true, stop executing remaining requests after a failure"},
					{"executionType", "RequestBatchExecutionType mode (defaults to SerialRealtime)"},
					{"variables", "Optional initial batch variables object (unsupported in Parallel mode)"},
					{"requests", "Ordered list of requests to execute"},
				})),
			d.type<RequestBatchResponseData>(
				"OpCode 9 RequestBatchResponse message payload",
				rfl::fields({
					{"requestId", "Echoed batch correlation identifier"},
					{"results", "Ordered list of RequestResponse results"},
				})));
	}();
};

} // namespace ObsWebSocket::Protocol
