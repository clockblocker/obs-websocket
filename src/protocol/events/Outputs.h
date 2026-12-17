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

struct StreamStateChangedEventData {
	bool outputActive = false;
	ObsOutputState outputState = OBS_WEBSOCKET_OUTPUT_UNKNOWN;
};

struct RecordStateChangedEventData {
	bool outputActive = false;
	ObsOutputState outputState = OBS_WEBSOCKET_OUTPUT_UNKNOWN;
	rfl::Present<std::optional<std::string>> outputPath;
};

struct RecordFileChangedEventData {
	std::string newOutputPath;
};

struct ReplayBufferStateChangedEventData {
	bool outputActive = false;
	ObsOutputState outputState = OBS_WEBSOCKET_OUTPUT_UNKNOWN;
};

struct VirtualcamStateChangedEventData {
	bool outputActive = false;
	ObsOutputState outputState = OBS_WEBSOCKET_OUTPUT_UNKNOWN;
};

struct ReplayBufferSavedEventData {
	std::string savedReplayPath;
};

} // namespace ObsWebSocket::Protocol

namespace rfl {

template <>
struct Metadata<ObsWebSocket::Protocol::StreamStateChangedEventData> {
	static constexpr std::array<FieldMeta, 2> fields = {{
		{.name = "outputActive", .description = "Whether the output is active"},
		{.name = "outputState", .description = "The specific state of the output"},
	}};
};

template <>
struct Metadata<ObsWebSocket::Protocol::RecordStateChangedEventData> {
	static constexpr std::array<FieldMeta, 3> fields = {{
		{.name = "outputActive", .description = "Whether the output is active"},
		{.name = "outputState", .description = "The specific state of the output"},
		{.name = "outputPath", .description = "File name for the saved recording, if record stopped. `null` otherwise"},
	}};
};

template <>
struct Metadata<ObsWebSocket::Protocol::RecordFileChangedEventData> {
	static constexpr std::array<FieldMeta, 1> fields = {{
		{.name = "newOutputPath", .description = "File name that the output has begun writing to"},
	}};
};

template <>
struct Metadata<ObsWebSocket::Protocol::ReplayBufferStateChangedEventData> {
	static constexpr std::array<FieldMeta, 2> fields = {{
		{.name = "outputActive", .description = "Whether the output is active"},
		{.name = "outputState", .description = "The specific state of the output"},
	}};
};

template <>
struct Metadata<ObsWebSocket::Protocol::VirtualcamStateChangedEventData> {
	static constexpr std::array<FieldMeta, 2> fields = {{
		{.name = "outputActive", .description = "Whether the output is active"},
		{.name = "outputState", .description = "The specific state of the output"},
	}};
};

template <>
struct Metadata<ObsWebSocket::Protocol::ReplayBufferSavedEventData> {
	static constexpr std::array<FieldMeta, 1> fields = {{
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

using StreamStateChangedEvent = EventProcedure<"StreamStateChanged", StreamStateChangedEventData>;
template <>
struct EventContract<StreamStateChangedEvent> {
	static constexpr EventContractMeta meta{
		.eventType = "StreamStateChanged",
		.description = "The state of the stream output has changed.",
		.subscription = EventSubscription::Outputs,
		.eventSubscriptionName = "Outputs",
		.category = "outputs",
		.complexity = 2,
		.initialVersion = "5.0.0",
		.rpcVersion = -1,
	};
};

using RecordStateChangedEvent = EventProcedure<"RecordStateChanged", RecordStateChangedEventData>;
template <>
struct EventContract<RecordStateChangedEvent> {
	static constexpr EventContractMeta meta{
		.eventType = "RecordStateChanged",
		.description = "The state of the record output has changed.",
		.subscription = EventSubscription::Outputs,
		.eventSubscriptionName = "Outputs",
		.category = "outputs",
		.complexity = 2,
		.initialVersion = "5.0.0",
		.rpcVersion = -1,
	};
};

using RecordFileChangedEvent = EventProcedure<"RecordFileChanged", RecordFileChangedEventData>;
template <>
struct EventContract<RecordFileChangedEvent> {
	static constexpr EventContractMeta meta{
		.eventType = "RecordFileChanged",
		.description = "The record output has started writing to a new file. For example, when a file split happens.",
		.subscription = EventSubscription::Outputs,
		.eventSubscriptionName = "Outputs",
		.category = "outputs",
		.complexity = 2,
		.initialVersion = "5.5.0",
		.rpcVersion = -1,
	};
};

using ReplayBufferStateChangedEvent = EventProcedure<"ReplayBufferStateChanged", ReplayBufferStateChangedEventData>;
template <>
struct EventContract<ReplayBufferStateChangedEvent> {
	static constexpr EventContractMeta meta{
		.eventType = "ReplayBufferStateChanged",
		.description = "The state of the replay buffer output has changed.",
		.subscription = EventSubscription::Outputs,
		.eventSubscriptionName = "Outputs",
		.category = "outputs",
		.complexity = 2,
		.initialVersion = "5.0.0",
		.rpcVersion = -1,
	};
};

using VirtualcamStateChangedEvent = EventProcedure<"VirtualcamStateChanged", VirtualcamStateChangedEventData>;
template <>
struct EventContract<VirtualcamStateChangedEvent> {
	static constexpr EventContractMeta meta{
		.eventType = "VirtualcamStateChanged",
		.description = "The state of the virtualcam output has changed.",
		.subscription = EventSubscription::Outputs,
		.eventSubscriptionName = "Outputs",
		.category = "outputs",
		.complexity = 2,
		.initialVersion = "5.0.0",
		.rpcVersion = -1,
	};
};

using ReplayBufferSavedEvent = EventProcedure<"ReplayBufferSaved", ReplayBufferSavedEventData>;
template <>
struct EventContract<ReplayBufferSavedEvent> {
	static constexpr EventContractMeta meta{
		.eventType = "ReplayBufferSaved",
		.description = "The replay buffer has been saved.",
		.subscription = EventSubscription::Outputs,
		.eventSubscriptionName = "Outputs",
		.category = "outputs",
		.complexity = 2,
		.initialVersion = "5.0.0",
		.rpcVersion = -1,
	};
};

} // namespace ObsWebSocket::Protocol
