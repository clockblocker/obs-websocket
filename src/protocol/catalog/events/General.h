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

#include "../../events/General.h"
#include "../CatalogMeta.h"

namespace ObsWebSocket::Protocol {

struct GeneralEventDocs {
	static constexpr auto entries = []() consteval {
		constexpr auto d = ObsCategoryBuilder("general");
		return rfl::doc_section(
			d.proc<ExitStartedEvent>({.description = "OBS has begun the shutdown process."}),
			d.proc<VendorEventEvent>(
				{.description = "An event has been emitted from a vendor.\n\nA vendor is a unique name registered by a third-party plugin or script, which allows for custom requests and events to be added to obs-websocket.\nIf a plugin or script implements vendor requests or events, documentation is expected to be provided with them.", .complexity = 3},
				rfl::data_fields({
					{"vendorName", "Name of the vendor emitting the event"},
					{"eventType", "Vendor-provided event typedef"},
					{"eventData", "Vendor-provided event data. {} if event does not provide any data"},
				})),
			d.proc<CustomEventEvent>(
				{.description = "Custom event emitted by `BroadcastCustomEvent`."},
				rfl::data_fields({
					{"eventData", "Custom event data"},
				})));
	}();
};

} // namespace ObsWebSocket::Protocol
