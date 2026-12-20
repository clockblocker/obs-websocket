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
#include "../protocol/events/SceneItems.h"
#include "../utils/Obs_ArrayHelper_SceneItems.h"
#include "../utils/Obs_ObjectHelper.h"

using namespace ObsWebSocket::Protocol;

void EventHandler::HandleSceneItemCreated(void *param, calldata_t *data)
{
	auto eventHandler = static_cast<EventHandler *>(param);

	obs_scene_t *scene = GetCalldataPointer<obs_scene_t>(data, "scene");
	if (!scene)
		return;

	obs_sceneitem_t *sceneItem = GetCalldataPointer<obs_sceneitem_t>(data, "item");
	if (!sceneItem)
		return;

	OBSCanvasAutoRelease canvas = obs_source_get_canvas(obs_scene_get_source(scene));
	if (!canvas || !(obs_canvas_get_flags(canvas) & MAIN))
		return;

	eventHandler->BroadcastTypedEvent<SceneItemCreatedEvent>({
		.sceneName = obs_source_get_name(obs_scene_get_source(scene)),
		.sceneUuid = obs_source_get_uuid(obs_scene_get_source(scene)),
		.sourceName = obs_source_get_name(obs_sceneitem_get_source(sceneItem)),
		.sourceUuid = obs_source_get_uuid(obs_sceneitem_get_source(sceneItem)),
		.sceneItemId = obs_sceneitem_get_id(sceneItem),
		.sceneItemIndex = static_cast<size_t>(obs_sceneitem_get_order_position(sceneItem)),
	});
}

void EventHandler::HandleSceneItemRemoved(void *param, calldata_t *data)
{
	auto eventHandler = static_cast<EventHandler *>(param);

	obs_scene_t *scene = GetCalldataPointer<obs_scene_t>(data, "scene");
	if (!scene)
		return;

	obs_sceneitem_t *sceneItem = GetCalldataPointer<obs_sceneitem_t>(data, "item");
	if (!sceneItem)
		return;

	OBSCanvasAutoRelease canvas = obs_source_get_canvas(obs_scene_get_source(scene));
	if (!canvas || !(obs_canvas_get_flags(canvas) & MAIN))
		return;

	eventHandler->BroadcastTypedEvent<SceneItemRemovedEvent>({
		.sceneName = obs_source_get_name(obs_scene_get_source(scene)),
		.sceneUuid = obs_source_get_uuid(obs_scene_get_source(scene)),
		.sourceName = obs_source_get_name(obs_sceneitem_get_source(sceneItem)),
		.sourceUuid = obs_source_get_uuid(obs_sceneitem_get_source(sceneItem)),
		.sceneItemId = obs_sceneitem_get_id(sceneItem),
	});
}

void EventHandler::HandleSceneItemListReindexed(void *param, calldata_t *data)
{
	auto eventHandler = static_cast<EventHandler *>(param);

	obs_scene_t *scene = GetCalldataPointer<obs_scene_t>(data, "scene");
	if (!scene)
		return;

	OBSCanvasAutoRelease canvas = obs_source_get_canvas(obs_scene_get_source(scene));
	if (!canvas || !(obs_canvas_get_flags(canvas) & MAIN))
		return;

	eventHandler->BroadcastTypedEvent<SceneItemListReindexedEvent>({
		.sceneName = obs_source_get_name(obs_scene_get_source(scene)),
		.sceneUuid = obs_source_get_uuid(obs_scene_get_source(scene)),
		.sceneItems = Utils::Obs::ArrayHelper::GetSceneItemBasicList(scene),
	});
}

