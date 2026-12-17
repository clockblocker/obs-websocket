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

struct CanvasCreatedEventData {
	std::string canvasName;
	std::string canvasUuid;
};

struct CanvasRemovedEventData {
	std::string canvasName;
	std::string canvasUuid;
};

struct CanvasNameChangedEventData {
	std::string canvasUuid;
	std::string oldCanvasName;
	std::string canvasName;
};

} // namespace ObsWebSocket::Protocol

namespace rfl {

template <>
struct Metadata<ObsWebSocket::Protocol::CanvasCreatedEventData> {
	static constexpr std::array<FieldMeta, 2> fields = {{
		{.name = "canvasName", .description = "Name of the new canvas"},
		{.name = "canvasUuid", .description = "UUID of the new canvas"},
	}};
};

template <>
struct Metadata<ObsWebSocket::Protocol::CanvasRemovedEventData> {
	static constexpr std::array<FieldMeta, 2> fields = {{
		{.name = "canvasName", .description = "Name of the removed canvas"},
		{.name = "canvasUuid", .description = "UUID of the removed canvas"},
	}};
};

template <>
struct Metadata<ObsWebSocket::Protocol::CanvasNameChangedEventData> {
	static constexpr std::array<FieldMeta, 3> fields = {{
		{.name = "canvasUuid", .description = "UUID of the canvas"},
		{.name = "oldCanvasName", .description = "Old name of the canvas"},
		{.name = "canvasName", .description = "New name of the canvas"},
	}};
};

template <> struct SchemaName<ObsWebSocket::Protocol::CanvasCreatedEventData> { static constexpr std::string_view value = "CanvasCreatedEventData"; };
template <> struct SchemaName<ObsWebSocket::Protocol::CanvasRemovedEventData> { static constexpr std::string_view value = "CanvasRemovedEventData"; };
template <> struct SchemaName<ObsWebSocket::Protocol::CanvasNameChangedEventData> { static constexpr std::string_view value = "CanvasNameChangedEventData"; };

} // namespace rfl

namespace ObsWebSocket::Protocol {

using CanvasCreatedEvent = EventProcedure<"CanvasCreated", CanvasCreatedEventData>;
template <>
struct EventContract<CanvasCreatedEvent> {
	static constexpr EventContractMeta meta{
		.eventType = "CanvasCreated",
		.description = "A new canvas has been created.",
		.subscription = EventSubscription::Canvases,
		.eventSubscriptionName = "Canvases",
		.category = "canvases",
		.complexity = 2,
		.initialVersion = "5.7.0",
		.rpcVersion = -1,
	};
};

using CanvasRemovedEvent = EventProcedure<"CanvasRemoved", CanvasRemovedEventData>;
template <>
struct EventContract<CanvasRemovedEvent> {
	static constexpr EventContractMeta meta{
		.eventType = "CanvasRemoved",
		.description = "A canvas has been removed.",
		.subscription = EventSubscription::Canvases,
		.eventSubscriptionName = "Canvases",
		.category = "canvases",
		.complexity = 2,
		.initialVersion = "5.7.0",
		.rpcVersion = -1,
	};
};

using CanvasNameChangedEvent = EventProcedure<"CanvasNameChanged", CanvasNameChangedEventData>;
template <>
struct EventContract<CanvasNameChangedEvent> {
	static constexpr EventContractMeta meta{
		.eventType = "CanvasNameChanged",
		.description = "The name of a canvas has changed.",
		.subscription = EventSubscription::Canvases,
		.eventSubscriptionName = "Canvases",
		.category = "canvases",
		.complexity = 2,
		.initialVersion = "5.7.0",
		.rpcVersion = -1,
	};
};

} // namespace ObsWebSocket::Protocol
