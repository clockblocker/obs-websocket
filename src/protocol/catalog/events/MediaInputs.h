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

#include <rfl/SchemaName.hpp>

#include "../../events/MediaInputs.h"
#include "../CatalogMeta.h"

namespace rfl {

template <>
struct Documentation<ObsWebSocket::Protocol::MediaInputPlaybackStartedEventData, ObsWebSocket::Protocol::ObsCatalog> {
	static constexpr std::array<FieldDoc, 2> fields = {{
		{.name = "inputName", .description = "Name of the input"},
		{.name = "inputUuid", .description = "UUID of the input"},
	}};
};

template <>
struct Documentation<ObsWebSocket::Protocol::MediaInputPlaybackEndedEventData, ObsWebSocket::Protocol::ObsCatalog> {
	static constexpr std::array<FieldDoc, 2> fields = {{
		{.name = "inputName", .description = "Name of the input"},
		{.name = "inputUuid", .description = "UUID of the input"},
	}};
};

template <>
struct Documentation<ObsWebSocket::Protocol::MediaInputActionTriggeredEventData, ObsWebSocket::Protocol::ObsCatalog> {
	static constexpr std::array<FieldDoc, 3> fields = {{
		{.name = "inputName", .description = "Name of the input"},
		{.name = "inputUuid", .description = "UUID of the input"},
		{.name = "mediaAction", .description = "Action performed on the input. See `ObsMediaInputAction` enum"},
	}};
};


template <> struct SchemaName<ObsWebSocket::Protocol::MediaInputPlaybackStartedEventData> { static constexpr std::string_view value = "MediaInputPlaybackStartedEventData"; };
template <> struct SchemaName<ObsWebSocket::Protocol::MediaInputPlaybackEndedEventData> { static constexpr std::string_view value = "MediaInputPlaybackEndedEventData"; };
template <> struct SchemaName<ObsWebSocket::Protocol::MediaInputActionTriggeredEventData> { static constexpr std::string_view value = "MediaInputActionTriggeredEventData"; };

} // namespace rfl

namespace ObsWebSocket::Protocol {

template <>
struct EventContract<MediaInputPlaybackStartedEvent> {
	static constexpr EventContractMeta meta{
		.eventType = EventRuntimeInfo<MediaInputPlaybackStartedEvent>::meta.eventType,
		.description = "A media input has started playing.",
		.subscription = EventRuntimeInfo<MediaInputPlaybackStartedEvent>::meta.subscription,
		.eventSubscriptionName = "MediaInputs",
		.category = "media inputs",
		.complexity = 2,
		.initialVersion = "5.0.0",
		.rpcVersion = -1,
	};
};

template <>
struct EventContract<MediaInputPlaybackEndedEvent> {
	static constexpr EventContractMeta meta{
		.eventType = EventRuntimeInfo<MediaInputPlaybackEndedEvent>::meta.eventType,
		.description = "A media input has finished playing.",
		.subscription = EventRuntimeInfo<MediaInputPlaybackEndedEvent>::meta.subscription,
		.eventSubscriptionName = "MediaInputs",
		.category = "media inputs",
		.complexity = 2,
		.initialVersion = "5.0.0",
		.rpcVersion = -1,
	};
};

template <>
struct EventContract<MediaInputActionTriggeredEvent> {
	static constexpr EventContractMeta meta{
		.eventType = EventRuntimeInfo<MediaInputActionTriggeredEvent>::meta.eventType,
		.description = "An action has been performed on an input.",
		.subscription = EventRuntimeInfo<MediaInputActionTriggeredEvent>::meta.subscription,
		.eventSubscriptionName = "MediaInputs",
		.category = "media inputs",
		.complexity = 2,
		.initialVersion = "5.0.0",
		.rpcVersion = -1,
	};
};

} // namespace ObsWebSocket::Protocol
