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

#include <stdint.h>

// Protocol catalog metadata and descriptions live in src/protocol/Enums.h.
namespace RequestBatchExecutionType {
	enum RequestBatchExecutionType : int8_t {
		None = -1,
		SerialRealtime = 0,
		SerialFrame = 1,
		Parallel = 2,
	};

	inline bool IsValid(int8_t executionType)
	{
		return executionType >= None && executionType <= Parallel;
	}
}
