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

struct CurrentSceneTransitionChangedEventData {
	std::string transitionName;
	std::string transitionUuid;
};

struct CurrentSceneTransitionDurationChangedEventData {
	int64_t transitionDuration = 0;
};

struct SceneTransitionStartedEventData {
	std::string transitionName;
	std::string transitionUuid;
};

struct SceneTransitionEndedEventData {
	std::string transitionName;
	std::string transitionUuid;
};

struct SceneTransitionVideoEndedEventData {
	std::string transitionName;
	std::string transitionUuid;
};

} // namespace ObsWebSocket::Protocol

namespace rfl {

template <>
struct Metadata<ObsWebSocket::Protocol::CurrentSceneTransitionChangedEventData> {
	static constexpr std::array<FieldMeta, 2> fields = {{
		{.name = "transitionName", .description = "Name of the new transition"},
		{.name = "transitionUuid", .description = "UUID of the new transition"},
	}};
};

template <>
struct Metadata<ObsWebSocket::Protocol::CurrentSceneTransitionDurationChangedEventData> {
	static constexpr std::array<FieldMeta, 1> fields = {{
		{.name = "transitionDuration", .description = "Transition duration in milliseconds"},
	}};
};

template <>
struct Metadata<ObsWebSocket::Protocol::SceneTransitionStartedEventData> {
	static constexpr std::array<FieldMeta, 2> fields = {{
		{.name = "transitionName", .description = "Scene transition name"},
		{.name = "transitionUuid", .description = "Scene transition UUID"},
	}};
};

template <>
struct Metadata<ObsWebSocket::Protocol::SceneTransitionEndedEventData> {
	static constexpr std::array<FieldMeta, 2> fields = {{
		{.name = "transitionName", .description = "Scene transition name"},
		{.name = "transitionUuid", .description = "Scene transition UUID"},
	}};
};

template <>
struct Metadata<ObsWebSocket::Protocol::SceneTransitionVideoEndedEventData> {
	static constexpr std::array<FieldMeta, 2> fields = {{
		{.name = "transitionName", .description = "Scene transition name"},
		{.name = "transitionUuid", .description = "Scene transition UUID"},
	}};
};

template <> struct SchemaName<ObsWebSocket::Protocol::CurrentSceneTransitionChangedEventData> { static constexpr std::string_view value = "CurrentSceneTransitionChangedEventData"; };
template <> struct SchemaName<ObsWebSocket::Protocol::CurrentSceneTransitionDurationChangedEventData> { static constexpr std::string_view value = "CurrentSceneTransitionDurationChangedEventData"; };
template <> struct SchemaName<ObsWebSocket::Protocol::SceneTransitionStartedEventData> { static constexpr std::string_view value = "SceneTransitionStartedEventData"; };
template <> struct SchemaName<ObsWebSocket::Protocol::SceneTransitionEndedEventData> { static constexpr std::string_view value = "SceneTransitionEndedEventData"; };
template <> struct SchemaName<ObsWebSocket::Protocol::SceneTransitionVideoEndedEventData> { static constexpr std::string_view value = "SceneTransitionVideoEndedEventData"; };

} // namespace rfl

namespace ObsWebSocket::Protocol {

using CurrentSceneTransitionChangedEvent = EventProcedure<"CurrentSceneTransitionChanged", CurrentSceneTransitionChangedEventData>;
template <>
struct EventContract<CurrentSceneTransitionChangedEvent> {
	static constexpr EventContractMeta meta{
		.eventType = "CurrentSceneTransitionChanged",
		.description = "The current scene transition has changed.",
		.subscription = EventSubscription::Transitions,
		.eventSubscriptionName = "Transitions",
		.category = "transitions",
		.complexity = 2,
		.initialVersion = "5.0.0",
		.rpcVersion = -1,
	};
};

using CurrentSceneTransitionDurationChangedEvent = EventProcedure<"CurrentSceneTransitionDurationChanged", CurrentSceneTransitionDurationChangedEventData>;
template <>
struct EventContract<CurrentSceneTransitionDurationChangedEvent> {
	static constexpr EventContractMeta meta{
		.eventType = "CurrentSceneTransitionDurationChanged",
		.description = "The current scene transition duration has changed.",
		.subscription = EventSubscription::Transitions,
		.eventSubscriptionName = "Transitions",
		.category = "transitions",
		.complexity = 2,
		.initialVersion = "5.0.0",
		.rpcVersion = -1,
	};
};

using SceneTransitionStartedEvent = EventProcedure<"SceneTransitionStarted", SceneTransitionStartedEventData>;
template <>
struct EventContract<SceneTransitionStartedEvent> {
	static constexpr EventContractMeta meta{
		.eventType = "SceneTransitionStarted",
		.description = "A scene transition has started.",
		.subscription = EventSubscription::Transitions,
		.eventSubscriptionName = "Transitions",
		.category = "transitions",
		.complexity = 2,
		.initialVersion = "5.0.0",
		.rpcVersion = -1,
	};
};

using SceneTransitionEndedEvent = EventProcedure<"SceneTransitionEnded", SceneTransitionEndedEventData>;
template <>
struct EventContract<SceneTransitionEndedEvent> {
	static constexpr EventContractMeta meta{
		.eventType = "SceneTransitionEnded",
		.description = "A scene transition has completed fully.\n\nNote: Does not appear to trigger when the transition is interrupted by the user.",
		.subscription = EventSubscription::Transitions,
		.eventSubscriptionName = "Transitions",
		.category = "transitions",
		.complexity = 2,
		.initialVersion = "5.0.0",
		.rpcVersion = -1,
	};
};

using SceneTransitionVideoEndedEvent = EventProcedure<"SceneTransitionVideoEnded", SceneTransitionVideoEndedEventData>;
template <>
struct EventContract<SceneTransitionVideoEndedEvent> {
	static constexpr EventContractMeta meta{
		.eventType = "SceneTransitionVideoEnded",
		.description = "A scene transition's video has completed fully.\n\nUseful for stinger transitions to tell when the video *actually* ends.\n`SceneTransitionEnded` only signifies the cut point, not the completion of transition playback.\n\nNote: Appears to be called by every transition, regardless of relevance.",
		.subscription = EventSubscription::Transitions,
		.eventSubscriptionName = "Transitions",
		.category = "transitions",
		.complexity = 2,
		.initialVersion = "5.0.0",
		.rpcVersion = -1,
	};
};

} // namespace ObsWebSocket::Protocol
