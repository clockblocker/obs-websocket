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
#include "../ObsProtocolEnums.h"

namespace ObsWebSocket::Protocol {

struct MediaInputPlaybackStartedEventData {
	std::string inputName;
	std::string inputUuid;
};

struct MediaInputPlaybackEndedEventData {
	std::string inputName;
	std::string inputUuid;
};

struct MediaInputActionTriggeredEventData {
	std::string inputName;
	std::string inputUuid;
	ObsMediaInputAction mediaAction = OBS_WEBSOCKET_MEDIA_INPUT_ACTION_NONE;
};

using MediaInputPlaybackStartedEvent = EventProcedure<"MediaInputPlaybackStarted", MediaInputPlaybackStartedEventData>;
template <>
struct EventRuntimeInfo<MediaInputPlaybackStartedEvent> {
	static constexpr EventRuntimeMeta meta{
		.eventType = "MediaInputPlaybackStarted",
		.subscription = EventSubscription::MediaInputs,
	};
};

using MediaInputPlaybackEndedEvent = EventProcedure<"MediaInputPlaybackEnded", MediaInputPlaybackEndedEventData>;
template <>
struct EventRuntimeInfo<MediaInputPlaybackEndedEvent> {
	static constexpr EventRuntimeMeta meta{
		.eventType = "MediaInputPlaybackEnded",
		.subscription = EventSubscription::MediaInputs,
	};
};

using MediaInputActionTriggeredEvent = EventProcedure<"MediaInputActionTriggered", MediaInputActionTriggeredEventData>;
template <>
struct EventRuntimeInfo<MediaInputActionTriggeredEvent> {
	static constexpr EventRuntimeMeta meta{
		.eventType = "MediaInputActionTriggered",
		.subscription = EventSubscription::MediaInputs,
	};
};

} // namespace ObsWebSocket::Protocol
