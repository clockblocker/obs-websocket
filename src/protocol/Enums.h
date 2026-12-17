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
#include <string_view>
#include <tuple>
#include <utility>

#include <rfl/EnumNames.hpp>
#include <rfl/Literal.hpp>
#include <rfl/SchemaName.hpp>
#include <rfl/enums.hpp>

#include "../eventhandler/types/EventSubscription.h"
#include "../requesthandler/types/RequestBatchExecutionType.h"
#include "../requesthandler/types/RequestStatus.h"
#include "../websocketserver/types/WebSocketCloseCode.h"
#include "../websocketserver/types/WebSocketOpCode.h"
#include "ObsProtocolEnums.h"

// ============================================================================
// rfl::EnumNames specializations for wide-range / bitmask OBS protocol enums
// (values outside enchantum's default [-128, 128] scan window).
// ============================================================================

namespace rfl {

template <>
struct EnumNames<EventSubscription::EventSubscription> {
	static constexpr std::array<EnumOverride<EventSubscription::EventSubscription>, 18> overrides = {{
		{EventSubscription::None, "None"},
		{EventSubscription::General, "General"},
		{EventSubscription::Config, "Config"},
		{EventSubscription::Scenes, "Scenes"},
		{EventSubscription::Inputs, "Inputs"},
		{EventSubscription::Transitions, "Transitions"},
		{EventSubscription::Filters, "Filters"},
		{EventSubscription::Outputs, "Outputs"},
		{EventSubscription::SceneItems, "SceneItems"},
		{EventSubscription::MediaInputs, "MediaInputs"},
		{EventSubscription::Vendors, "Vendors"},
		{EventSubscription::Ui, "Ui"},
		{EventSubscription::Canvases, "Canvases"},
		{EventSubscription::All, "All"},
		{EventSubscription::InputVolumeMeters, "InputVolumeMeters"},
		{EventSubscription::InputActiveStateChanged, "InputActiveStateChanged"},
		{EventSubscription::InputShowStateChanged, "InputShowStateChanged"},
		{EventSubscription::SceneItemTransformChanged, "SceneItemTransformChanged"},
	}};
};

template <>
struct EnumNames<RequestStatus::RequestStatus> {
	static constexpr std::array<EnumOverride<RequestStatus::RequestStatus>, 34> overrides = {{
		{RequestStatus::Unknown, "Unknown"},
		{RequestStatus::NoError, "NoError"},
		{RequestStatus::Success, "Success"},
		{RequestStatus::MissingRequestType, "MissingRequestType"},
		{RequestStatus::UnknownRequestType, "UnknownRequestType"},
		{RequestStatus::GenericError, "GenericError"},
		{RequestStatus::UnsupportedRequestBatchExecutionType, "UnsupportedRequestBatchExecutionType"},
		{RequestStatus::NotReady, "NotReady"},
		{RequestStatus::MissingRequestField, "MissingRequestField"},
		{RequestStatus::MissingRequestData, "MissingRequestData"},
		{RequestStatus::InvalidRequestField, "InvalidRequestField"},
		{RequestStatus::InvalidRequestFieldType, "InvalidRequestFieldType"},
		{RequestStatus::RequestFieldOutOfRange, "RequestFieldOutOfRange"},
		{RequestStatus::RequestFieldEmpty, "RequestFieldEmpty"},
		{RequestStatus::TooManyRequestFields, "TooManyRequestFields"},
		{RequestStatus::OutputRunning, "OutputRunning"},
		{RequestStatus::OutputNotRunning, "OutputNotRunning"},
		{RequestStatus::OutputPaused, "OutputPaused"},
		{RequestStatus::OutputNotPaused, "OutputNotPaused"},
		{RequestStatus::OutputDisabled, "OutputDisabled"},
		{RequestStatus::StudioModeActive, "StudioModeActive"},
		{RequestStatus::StudioModeNotActive, "StudioModeNotActive"},
		{RequestStatus::ResourceNotFound, "ResourceNotFound"},
		{RequestStatus::ResourceAlreadyExists, "ResourceAlreadyExists"},
		{RequestStatus::InvalidResourceType, "InvalidResourceType"},
		{RequestStatus::NotEnoughResources, "NotEnoughResources"},
		{RequestStatus::InvalidResourceState, "InvalidResourceState"},
		{RequestStatus::InvalidInputKind, "InvalidInputKind"},
		{RequestStatus::ResourceNotConfigurable, "ResourceNotConfigurable"},
		{RequestStatus::InvalidFilterKind, "InvalidFilterKind"},
		{RequestStatus::ResourceCreationFailed, "ResourceCreationFailed"},
		{RequestStatus::ResourceActionFailed, "ResourceActionFailed"},
		{RequestStatus::RequestProcessingFailed, "RequestProcessingFailed"},
		{RequestStatus::CannotAct, "CannotAct"},
	}};
};

template <>
struct EnumNames<WebSocketCloseCode::WebSocketCloseCode> {
	static constexpr std::array<EnumOverride<WebSocketCloseCode::WebSocketCloseCode>, 13> overrides = {{
		{WebSocketCloseCode::DontClose, "DontClose"},
		{WebSocketCloseCode::UnknownReason, "UnknownReason"},
		{WebSocketCloseCode::MessageDecodeError, "MessageDecodeError"},
		{WebSocketCloseCode::MissingDataField, "MissingDataField"},
		{WebSocketCloseCode::InvalidDataFieldType, "InvalidDataFieldType"},
		{WebSocketCloseCode::InvalidDataFieldValue, "InvalidDataFieldValue"},
		{WebSocketCloseCode::UnknownOpCode, "UnknownOpCode"},
		{WebSocketCloseCode::NotIdentified, "NotIdentified"},
		{WebSocketCloseCode::AlreadyIdentified, "AlreadyIdentified"},
		{WebSocketCloseCode::AuthenticationFailed, "AuthenticationFailed"},
		{WebSocketCloseCode::UnsupportedRpcVersion, "UnsupportedRpcVersion"},
		{WebSocketCloseCode::SessionInvalidated, "SessionInvalidated"},
		{WebSocketCloseCode::UnsupportedFeature, "UnsupportedFeature"},
	}};
};

template <>
struct SchemaName<ObsOutputState> {
	static constexpr std::string_view value = "ObsOutputState";
};

template <>
struct SchemaName<ObsMediaInputAction> {
	static constexpr std::string_view value = "ObsMediaInputAction";
};

} // namespace rfl