void EventHandler::HandleSceneItemEnableStateChanged(void *param, calldata_t *data)
{
	auto eventHandler = static_cast<EventHandler *>(param);

	obs_scene_t *scene = GetCalldataPointer<obs_scene_t>(data, "scene");
	if (!scene)
		return;

	obs_sceneitem_t *sceneItem = GetCalldataPointer<obs_sceneitem_t>(data, "item");
	if (!sceneItem)
		return;

	bool sceneItemEnabled = calldata_bool(data, "visible");

	OBSCanvasAutoRelease canvas = obs_source_get_canvas(obs_scene_get_source(scene));
	if (!canvas || !(obs_canvas_get_flags(canvas) & MAIN))
		return;

	eventHandler->BroadcastTypedEvent<SceneItemEnableStateChangedEvent>({
		.sceneName = obs_source_get_name(obs_scene_get_source(scene)),
		.sceneUuid = obs_source_get_uuid(obs_scene_get_source(scene)),
		.sceneItemId = obs_sceneitem_get_id(sceneItem),
		.sceneItemEnabled = sceneItemEnabled,
	});
}

void EventHandler::HandleSceneItemLockStateChanged(void *param, calldata_t *data)
{
	auto eventHandler = static_cast<EventHandler *>(param);

	obs_scene_t *scene = GetCalldataPointer<obs_scene_t>(data, "scene");
	if (!scene)
		return;

	obs_sceneitem_t *sceneItem = GetCalldataPointer<obs_sceneitem_t>(data, "item");
	if (!sceneItem)
		return;

	bool sceneItemLocked = calldata_bool(data, "locked");

	OBSCanvasAutoRelease canvas = obs_source_get_canvas(obs_scene_get_source(scene));
	if (!canvas || !(obs_canvas_get_flags(canvas) & MAIN))
		return;

	eventHandler->BroadcastTypedEvent<SceneItemLockStateChangedEvent>({
		.sceneName = obs_source_get_name(obs_scene_get_source(scene)),
		.sceneUuid = obs_source_get_uuid(obs_scene_get_source(scene)),
		.sceneItemId = obs_sceneitem_get_id(sceneItem),
		.sceneItemLocked = sceneItemLocked,
	});
}

void EventHandler::HandleSceneItemSelected(void *param, calldata_t *data)
{
	auto eventHandler = static_cast<EventHandler *>(param);

	obs_scene_t *scene = GetCalldataPointer<obs_scene_t>(data, "scene");
	if (!scene)
		return;

	obs_sceneitem_t *sceneItem = GetCalldataPointer<obs_sceneitem_t>(data, "item");
	if (!sceneItem)
		return;

	OBSCanvasAutoRelease canvas = obs_source_get_canvas(obs_scene_get_source(scene));
	if (!canvas || !(obs_canvas_get_flags(canvas) & MAIN))
		return;

	eventHandler->BroadcastTypedEvent<SceneItemSelectedEvent>({
		.sceneName = obs_source_get_name(obs_scene_get_source(scene)),
		.sceneUuid = obs_source_get_uuid(obs_scene_get_source(scene)),
		.sceneItemId = obs_sceneitem_get_id(sceneItem),
	});
}

void EventHandler::HandleSceneItemTransformChanged(void *param, calldata_t *data)
{
	auto eventHandler = static_cast<EventHandler *>(param);

	if (!eventHandler->_sceneItemTransformChangedRef.load())
		return;

	obs_scene_t *scene = GetCalldataPointer<obs_scene_t>(data, "scene");
	if (!scene)
		return;

	obs_sceneitem_t *sceneItem = GetCalldataPointer<obs_sceneitem_t>(data, "item");
	if (!sceneItem)
		return;

	OBSCanvasAutoRelease canvas = obs_source_get_canvas(obs_scene_get_source(scene));
	if (!canvas || !(obs_canvas_get_flags(canvas) & MAIN))
		return;

	eventHandler->BroadcastTypedEvent<SceneItemTransformChangedEvent>({
		.sceneName = obs_source_get_name(obs_scene_get_source(scene)),
		.sceneUuid = obs_source_get_uuid(obs_scene_get_source(scene)),
		.sceneItemId = obs_sceneitem_get_id(sceneItem),
		.sceneItemTransform = Utils::Obs::ObjectHelper::GetSceneItemTransform(sceneItem),
	});
}
