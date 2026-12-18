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
#include "../types/DynamicObject.h"

namespace ObsWebSocket::Protocol {

struct VendorEventEventData {
	std::string vendorName;
	std::string eventType;
	RawJsonObject eventData = MakeEmptyRawJsonObject();
};

struct CustomEventEventData {
	RawJsonObject eventData = MakeEmptyRawJsonObject();
};

using ExitStartedEvent = EventProcedure<"ExitStarted", EmptyPayload>;
template <>
struct EventRuntimeInfo<ExitStartedEvent> {
	static constexpr EventRuntimeMeta meta{
		.eventType = "ExitStarted",
		.subscription = EventSubscription::General,
	};
};

using VendorEventEvent = EventProcedure<"VendorEvent", VendorEventEventData>;
template <>
struct EventRuntimeInfo<VendorEventEvent> {
	static constexpr EventRuntimeMeta meta{
		.eventType = "VendorEvent",
		.subscription = EventSubscription::Vendors,
	};
};

using CustomEventEvent = EventProcedure<"CustomEvent", CustomEventEventData>;
template <>
struct EventRuntimeInfo<CustomEventEvent> {
	static constexpr EventRuntimeMeta meta{
		.eventType = "CustomEvent",
		.subscription = EventSubscription::General,
	};
};

} // namespace ObsWebSocket::Protocol
