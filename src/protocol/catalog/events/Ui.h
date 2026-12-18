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

#include "../../events/Ui.h"
#include "../CatalogMeta.h"

namespace rfl {

template <>
struct Documentation<ObsWebSocket::Protocol::StudioModeStateChangedEventData, ObsWebSocket::Protocol::ObsCatalog> {
	static constexpr std::array<FieldDoc, 1> fields = {{
		{.name = "studioModeEnabled", .description = "True == Enabled, False == Disabled"},
	}};
};

template <>
struct Documentation<ObsWebSocket::Protocol::ScreenshotSavedEventData, ObsWebSocket::Protocol::ObsCatalog> {
	static constexpr std::array<FieldDoc, 1> fields = {{
		{.name = "savedScreenshotPath", .description = "Path of the saved image file"},
	}};
};


template <> struct SchemaName<ObsWebSocket::Protocol::StudioModeStateChangedEventData> { static constexpr std::string_view value = "StudioModeStateChangedEventData"; };
template <> struct SchemaName<ObsWebSocket::Protocol::ScreenshotSavedEventData> { static constexpr std::string_view value = "ScreenshotSavedEventData"; };

} // namespace rfl

namespace ObsWebSocket::Protocol {

template <>
struct EventContract<StudioModeStateChangedEvent> {
	static constexpr EventContractMeta meta{
		.eventType = EventRuntimeInfo<StudioModeStateChangedEvent>::meta.eventType,
		.description = "Studio mode has been enabled or disabled.",
		.subscription = EventRuntimeInfo<StudioModeStateChangedEvent>::meta.subscription,
		.eventSubscriptionName = "Ui",
		.category = "ui",
		.complexity = 1,
		.initialVersion = "5.0.0",
		.rpcVersion = -1,
	};
};

template <>
struct EventContract<ScreenshotSavedEvent> {
	static constexpr EventContractMeta meta{
		.eventType = EventRuntimeInfo<ScreenshotSavedEvent>::meta.eventType,
		.description = "A screenshot has been saved.\n\nNote: Triggered for the screenshot feature available in `Settings -> Hotkeys -> Screenshot Output` ONLY.\nApplications using `Get/SaveSourceScreenshot` should implement a `CustomEvent` if this kind of inter-client\ncommunication is desired.",
		.subscription = EventRuntimeInfo<ScreenshotSavedEvent>::meta.subscription,
		.eventSubscriptionName = "Ui",
		.category = "ui",
		.complexity = 2,
		.initialVersion = "5.1.0",
		.rpcVersion = -1,
	};
};

} // namespace ObsWebSocket::Protocol