namespace ObsWebSocket::Protocol {

// ============================================================================
// Wire-level string enum types mirroring libobs enums (OBS-header independent)
// ============================================================================

enum class ObsSourceType : uint8_t {
	OBS_SOURCE_TYPE_INPUT = 0,
	OBS_SOURCE_TYPE_FILTER = 1,
	OBS_SOURCE_TYPE_TRANSITION = 2,
	OBS_SOURCE_TYPE_SCENE = 3,
};

enum class ObsMonitoringType : uint8_t {
	OBS_MONITORING_TYPE_NONE = 0,
	OBS_MONITORING_TYPE_MONITOR_ONLY = 1,
	OBS_MONITORING_TYPE_MONITOR_AND_OUTPUT = 2,
};

enum class ObsMediaState : uint8_t {
	OBS_MEDIA_STATE_NONE = 0,
	OBS_MEDIA_STATE_PLAYING = 1,
	OBS_MEDIA_STATE_OPENING = 2,
	OBS_MEDIA_STATE_BUFFERING = 3,
	OBS_MEDIA_STATE_PAUSED = 4,
	OBS_MEDIA_STATE_STOPPED = 5,
	OBS_MEDIA_STATE_ENDED = 6,
	OBS_MEDIA_STATE_ERROR = 7,
};

enum class ObsBoundsType : uint8_t {
	OBS_BOUNDS_NONE = 0,
	OBS_BOUNDS_STRETCH = 1,
	OBS_BOUNDS_SCALE_INNER = 2,
	OBS_BOUNDS_SCALE_OUTER = 3,
	OBS_BOUNDS_SCALE_TO_WIDTH = 4,
	OBS_BOUNDS_SCALE_TO_HEIGHT = 5,
	OBS_BOUNDS_MAX_ONLY = 6,
};

enum class ObsBlendingType : uint8_t {
	OBS_BLEND_NORMAL = 0,
	OBS_BLEND_ADDITIVE = 1,
	OBS_BLEND_SUBTRACT = 2,
	OBS_BLEND_SCREEN = 3,
	OBS_BLEND_MULTIPLY = 4,
	OBS_BLEND_LIGHTEN = 5,
	OBS_BLEND_DARKEN = 6,
};

enum class ObsBlendingMethod : uint8_t {
	OBS_BLEND_METHOD_DEFAULT = 0,
	OBS_BLEND_METHOD_SRGB_OFF = 1,
};

enum class ObsDeinterlaceMode : uint8_t {
	OBS_DEINTERLACE_MODE_DISABLE = 0,
	OBS_DEINTERLACE_MODE_DISCARD = 1,
	OBS_DEINTERLACE_MODE_RETRO = 2,
	OBS_DEINTERLACE_MODE_BLEND = 3,
	OBS_DEINTERLACE_MODE_BLEND_2X = 4,
	OBS_DEINTERLACE_MODE_LINEAR = 5,
	OBS_DEINTERLACE_MODE_LINEAR_2X = 6,
	OBS_DEINTERLACE_MODE_YADIF = 7,
	OBS_DEINTERLACE_MODE_YADIF_2X = 8,
};

enum class ObsDeinterlaceFieldOrder : uint8_t {
	OBS_DEINTERLACE_FIELD_ORDER_TOP = 0,
	OBS_DEINTERLACE_FIELD_ORDER_BOTTOM = 1,
};

using VideoMixType = rfl::Literal<
	"OBS_WEBSOCKET_VIDEO_MIX_TYPE_PREVIEW",
	"OBS_WEBSOCKET_VIDEO_MIX_TYPE_PROGRAM",
	"OBS_WEBSOCKET_VIDEO_MIX_TYPE_MULTIVIEW">;

using PersistentDataRealm = rfl::Literal<
	"OBS_WEBSOCKET_DATA_REALM_GLOBAL",
	"OBS_WEBSOCKET_DATA_REALM_PROFILE">;

// ============================================================================
// OBS protocol catalog metadata for the 7 published protocol enums
// ============================================================================

struct EnumIdentifierMeta {
	std::string_view identifier;
	std::string_view description;
	std::string_view initialVersion = "5.0.0";
	int rpcVersion = -1; // -1 == latest protocol RPC version, not deprecated
	/// Optional literal string representation for protocol.json `enumValue`
	/// (used for bitmask expressions like "(1 << 0)" or legacy "-1" string).
	/// When empty, numeric enums emit their reflected underlying integer and
	/// string enums emit their reflected enumerator name.
	std::string_view valueExpression = {};
};

template <class EnumT>
struct ProtocolEnumCatalog;

template <>
struct ProtocolEnumCatalog<EventSubscription::EventSubscription> {
	static constexpr std::string_view enumType = "EventSubscription";
	static constexpr bool isStringEnum = false;
	static constexpr std::array<EnumIdentifierMeta, 18> entries = {{
		{"None", "Subcription value used to disable all events.", "5.0.0", -1, {}},
		{"General", "Subscription value to receive events in the `General` category.", "5.0.0", -1, "(1 << 0)"},
		{"Config", "Subscription value to receive events in the `Config` category.", "5.0.0", -1, "(1 << 1)"},
		{"Scenes", "Subscription value to receive events in the `Scenes` category.", "5.0.0", -1, "(1 << 2)"},
		{"Inputs", "Subscription value to receive events in the `Inputs` category.", "5.0.0", -1, "(1 << 3)"},
		{"Transitions", "Subscription value to receive events in the `Transitions` category.", "5.0.0", -1, "(1 << 4)"},
		{"Filters", "Subscription value to receive events in the `Filters` category.", "5.0.0", -1, "(1 << 5)"},
		{"Outputs", "Subscription value to receive events in the `Outputs` category.", "5.0.0", -1, "(1 << 6)"},
		{"SceneItems", "Subscription value to receive events in the `SceneItems` category.", "5.0.0", -1, "(1 << 7)"},
		{"MediaInputs", "Subscription value to receive events in the `MediaInputs` category.", "5.0.0", -1, "(1 << 8)"},
		{"Vendors", "Subscription value to receive the `VendorEvent` event.", "5.0.0", -1, "(1 << 9)"},
		{"Ui", "Subscription value to receive events in the `Ui` category.", "5.0.0", -1, "(1 << 10)"},
		{"Canvases", "Subscription value to receive events in the `Canvases` category.", "5.7.0", -1, "(1 << 11)"},
		{"All", "Helper to receive all non-high-volume events.", "5.0.0", -1,
		 "(General | Config | Scenes | Inputs | Transitions | Filters | Outputs | SceneItems | MediaInputs | Vendors | Ui | Canvases)"},
		{"InputVolumeMeters", "Subscription value to receive the `InputVolumeMeters` high-volume event.", "5.0.0", -1,
		 "(1 << 16)"},
		{"InputActiveStateChanged", "Subscription value to receive the `InputActiveStateChanged` high-volume event.",
		 "5.0.0", -1, "(1 << 17)"},
		{"InputShowStateChanged", "Subscription value to receive the `InputShowStateChanged` high-volume event.", "5.0.0",
		 -1, "(1 << 18)"},
		{"SceneItemTransformChanged",
		 "Subscription value to receive the `SceneItemTransformChanged` high-volume event.", "5.0.0", -1, "(1 << 19)"},
	}};
};

template <>
struct ProtocolEnumCatalog<RequestBatchExecutionType::RequestBatchExecutionType> {
	static constexpr std::string_view enumType = "RequestBatchExecutionType";
	static constexpr bool isStringEnum = false;
	static constexpr std::array<EnumIdentifierMeta, 4> entries = {{
		{"None", "Not a request batch.", "5.0.0", -1, "-1"},
		{"SerialRealtime",
		 "A request batch which processes all requests serially, as fast as possible.\n\n"
		 "Note: To introduce artificial delay, use the `Sleep` request and the `sleepMillis` request field.",
		 "5.0.0", -1, {}},
		{"SerialFrame",
		 "A request batch type which processes all requests serially, in sync with the graphics thread. Designed to\n"
		 "provide high accuracy for animations.\n\n"
		 "Note: To introduce artificial delay, use the `Sleep` request and the `sleepFrames` request field.",
		 "5.0.0", -1, {}},
		{"Parallel",
		 "A request batch type which processes all requests using all available threads in the thread pool.\n\n"
		 "Note: This is mainly experimental, and only really shows its colors during requests which require lots of\n"
		 "active processing, like `GetSourceScreenshot`.",
		 "5.0.0", -1, {}},
	}};
};

template <>
struct ProtocolEnumCatalog<RequestStatus::RequestStatus> {
	static constexpr std::string_view enumType = "RequestStatus";
	static constexpr bool isStringEnum = false;
	static constexpr std::array<EnumIdentifierMeta, 34> entries = {{
		{"Unknown", "Unknown status, should never be used.", "5.0.0", -1, {}},
		{"NoError", "For internal use to signify a successful field check.", "5.0.0", -1, {}},
		{"Success", "The request has succeeded.", "5.0.0", -1, {}},
		{"MissingRequestType", "The `requestType` field is missing from the request data.", "5.0.0", -1, {}},
		{"UnknownRequestType", "The request type is invalid or does not exist.", "5.0.0", -1, {}},
		{"GenericError",
		 "Generic error code.\n\n"
		 "Note: A comment is required to be provided by obs-websocket.",
		 "5.0.0", -1, {}},
		{"UnsupportedRequestBatchExecutionType", "The request batch execution type is not supported.", "5.0.0", -1, {}},
		{"NotReady",
		 "The server is not ready to handle the request.\n\n"
		 "Note: This usually occurs during OBS scene collection change or exit. Requests may be tried again after a delay if this code is given.",
		 "5.3.0", -1, {}},
		{"MissingRequestField", "A required request field is missing.", "5.0.0", -1, {}},
		{"MissingRequestData", "The request does not have a valid requestData object.", "5.0.0", -1, {}},
		{"InvalidRequestField",
		 "Generic invalid request field message.\n\n"
		 "Note: A comment is required to be provided by obs-websocket.",
		 "5.0.0", -1, {}},
		{"InvalidRequestFieldType", "A request field has the wrong data type.", "5.0.0", -1, {}},
		{"RequestFieldOutOfRange", "A request field (number) is outside of the allowed range.", "5.0.0", -1, {}},
		{"RequestFieldEmpty", "A request field (string or array) is empty and cannot be.", "5.0.0", -1, {}},
		{"TooManyRequestFields",
		 "There are too many request fields (eg. a request takes two optionals, where only one is allowed at a time).",
		 "5.0.0", -1, {}},
		{"OutputRunning", "An output is running and cannot be in order to perform the request.", "5.0.0", -1, {}},
		{"OutputNotRunning", "An output is not running and should be.", "5.0.0", -1, {}},
		{"OutputPaused", "An output is paused and should not be.", "5.0.0", -1, {}},
		{"OutputNotPaused", "An output is not paused and should be.", "5.0.0", -1, {}},
		{"OutputDisabled", "An output is disabled and should not be.", "5.0.0", -1, {}},
		{"StudioModeActive", "Studio mode is active and cannot be.", "5.0.0", -1, {}},
		{"StudioModeNotActive", "Studio mode is not active and should be.", "5.0.0", -1, {}},
		{"ResourceNotFound",
		 "The resource was not found.\n\n"
		 "Note: Resources are any kind of object in obs-websocket, like inputs, profiles, outputs, etc.",
		 "5.0.0", -1, {}},
		{"ResourceAlreadyExists", "The resource already exists.", "5.0.0", -1, {}},
		{"InvalidResourceType", "The type of resource found is invalid.", "5.0.0", -1, {}},
		{"NotEnoughResources", "There are not enough instances of the resource in order to perform the request.", "5.0.0",
		 -1, {}},
		{"InvalidResourceState",
		 "The state of the resource is invalid. For example, if the resource is blocked from being accessed.", "5.0.0", -1,
		 {}},
		{"InvalidInputKind", "The specified input (obs_source_t-OBS_SOURCE_TYPE_INPUT) had the wrong kind.", "5.0.0", -1,
		 {}},
		{"ResourceNotConfigurable",
		 "The resource does not support being configured.\n\n"
		 "This is particularly relevant to transitions, where they do not always have changeable settings.",
		 "5.0.0", -1, {}},
		{"InvalidFilterKind", "The specified filter (obs_source_t-OBS_SOURCE_TYPE_FILTER) had the wrong kind.", "5.0.0",
		 -1, {}},
		{"ResourceCreationFailed", "Creating the resource failed.", "5.0.0", -1, {}},
		{"ResourceActionFailed", "Performing an action on the resource failed.", "5.0.0", -1, {}},
		{"RequestProcessingFailed",
		 "Processing the request failed unexpectedly.\n\n"
		 "Note: A comment is required to be provided by obs-websocket.",
		 "5.0.0", -1, {}},
		{"CannotAct", "The combination of request fields cannot be used to perform an action.", "5.0.0", -1, {}},
	}};
};

template <>
struct ProtocolEnumCatalog<ObsOutputState> {
	static constexpr std::string_view enumType = "ObsOutputState";
	static constexpr bool isStringEnum = true;
	static constexpr std::array<EnumIdentifierMeta, 9> entries = {{
		{"OBS_WEBSOCKET_OUTPUT_UNKNOWN", "Unknown state.", "5.0.0", -1, {}},
		{"OBS_WEBSOCKET_OUTPUT_STARTING", "The output is starting.", "5.0.0", -1, {}},
		{"OBS_WEBSOCKET_OUTPUT_STARTED", "The input has started.", "5.0.0", -1, {}},
		{"OBS_WEBSOCKET_OUTPUT_STOPPING", "The output is stopping.", "5.0.0", -1, {}},
		{"OBS_WEBSOCKET_OUTPUT_STOPPED", "The output has stopped.", "5.0.0", -1, {}},
		{"OBS_WEBSOCKET_OUTPUT_RECONNECTING", "The output has disconnected and is reconnecting.", "5.0.0", -1, {}},
		{"OBS_WEBSOCKET_OUTPUT_RECONNECTED", "The output has reconnected successfully.", "5.1.0", -1, {}},
		{"OBS_WEBSOCKET_OUTPUT_PAUSED", "The output is now paused.", "5.1.0", -1, {}},
		{"OBS_WEBSOCKET_OUTPUT_RESUMED", "The output has been resumed (unpaused).", "5.0.0", -1, {}},
	}};
};

template <>
struct ProtocolEnumCatalog<ObsMediaInputAction> {
	static constexpr std::string_view enumType = "ObsMediaInputAction";
	static constexpr bool isStringEnum = true;
	static constexpr std::array<EnumIdentifierMeta, 7> entries = {{
		{"OBS_WEBSOCKET_MEDIA_INPUT_ACTION_NONE", "No action.", "5.0.0", -1, {}},
		{"OBS_WEBSOCKET_MEDIA_INPUT_ACTION_PLAY", "Play the media input.", "5.0.0", -1, {}},
		{"OBS_WEBSOCKET_MEDIA_INPUT_ACTION_PAUSE", "Pause the media input.", "5.0.0", -1, {}},
		{"OBS_WEBSOCKET_MEDIA_INPUT_ACTION_STOP", "Stop the media input.", "5.0.0", -1, {}},
		{"OBS_WEBSOCKET_MEDIA_INPUT_ACTION_RESTART", "Restart the media input.", "5.0.0", -1, {}},
		{"OBS_WEBSOCKET_MEDIA_INPUT_ACTION_NEXT", "Go to the next playlist item.", "5.0.0", -1, {}},
		{"OBS_WEBSOCKET_MEDIA_INPUT_ACTION_PREVIOUS", "Go to the previous playlist item.", "5.0.0", -1, {}},
	}};
};

template <>
struct ProtocolEnumCatalog<WebSocketCloseCode::WebSocketCloseCode> {
	static constexpr std::string_view enumType = "WebSocketCloseCode";
	static constexpr bool isStringEnum = false;
	static constexpr std::array<EnumIdentifierMeta, 13> entries = {{
		{"DontClose", "For internal use only to tell the request handler not to perform any close action.", "5.0.0", -1,
		 {}},
		{"UnknownReason", "Unknown reason, should never be used.", "5.0.0", -1, {}},
		{"MessageDecodeError", "The server was unable to decode the incoming websocket message.", "5.0.0", -1, {}},
		{"MissingDataField", "A data field is required but missing from the payload.", "5.0.0", -1, {}},
		{"InvalidDataFieldType", "A data field's value type is invalid.", "5.0.0", -1, {}},
		{"InvalidDataFieldValue", "A data field's value is invalid.", "5.0.0", -1, {}},
		{"UnknownOpCode", "The specified `op` was invalid or missing.", "5.0.0", -1, {}},
		{"NotIdentified", "The client sent a websocket message without first sending `Identify` message.", "5.0.0", -1, {}},
		{"AlreadyIdentified",
		 "The client sent an `Identify` message while already identified.\n\n"
		 "Note: Once a client has identified, only `Reidentify` may be used to change session parameters.",
		 "5.0.0", -1, {}},
		{"AuthenticationFailed", "The authentication attempt (via `Identify`) failed.", "5.0.0", -1, {}},
		{"UnsupportedRpcVersion", "The server detected the usage of an old version of the obs-websocket RPC protocol.",
		 "5.0.0", -1, {}},
		{"SessionInvalidated",
		 "The websocket session has been invalidated by the obs-websocket server.\n\n"
		 "Note: This is the code used by the `Kick` button in the UI Session List. If you receive this code, you must not automatically reconnect.",
		 "5.0.0", -1, {}},
		{"UnsupportedFeature", "A requested feature is not supported due to hardware/software limitations.", "5.0.0", -1,
		 {}},
	}};
};

template <>
struct ProtocolEnumCatalog<WebSocketOpCode::WebSocketOpCode> {
	static constexpr std::string_view enumType = "WebSocketOpCode";
	static constexpr bool isStringEnum = false;
	static constexpr std::array<EnumIdentifierMeta, 9> entries = {{
		{"Hello", "The initial message sent by obs-websocket to newly connected clients.", "5.0.0", -1, {}},
		{"Identify", "The message sent by a newly connected client to obs-websocket in response to a `Hello`.", "5.0.0", -1,
		 {}},
		{"Identified",
		 "The response sent by obs-websocket to a client after it has successfully identified with obs-websocket.", "5.0.0",
		 -1, {}},
		{"Reidentify", "The message sent by an already-identified client to update identification parameters.", "5.0.0", -1,
		 {}},
		{"Event", "The message sent by obs-websocket containing an event payload.", "5.0.0", -1, {}},
		{"Request", "The message sent by a client to obs-websocket to perform a request.", "5.0.0", -1, {}},
		{"RequestResponse",
		 "The message sent by obs-websocket in response to a particular request from a client.", "5.0.0", -1, {}},
		{"RequestBatch", "The message sent by a client to obs-websocket to perform a batch of requests.", "5.0.0", -1, {}},
		{"RequestBatchResponse",
		 "The message sent by obs-websocket in response to a particular batch of requests from a client.", "5.0.0", -1, {}},
	}};
};

/// Ordered list of the 7 published protocol enums matching docs/generated/protocol.json.
using PublishedProtocolEnums = std::tuple<
	EventSubscription::EventSubscription,
	RequestBatchExecutionType::RequestBatchExecutionType,
	RequestStatus::RequestStatus,
	ObsOutputState,
	ObsMediaInputAction,
	WebSocketCloseCode::WebSocketCloseCode,
	WebSocketOpCode::WebSocketOpCode>;

} // namespace ObsWebSocket::Protocol
