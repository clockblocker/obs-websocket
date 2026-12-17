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

#include "EventHandler.h"
#include "../protocol/events/Transitions.h"

using namespace ObsWebSocket::Protocol;

void EventHandler::HandleCurrentSceneTransitionChanged()
{
	OBSSourceAutoRelease transition = obs_frontend_get_current_transition();

	BroadcastTypedEvent<CurrentSceneTransitionChangedEvent>({
		.transitionName = obs_source_get_name(transition),
		.transitionUuid = obs_source_get_uuid(transition),
	});
}

void EventHandler::HandleCurrentSceneTransitionDurationChanged()
{
	BroadcastTypedEvent<CurrentSceneTransitionDurationChangedEvent>({
		.transitionDuration = obs_frontend_get_transition_duration(),
	});
}

void EventHandler::HandleSceneTransitionStarted(void *param, calldata_t *data)
{
	auto eventHandler = static_cast<EventHandler *>(param);

	obs_source_t *source = GetCalldataPointer<obs_source_t>(data, "source");
	if (!source)
		return;

	eventHandler->BroadcastTypedEvent<SceneTransitionStartedEvent>({
		.transitionName = obs_source_get_name(source),
		.transitionUuid = obs_source_get_uuid(source),
	});
}

void EventHandler::HandleSceneTransitionEnded(void *param, calldata_t *data)
{
	auto eventHandler = static_cast<EventHandler *>(param);

	obs_source_t *source = GetCalldataPointer<obs_source_t>(data, "source");
	if (!source)
		return;

	eventHandler->BroadcastTypedEvent<SceneTransitionEndedEvent>({
		.transitionName = obs_source_get_name(source),
		.transitionUuid = obs_source_get_uuid(source),
	});
}

void EventHandler::HandleSceneTransitionVideoEnded(void *param, calldata_t *data)
{
	auto eventHandler = static_cast<EventHandler *>(param);

	obs_source_t *source = GetCalldataPointer<obs_source_t>(data, "source");
	if (!source)
		return;

	eventHandler->BroadcastTypedEvent<SceneTransitionVideoEndedEvent>({
		.transitionName = obs_source_get_name(source),
		.transitionUuid = obs_source_get_uuid(source),
	});
}
