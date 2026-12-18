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

#include <string>

#include "../EventRuntime.h"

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

using CanvasCreatedEvent = EventProcedure<"CanvasCreated", CanvasCreatedEventData>;
template <>
struct EventRuntimeInfo<CanvasCreatedEvent> {
	static constexpr EventRuntimeMeta meta{
		.eventType = "CanvasCreated",
		.subscription = EventSubscription::Canvases,
	};
};

using CanvasRemovedEvent = EventProcedure<"CanvasRemoved", CanvasRemovedEventData>;
template <>
struct EventRuntimeInfo<CanvasRemovedEvent> {
	static constexpr EventRuntimeMeta meta{
		.eventType = "CanvasRemoved",
		.subscription = EventSubscription::Canvases,
	};
};

using CanvasNameChangedEvent = EventProcedure<"CanvasNameChanged", CanvasNameChangedEventData>;
template <>
struct EventRuntimeInfo<CanvasNameChangedEvent> {
	static constexpr EventRuntimeMeta meta{
		.eventType = "CanvasNameChanged",
		.subscription = EventSubscription::Canvases,
	};
};

} // namespace ObsWebSocket::Protocol
