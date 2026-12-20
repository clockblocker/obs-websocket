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

#include <tuple>

#include "EnumWireNames.h"
#include "events/Canvases.h"
#include "events/Config.h"
#include "events/Filters.h"
#include "events/General.h"
#include "events/Inputs.h"
#include "events/MediaInputs.h"
#include "events/Outputs.h"
#include "events/SceneItems.h"
#include "events/Scenes.h"
#include "events/Transitions.h"
#include "events/Ui.h"

namespace ObsWebSocket::Protocol {

/// All published OBS WebSocket v5 events in canonical catalog order
/// (`ExitStarted` with General, then Inputs..Ui, then `VendorEvent` and `CustomEvent`).
using PublishedEvents = std::tuple<
	CanvasCreatedEvent,
	CanvasRemovedEvent,
	CanvasNameChangedEvent,
	CurrentSceneCollectionChangingEvent,
	CurrentSceneCollectionChangedEvent,
	SceneCollectionListChangedEvent,
	CurrentProfileChangingEvent,
	CurrentProfileChangedEvent,
	ProfileListChangedEvent,
	SourceFilterListReindexedEvent,
	SourceFilterCreatedEvent,
	SourceFilterRemovedEvent,
	SourceFilterNameChangedEvent,
	SourceFilterSettingsChangedEvent,
	SourceFilterEnableStateChangedEvent,
	ExitStartedEvent,
	InputCreatedEvent,
	InputRemovedEvent,
	InputNameChangedEvent,
	InputSettingsChangedEvent,
	InputActiveStateChangedEvent,
	InputShowStateChangedEvent,
	InputMuteStateChangedEvent,
	InputVolumeChangedEvent,
	InputAudioBalanceChangedEvent,
	InputAudioSyncOffsetChangedEvent,
	InputAudioTracksChangedEvent,
	InputAudioMonitorTypeChangedEvent,
	InputVolumeMetersEvent,
	MediaInputPlaybackStartedEvent,
	MediaInputPlaybackEndedEvent,
	MediaInputActionTriggeredEvent,
	StreamStateChangedEvent,
	RecordStateChangedEvent,
	RecordFileChangedEvent,
	ReplayBufferStateChangedEvent,
	VirtualcamStateChangedEvent,
	ReplayBufferSavedEvent,
	SceneItemCreatedEvent,
	SceneItemRemovedEvent,
	SceneItemListReindexedEvent,
	SceneItemEnableStateChangedEvent,
	SceneItemLockStateChangedEvent,
	SceneItemSelectedEvent,
	SceneItemTransformChangedEvent,
	SceneCreatedEvent,
	SceneRemovedEvent,
	SceneNameChangedEvent,
	CurrentProgramSceneChangedEvent,
	CurrentPreviewSceneChangedEvent,
	SceneListChangedEvent,
	CurrentSceneTransitionChangedEvent,
	CurrentSceneTransitionDurationChangedEvent,
	SceneTransitionStartedEvent,
	SceneTransitionEndedEvent,
	SceneTransitionVideoEndedEvent,
	StudioModeStateChangedEvent,
	ScreenshotSavedEvent,
	VendorEventEvent,
	CustomEventEvent
>;

} // namespace ObsWebSocket::Protocol
