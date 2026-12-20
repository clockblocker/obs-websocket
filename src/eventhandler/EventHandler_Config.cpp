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
#include "../protocol/events/Config.h"
#include "../utils/Obs_ArrayHelper.h"
#include "../utils/Obs_StringHelper.h"

using namespace ObsWebSocket::Protocol;

void EventHandler::HandleCurrentSceneCollectionChanging()
{
	BroadcastTypedEvent<CurrentSceneCollectionChangingEvent>({
		.sceneCollectionName = Utils::Obs::StringHelper::GetCurrentSceneCollection(),
	});
}

void EventHandler::HandleCurrentSceneCollectionChanged()
{
	BroadcastTypedEvent<CurrentSceneCollectionChangedEvent>({
		.sceneCollectionName = Utils::Obs::StringHelper::GetCurrentSceneCollection(),
	});
}

void EventHandler::HandleSceneCollectionListChanged()
{
	BroadcastTypedEvent<SceneCollectionListChangedEvent>({
		.sceneCollections = Utils::Obs::ArrayHelper::GetSceneCollectionList(),
	});
}

void EventHandler::HandleCurrentProfileChanging()
{
	BroadcastTypedEvent<CurrentProfileChangingEvent>({
		.profileName = Utils::Obs::StringHelper::GetCurrentProfile(),
	});
}

void EventHandler::HandleCurrentProfileChanged()
{
	BroadcastTypedEvent<CurrentProfileChangedEvent>({
		.profileName = Utils::Obs::StringHelper::GetCurrentProfile(),
	});
}

void EventHandler::HandleProfileListChanged()
{
	BroadcastTypedEvent<ProfileListChangedEvent>({
		.profiles = Utils::Obs::ArrayHelper::GetProfileList(),
	});
}
