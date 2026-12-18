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

#include "../../events/Outputs.h"
#include "../CatalogMeta.h"

namespace rfl {

template <>
struct Documentation<ObsWebSocket::Protocol::StreamStateChangedEventData, ObsWebSocket::Protocol::ObsCatalog> {
	static constexpr std::array<FieldDoc, 2> fields = {{
		{.name = "outputActive", .description = "Whether the output is active"},
		{.name = "outputState", .description = "The specific state of the output"},
	}};
};

template <>
struct Documentation<ObsWebSocket::Protocol::RecordStateChangedEventData, ObsWebSocket::Protocol::ObsCatalog> {
	static constexpr std::array<FieldDoc, 3> fields = {{
		{.name = "outputActive", .description = "Whether the output is active"},
		{.name = "outputState", .description = "The specific state of the output"},
		{.name = "outputPath", .description = "File name for the saved recording, if record stopped. `null` otherwise"},
	}};
};

template <>
struct Documentation<ObsWebSocket::Protocol::RecordFileChangedEventData, ObsWebSocket::Protocol::ObsCatalog> {
	static constexpr std::array<FieldDoc, 1> fields = {{
		{.name = "newOutputPath", .description = "File name that the output has begun writing to"},
	}};
};

template <>
struct Documentation<ObsWebSocket::Protocol::ReplayBufferStateChangedEventData, ObsWebSocket::Protocol::ObsCatalog> {
	static constexpr std::array<FieldDoc, 2> fields = {{
		{.name = "outputActive", .description = "Whether the output is active"},
		{.name = "outputState", .description = "The specific state of the output"},
	}};
};

template <>
struct Documentation<ObsWebSocket::Protocol::VirtualcamStateChangedEventData, ObsWebSocket::Protocol::ObsCatalog> {
	static constexpr std::array<FieldDoc, 2> fields = {{
		{.name = "outputActive", .description = "Whether the output is active"},
		{.name = "outputState", .description = "The specific state of the output"},
	}};
};

template <>
struct Documentation<ObsWebSocket::Protocol::ReplayBufferSavedEventData, ObsWebSocket::Protocol::ObsCatalog> {
	static constexpr std::array<FieldDoc, 1> fields = {{
		{.name = "savedReplayPath", .description = "Path of the saved replay file"},
	}};
};


template <> struct SchemaName<ObsWebSocket::Protocol::StreamStateChangedEventData> { static constexpr std::string_view value = "StreamStateChangedEventData"; };
template <> struct SchemaName<ObsWebSocket::Protocol::RecordStateChangedEventData> { static constexpr std::string_view value = "RecordStateChangedEventData"; };
template <> struct SchemaName<ObsWebSocket::Protocol::RecordFileChangedEventData> { static constexpr std::string_view value = "RecordFileChangedEventData"; };
template <> struct SchemaName<ObsWebSocket::Protocol::ReplayBufferStateChangedEventData> { static constexpr std::string_view value = "ReplayBufferStateChangedEventData"; };
template <> struct SchemaName<ObsWebSocket::Protocol::VirtualcamStateChangedEventData> { static constexpr std::string_view value = "VirtualcamStateChangedEventData"; };
template <> struct SchemaName<ObsWebSocket::Protocol::ReplayBufferSavedEventData> { static constexpr std::string_view value = "ReplayBufferSavedEventData"; };

} // namespace rfl

namespace ObsWebSocket::Protocol {

template <>
struct EventContract<StreamStateChangedEvent> {
	static constexpr EventContractMeta meta{
		.eventType = EventRuntimeInfo<StreamStateChangedEvent>::meta.eventType,
		.description = "The state of the stream output has changed.",
		.subscription = EventRuntimeInfo<StreamStateChangedEvent>::meta.subscription,
		.eventSubscriptionName = "Outputs",
		.category = "outputs",
		.complexity = 2,
		.initialVersion = "5.0.0",
		.rpcVersion = -1,
	};
};

template <>
struct EventContract<RecordStateChangedEvent> {
	static constexpr EventContractMeta meta{
		.eventType = EventRuntimeInfo<RecordStateChangedEvent>::meta.eventType,
		.description = "The state of the record output has changed.",
		.subscription = EventRuntimeInfo<RecordStateChangedEvent>::meta.subscription,
		.eventSubscriptionName = "Outputs",
		.category = "outputs",
		.complexity = 2,
		.initialVersion = "5.0.0",
		.rpcVersion = -1,
	};
};

template <>
struct EventContract<RecordFileChangedEvent> {
	static constexpr EventContractMeta meta{
		.eventType = EventRuntimeInfo<RecordFileChangedEvent>::meta.eventType,
		.description = "The record output has started writing to a new file. For example, when a file split happens.",
		.subscription = EventRuntimeInfo<RecordFileChangedEvent>::meta.subscription,
		.eventSubscriptionName = "Outputs",
		.category = "outputs",
		.complexity = 2,
		.initialVersion = "5.5.0",
		.rpcVersion = -1,
	};
};

template <>
struct EventContract<ReplayBufferStateChangedEvent> {
	static constexpr EventContractMeta meta{
		.eventType = EventRuntimeInfo<ReplayBufferStateChangedEvent>::meta.eventType,
		.description = "The state of the replay buffer output has changed.",
		.subscription = EventRuntimeInfo<ReplayBufferStateChangedEvent>::meta.subscription,
		.eventSubscriptionName = "Outputs",
		.category = "outputs",
		.complexity = 2,
		.initialVersion = "5.0.0",
		.rpcVersion = -1,
	};
};

template <>
struct EventContract<VirtualcamStateChangedEvent> {
	static constexpr EventContractMeta meta{
		.eventType = EventRuntimeInfo<VirtualcamStateChangedEvent>::meta.eventType,
		.description = "The state of the virtualcam output has changed.",
		.subscription = EventRuntimeInfo<VirtualcamStateChangedEvent>::meta.subscription,
		.eventSubscriptionName = "Outputs",
		.category = "outputs",
		.complexity = 2,
		.initialVersion = "5.0.0",
		.rpcVersion = -1,
	};
};

template <>
struct EventContract<ReplayBufferSavedEvent> {
	static constexpr EventContractMeta meta{
		.eventType = EventRuntimeInfo<ReplayBufferSavedEvent>::meta.eventType,
		.description = "The replay buffer has been saved.",
		.subscription = EventRuntimeInfo<ReplayBufferSavedEvent>::meta.subscription,
		.eventSubscriptionName = "Outputs",
		.category = "outputs",
		.complexity = 2,
		.initialVersion = "5.0.0",
		.rpcVersion = -1,
	};
};

} // namespace ObsWebSocket::Protocol
