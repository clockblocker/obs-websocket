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

#include <rfl/rpc/Types.hpp>

#include "../requests/Transitions.h"
#include "../types/EmptyPayload.h"

namespace ObsWebSocket::Protocol {

using GetTransitionKindListProc = rfl::rpc::Procedure<"GetTransitionKindList", EmptyPayload, GetTransitionKindListResponse>;
using GetSceneTransitionListProc = rfl::rpc::Procedure<"GetSceneTransitionList", EmptyPayload, GetSceneTransitionListResponse>;
using GetCurrentSceneTransitionProc = rfl::rpc::Procedure<"GetCurrentSceneTransition", EmptyPayload, GetCurrentSceneTransitionResponse>;
using SetCurrentSceneTransitionProc = rfl::rpc::Procedure<"SetCurrentSceneTransition", SetCurrentSceneTransitionRequest, EmptyPayload>;
using SetCurrentSceneTransitionDurationProc = rfl::rpc::Procedure<"SetCurrentSceneTransitionDuration", SetCurrentSceneTransitionDurationRequest, EmptyPayload>;
using SetCurrentSceneTransitionSettingsProc = rfl::rpc::Procedure<"SetCurrentSceneTransitionSettings", SetCurrentSceneTransitionSettingsRequest, EmptyPayload>;
using GetCurrentSceneTransitionCursorProc = rfl::rpc::Procedure<"GetCurrentSceneTransitionCursor", EmptyPayload, GetCurrentSceneTransitionCursorResponse>;
using TriggerStudioModeTransitionProc = rfl::rpc::Procedure<"TriggerStudioModeTransition", EmptyPayload, EmptyPayload>;
using SetTBarPositionProc = rfl::rpc::Procedure<"SetTBarPosition", SetTBarPositionRequest, EmptyPayload>;

using TransitionsRequestProcedures = rfl::rpc::Group<
	GetTransitionKindListProc,
	GetSceneTransitionListProc,
	GetCurrentSceneTransitionProc,
	SetCurrentSceneTransitionProc,
	SetCurrentSceneTransitionDurationProc,
	SetCurrentSceneTransitionSettingsProc,
	GetCurrentSceneTransitionCursorProc,
	TriggerStudioModeTransitionProc,
	SetTBarPositionProc
>;

} // namespace ObsWebSocket::Protocol
