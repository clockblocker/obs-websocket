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

#include "../../events/Transitions.h"
#include "../CatalogMeta.h"

namespace rfl {

template <>
struct Documentation<ObsWebSocket::Protocol::CurrentSceneTransitionChangedEventData, ObsWebSocket::Protocol::ObsCatalog> {
	static constexpr std::array<FieldDoc, 2> fields = {{
		{.name = "transitionName", .description = "Name of the new transition"},
		{.name = "transitionUuid", .description = "UUID of the new transition"},
	}};
};

template <>
struct Documentation<ObsWebSocket::Protocol::CurrentSceneTransitionDurationChangedEventData, ObsWebSocket::Protocol::ObsCatalog> {
	static constexpr std::array<FieldDoc, 1> fields = {{
		{.name = "transitionDuration", .description = "Transition duration in milliseconds"},
	}};
};

template <>
struct Documentation<ObsWebSocket::Protocol::SceneTransitionStartedEventData, ObsWebSocket::Protocol::ObsCatalog> {
	static constexpr std::array<FieldDoc, 2> fields = {{
		{.name = "transitionName", .description = "Scene transition name"},
		{.name = "transitionUuid", .description = "Scene transition UUID"},
	}};
};

template <>
struct Documentation<ObsWebSocket::Protocol::SceneTransitionEndedEventData, ObsWebSocket::Protocol::ObsCatalog> {
	static constexpr std::array<FieldDoc, 2> fields = {{
		{.name = "transitionName", .description = "Scene transition name"},
		{.name = "transitionUuid", .description = "Scene transition UUID"},
	}};
};

template <>
struct Documentation<ObsWebSocket::Protocol::SceneTransitionVideoEndedEventData, ObsWebSocket::Protocol::ObsCatalog> {
	static constexpr std::array<FieldDoc, 2> fields = {{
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

template <>
struct EventContract<CurrentSceneTransitionChangedEvent> {
	static constexpr EventContractMeta meta{
		.eventType = EventRuntimeInfo<CurrentSceneTransitionChangedEvent>::meta.eventType,
		.description = "The current scene transition has changed.",
		.subscription = EventRuntimeInfo<CurrentSceneTransitionChangedEvent>::meta.subscription,
		.eventSubscriptionName = "Transitions",
		.category = "transitions",
		.complexity = 2,
		.initialVersion = "5.0.0",
		.rpcVersion = -1,
	};
};

template <>
struct EventContract<CurrentSceneTransitionDurationChangedEvent> {
	static constexpr EventContractMeta meta{
		.eventType = EventRuntimeInfo<CurrentSceneTransitionDurationChangedEvent>::meta.eventType,
		.description = "The current scene transition duration has changed.",
		.subscription = EventRuntimeInfo<CurrentSceneTransitionDurationChangedEvent>::meta.subscription,
		.eventSubscriptionName = "Transitions",
		.category = "transitions",
		.complexity = 2,
		.initialVersion = "5.0.0",
		.rpcVersion = -1,
	};
};

template <>
struct EventContract<SceneTransitionStartedEvent> {
	static constexpr EventContractMeta meta{
		.eventType = EventRuntimeInfo<SceneTransitionStartedEvent>::meta.eventType,
		.description = "A scene transition has started.",
		.subscription = EventRuntimeInfo<SceneTransitionStartedEvent>::meta.subscription,
		.eventSubscriptionName = "Transitions",
		.category = "transitions",
		.complexity = 2,
		.initialVersion = "5.0.0",
		.rpcVersion = -1,
	};
};

template <>
struct EventContract<SceneTransitionEndedEvent> {
	static constexpr EventContractMeta meta{
		.eventType = EventRuntimeInfo<SceneTransitionEndedEvent>::meta.eventType,
		.description = "A scene transition has completed fully.\n\nNote: Does not appear to trigger when the transition is interrupted by the user.",
		.subscription = EventRuntimeInfo<SceneTransitionEndedEvent>::meta.subscription,
		.eventSubscriptionName = "Transitions",
		.category = "transitions",
		.complexity = 2,
		.initialVersion = "5.0.0",
		.rpcVersion = -1,
	};
};

template <>
struct EventContract<SceneTransitionVideoEndedEvent> {
	static constexpr EventContractMeta meta{
		.eventType = EventRuntimeInfo<SceneTransitionVideoEndedEvent>::meta.eventType,
		.description = "A scene transition's video has completed fully.\n\nUseful for stinger transitions to tell when the video *actually* ends.\n`SceneTransitionEnded` only signifies the cut point, not the completion of transition playback.\n\nNote: Appears to be called by every transition, regardless of relevance.",
		.subscription = EventRuntimeInfo<SceneTransitionVideoEndedEvent>::meta.subscription,
		.eventSubscriptionName = "Transitions",
		.category = "transitions",
		.complexity = 2,
		.initialVersion = "5.0.0",
		.rpcVersion = -1,
	};
};

} // namespace ObsWebSocket::Protocol
