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

struct VendorEventEventData {
	std::string vendorName;
	std::string eventType;
	RawJsonObject eventData = MakeEmptyRawJsonObject();
};

struct CustomEventEventData {
	RawJsonObject eventData = MakeEmptyRawJsonObject();
};

} // namespace ObsWebSocket::Protocol

namespace rfl {

template <>
struct Metadata<ObsWebSocket::Protocol::VendorEventEventData> {
	static constexpr std::array<FieldMeta, 3> fields = {{
		{.name = "vendorName", .description = "Name of the vendor emitting the event"},
		{.name = "eventType", .description = "Vendor-provided event typedef"},
		{.name = "eventData", .description = "Vendor-provided event data. {} if event does not provide any data"},
	}};
};

template <>
struct Metadata<ObsWebSocket::Protocol::CustomEventEventData> {
	static constexpr std::array<FieldMeta, 1> fields = {{
		{.name = "eventData", .description = "Custom event data"},
	}};
};

template <> struct SchemaName<ObsWebSocket::Protocol::VendorEventEventData> { static constexpr std::string_view value = "VendorEventEventData"; };
template <> struct SchemaName<ObsWebSocket::Protocol::CustomEventEventData> { static constexpr std::string_view value = "CustomEventEventData"; };

} // namespace rfl

namespace ObsWebSocket::Protocol {

using ExitStartedEvent = EventProcedure<"ExitStarted", EmptyPayload>;
template <>
struct EventContract<ExitStartedEvent> {
	static constexpr EventContractMeta meta{
		.eventType = "ExitStarted",
		.description = "OBS has begun the shutdown process.",
		.subscription = EventSubscription::General,
		.eventSubscriptionName = "General",
		.category = "general",
		.complexity = 1,
		.initialVersion = "5.0.0",
		.rpcVersion = -1,
	};
};

using VendorEventEvent = EventProcedure<"VendorEvent", VendorEventEventData>;
template <>
struct EventContract<VendorEventEvent> {
	static constexpr EventContractMeta meta{
		.eventType = "VendorEvent",
		.description = "An event has been emitted from a vendor.\n\nA vendor is a unique name registered by a third-party plugin or script, which allows for custom requests and events to be added to obs-websocket.\nIf a plugin or script implements vendor requests or events, documentation is expected to be provided with them.",
		.subscription = EventSubscription::Vendors,
		.eventSubscriptionName = "Vendors",
		.category = "general",
		.complexity = 3,
		.initialVersion = "5.0.0",
		.rpcVersion = -1,
	};
};

using CustomEventEvent = EventProcedure<"CustomEvent", CustomEventEventData>;
template <>
struct EventContract<CustomEventEvent> {
	static constexpr EventContractMeta meta{
		.eventType = "CustomEvent",
		.description = "Custom event emitted by `BroadcastCustomEvent`.",
		.subscription = EventSubscription::General,
		.eventSubscriptionName = "General",
		.category = "general",
		.complexity = 1,
		.initialVersion = "5.0.0",
		.rpcVersion = -1,
	};
};

} // namespace ObsWebSocket::Protocol
