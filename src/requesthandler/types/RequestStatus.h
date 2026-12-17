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
namespace RequestStatus {
	enum RequestStatus {
		Unknown = 0,

		NoError = 10,

		Success = 100,

		MissingRequestType = 203,
		UnknownRequestType = 204,
		GenericError = 205,
		UnsupportedRequestBatchExecutionType = 206,
		NotReady = 207,

		MissingRequestField = 300,
		MissingRequestData = 301,

		InvalidRequestField = 400,
		InvalidRequestFieldType = 401,
		RequestFieldOutOfRange = 402,
		RequestFieldEmpty = 403,
		TooManyRequestFields = 404,

		OutputRunning = 500,
		OutputNotRunning = 501,
		OutputPaused = 502,
		OutputNotPaused = 503,
		OutputDisabled = 504,
		StudioModeActive = 505,
		StudioModeNotActive = 506,

		ResourceNotFound = 600,
		ResourceAlreadyExists = 601,
		InvalidResourceType = 602,
		NotEnoughResources = 603,
		InvalidResourceState = 604,
		InvalidInputKind = 605,
		ResourceNotConfigurable = 606,
		InvalidFilterKind = 607,

		ResourceCreationFailed = 700,
		ResourceActionFailed = 701,
		RequestProcessingFailed = 702,
		CannotAct = 703,
	};
}
