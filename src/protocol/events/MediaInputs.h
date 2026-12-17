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
#include <vector>

#include "../CommonTypes.h"
#include "../ContractMeta.h"

namespace ObsWebSocket::Protocol {

struct MediaInputPlaybackStartedEventData {
	std::string inputName;
	std::string inputUuid;
};

struct MediaInputPlaybackEndedEventData {
	std::string inputName;
	std::string inputUuid;
};

struct MediaInputActionTriggeredEventData {
	std::string inputName;
	std::string inputUuid;
	ObsMediaInputAction mediaAction = OBS_WEBSOCKET_MEDIA_INPUT_ACTION_NONE;
};

} // namespace ObsWebSocket::Protocol

namespace rfl {

template <>
struct Metadata<ObsWebSocket::Protocol::MediaInputPlaybackStartedEventData> {
	static constexpr std::array<FieldMeta, 2> fields = {{
		{.name = "inputName", .description = "Name of the input"},
		{.name = "inputUuid", .description = "UUID of the input"},
	}};
};

template <>
struct Metadata<ObsWebSocket::Protocol::MediaInputPlaybackEndedEventData> {
	static constexpr std::array<FieldMeta, 2> fields = {{
		{.name = "inputName", .description = "Name of the input"},
		{.name = "inputUuid", .description = "UUID of the input"},
	}};
};

template <>
struct Metadata<ObsWebSocket::Protocol::MediaInputActionTriggeredEventData> {
	static constexpr std::array<FieldMeta, 3> fields = {{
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

using MediaInputPlaybackStartedEvent = EventProcedure<"MediaInputPlaybackStarted", MediaInputPlaybackStartedEventData>;
template <>
struct EventContract<MediaInputPlaybackStartedEvent> {
	static constexpr EventContractMeta meta{
		.eventType = "MediaInputPlaybackStarted",
		.description = "A media input has started playing.",
		.subscription = EventSubscription::MediaInputs,
		.eventSubscriptionName = "MediaInputs",
		.category = "media inputs",
		.complexity = 2,
		.initialVersion = "5.0.0",
		.rpcVersion = -1,
	};
};

using MediaInputPlaybackEndedEvent = EventProcedure<"MediaInputPlaybackEnded", MediaInputPlaybackEndedEventData>;
template <>
struct EventContract<MediaInputPlaybackEndedEvent> {
	static constexpr EventContractMeta meta{
		.eventType = "MediaInputPlaybackEnded",
		.description = "A media input has finished playing.",
		.subscription = EventSubscription::MediaInputs,
		.eventSubscriptionName = "MediaInputs",
		.category = "media inputs",
		.complexity = 2,
		.initialVersion = "5.0.0",
		.rpcVersion = -1,
	};
};

using MediaInputActionTriggeredEvent = EventProcedure<"MediaInputActionTriggered", MediaInputActionTriggeredEventData>;
template <>
struct EventContract<MediaInputActionTriggeredEvent> {
	static constexpr EventContractMeta meta{
		.eventType = "MediaInputActionTriggered",
		.description = "An action has been performed on an input.",
		.subscription = EventSubscription::MediaInputs,
		.eventSubscriptionName = "MediaInputs",
		.category = "media inputs",
		.complexity = 2,
		.initialVersion = "5.0.0",
		.rpcVersion = -1,
	};
};

} // namespace ObsWebSocket::Protocol
