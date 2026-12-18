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

#include "../requests/General.h"
#include "../types/EmptyPayload.h"

namespace ObsWebSocket::Protocol {

using GetVersionProc = rfl::rpc::Procedure<"GetVersion", EmptyPayload, GetVersionResponse>;
using GetStatsProc = rfl::rpc::Procedure<"GetStats", EmptyPayload, GetStatsResponse>;
using BroadcastCustomEventProc = rfl::rpc::Procedure<"BroadcastCustomEvent", BroadcastCustomEventRequest, EmptyPayload>;
using CallVendorRequestProc = rfl::rpc::Procedure<"CallVendorRequest", CallVendorRequestRequest, CallVendorRequestResponse>;
using GetHotkeyListProc = rfl::rpc::Procedure<"GetHotkeyList", EmptyPayload, GetHotkeyListResponse>;
using TriggerHotkeyByNameProc = rfl::rpc::Procedure<"TriggerHotkeyByName", TriggerHotkeyByNameRequest, EmptyPayload>;
using TriggerHotkeyByKeySequenceProc = rfl::rpc::Procedure<"TriggerHotkeyByKeySequence", TriggerHotkeyByKeySequenceRequest, EmptyPayload>;
using SleepProc = rfl::rpc::Procedure<"Sleep", SleepRequest, EmptyPayload>;

using GeneralRequestProcedures = rfl::rpc::Group<
	GetVersionProc,
	GetStatsProc,
	BroadcastCustomEventProc,
	CallVendorRequestProc,
	GetHotkeyListProc,
	TriggerHotkeyByNameProc,
	TriggerHotkeyByKeySequenceProc,
	SleepProc
>;

} // namespace ObsWebSocket::Protocol
