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
#include "../protocol/events/Scenes.h"
#include "../utils/Obs_ArrayHelper.h"

using namespace ObsWebSocket::Protocol;

void EventHandler::HandleSceneCreated(obs_source_t *source)
{
	OBSCanvasAutoRelease canvas = obs_source_get_canvas(source);
	if (!canvas || !(obs_canvas_get_flags(canvas) & MAIN))
		return;

	BroadcastTypedEvent<SceneCreatedEvent>({
		.sceneName = obs_source_get_name(source),
		.sceneUuid = obs_source_get_uuid(source),
		.isGroup = obs_source_is_group(source),
	});
}

void EventHandler::HandleSceneRemoved(obs_source_t *source)
{
	OBSCanvasAutoRelease canvas = obs_source_get_canvas(source);
	// NOTE: Groups do not emit source_remove when they are deleted and canvas will already be NULL
	// during source_destroy. As a result, this event will never be emitted here for groups.
	// This should be fixed in the future when more thorough canvas support is added.
	if (!canvas || !(obs_canvas_get_flags(canvas) & MAIN))
		return;

	BroadcastTypedEvent<SceneRemovedEvent>({
		.sceneName = obs_source_get_name(source),
		.sceneUuid = obs_source_get_uuid(source),
		.isGroup = obs_source_is_group(source),
	});
}

void EventHandler::HandleSceneNameChanged(obs_source_t *source, std::string oldSceneName, std::string sceneName)
{
	OBSCanvasAutoRelease canvas = obs_source_get_canvas(source);
	if (!canvas || !(obs_canvas_get_flags(canvas) & MAIN))
		return;

	BroadcastTypedEvent<SceneNameChangedEvent>({
		.sceneUuid = obs_source_get_uuid(source),
		.oldSceneName = std::move(oldSceneName),
		.sceneName = std::move(sceneName),
	});
}

void EventHandler::HandleCurrentProgramSceneChanged()
{
	OBSSourceAutoRelease currentScene = obs_frontend_get_current_scene();

	if (!currentScene)
		return;

	BroadcastTypedEvent<CurrentProgramSceneChangedEvent>({
		.sceneName = obs_source_get_name(currentScene),
		.sceneUuid = obs_source_get_uuid(currentScene),
	});
}

void EventHandler::HandleCurrentPreviewSceneChanged()
{
	OBSSourceAutoRelease currentPreviewScene = obs_frontend_get_current_preview_scene();

	// This event may be called when OBS is not in studio mode, however retreiving the source while not in studio mode will return null.
	if (!currentPreviewScene)
		return;

	BroadcastTypedEvent<CurrentPreviewSceneChangedEvent>({
		.sceneName = obs_source_get_name(currentPreviewScene),
		.sceneUuid = obs_source_get_uuid(currentPreviewScene),
	});
}

void EventHandler::HandleSceneListChanged()
{
	BroadcastTypedEvent<SceneListChangedEvent>({
		.scenes = Utils::Obs::ArrayHelper::GetSceneList(),
	});
}
