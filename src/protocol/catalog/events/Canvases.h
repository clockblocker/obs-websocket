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

#include "../../events/Canvases.h"
#include "../CatalogMeta.h"

namespace rfl {

template <>
struct Documentation<ObsWebSocket::Protocol::CanvasCreatedEventData, ObsWebSocket::Protocol::ObsCatalog> {
	static constexpr std::array<FieldDoc, 2> fields = {{
		{.name = "canvasName", .description = "Name of the new canvas"},
		{.name = "canvasUuid", .description = "UUID of the new canvas"},
	}};
};

template <>
struct Documentation<ObsWebSocket::Protocol::CanvasRemovedEventData, ObsWebSocket::Protocol::ObsCatalog> {
	static constexpr std::array<FieldDoc, 2> fields = {{
		{.name = "canvasName", .description = "Name of the removed canvas"},
		{.name = "canvasUuid", .description = "UUID of the removed canvas"},
	}};
};

template <>
struct Documentation<ObsWebSocket::Protocol::CanvasNameChangedEventData, ObsWebSocket::Protocol::ObsCatalog> {
	static constexpr std::array<FieldDoc, 3> fields = {{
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

template <>
struct EventContract<CanvasCreatedEvent> {
	static constexpr EventContractMeta meta{
		.eventType = EventRuntimeInfo<CanvasCreatedEvent>::meta.eventType,
		.description = "A new canvas has been created.",
		.subscription = EventRuntimeInfo<CanvasCreatedEvent>::meta.subscription,
		.eventSubscriptionName = "Canvases",
		.category = "canvases",
		.complexity = 2,
		.initialVersion = "5.7.0",
		.rpcVersion = -1,
	};
};

template <>
struct EventContract<CanvasRemovedEvent> {
	static constexpr EventContractMeta meta{
		.eventType = EventRuntimeInfo<CanvasRemovedEvent>::meta.eventType,
		.description = "A canvas has been removed.",
		.subscription = EventRuntimeInfo<CanvasRemovedEvent>::meta.subscription,
		.eventSubscriptionName = "Canvases",
		.category = "canvases",
		.complexity = 2,
		.initialVersion = "5.7.0",
		.rpcVersion = -1,
	};
};

template <>
struct EventContract<CanvasNameChangedEvent> {
	static constexpr EventContractMeta meta{
		.eventType = EventRuntimeInfo<CanvasNameChangedEvent>::meta.eventType,
		.description = "The name of a canvas has changed.",
		.subscription = EventRuntimeInfo<CanvasNameChangedEvent>::meta.subscription,
		.eventSubscriptionName = "Canvases",
		.category = "canvases",
		.complexity = 2,
		.initialVersion = "5.7.0",
		.rpcVersion = -1,
	};
};

} // namespace ObsWebSocket::Protocol
