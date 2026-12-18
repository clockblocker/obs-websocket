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

#include <string_view>

#include <rfl/StringLiteral.hpp>

#include "../eventhandler/types/EventSubscription.h"
#include "types/EmptyPayload.h"

namespace ObsWebSocket::Protocol {

/// Runtime-only event dispatch metadata (wire event name + required intent bit).
/// Catalog descriptions, complexity, categories, and versions live in
/// exporter-only `src/protocol/catalog/events/*.h` and derive `eventType` and
/// `subscription` directly from `EventRuntimeInfo<EventProc>::meta`.
struct EventRuntimeMeta {
	std::string_view eventType;
	EventSubscription::EventSubscription subscription = EventSubscription::None;
};

template <class EventProc>
struct EventRuntimeInfo {
	static constexpr EventRuntimeMeta meta{EventProc::name.string_view(), EventProc::subscription};
};

/// Helper tag wrapper for event contracts where two events share an identical
/// payload struct or empty payload (`ExitStartedEvent`), ensuring every event
/// has its own distinct C++ type for `EventRuntimeInfo<E>` and `EventContract<E>`.
template <rfl::StringLiteral EventName, class DataT, EventSubscription::EventSubscription Intent>
struct EventProcedure {
	static constexpr auto name = EventName;
	static constexpr auto subscription = Intent;
	using Data = DataT;
	using Payload = DataT;
};

} // namespace ObsWebSocket::Protocol
