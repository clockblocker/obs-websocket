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

// Protocol catalog metadata and descriptions live in src/protocol/Enums.h.
namespace WebSocketCloseCode {
	enum WebSocketCloseCode {
		DontClose = 0,
		UnknownReason = 4000,
		MessageDecodeError = 4002,
		MissingDataField = 4003,
		InvalidDataFieldType = 4004,
		InvalidDataFieldValue = 4005,
		UnknownOpCode = 4006,
		NotIdentified = 4007,
		AlreadyIdentified = 4008,
		AuthenticationFailed = 4009,
		UnsupportedRpcVersion = 4010,
		SessionInvalidated = 4011,
		UnsupportedFeature = 4012,
	};
}
