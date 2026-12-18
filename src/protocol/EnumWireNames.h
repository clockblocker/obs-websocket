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

#include <rfl/EnumNames.hpp>
#include <rfl/SchemaName.hpp>

#include "../eventhandler/types/EventSubscription.h"
#include "../requesthandler/types/RequestBatchExecutionType.h"
#include "../requesthandler/types/RequestStatus.h"
#include "../websocketserver/types/WebSocketCloseCode.h"
#include "../websocketserver/types/WebSocketOpCode.h"
#include "ObsProtocolEnums.h"

// ============================================================================
// rfl::EnumNames specializations for wide-range / bitmask OBS protocol enums
// (values outside enchantum's default [-128, 128] scan window).
// Kept wire-only with zero catalog prose so runtime codecs stay decoupled from
// exporter documentation in src/protocol/catalog/EnumCatalog.h.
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
