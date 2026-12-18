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

#include "RequestHandler.h"
#include "rpc/Binding.h"
#include "rpc/TypedRequest.h"
#include "../protocol/procedures/MediaInputs.h"
#include "../utils/ObsEnumConvert.h"

using namespace ObsWebSocket::Protocol;
using namespace ObsWebSocket::Rpc;

static bool IsMediaTimeValid(obs_source_t *input)
{
	auto mediaState = obs_source_media_get_state(input);
	return mediaState == OBS_MEDIA_STATE_PLAYING || mediaState == OBS_MEDIA_STATE_PAUSED;
}

static RequestResult Handle(Of<GetMediaInputStatusProc>, const Request &request)
{
	RequestStatus::RequestStatus statusCode;
	std::string comment;
	auto req = ParseRequest<GetMediaInputStatusRequest>(request, statusCode, comment);
	if (!req)
		return RequestResult::Error(statusCode, comment);

	OBSSourceAutoRelease input = AcquireInput(*req, statusCode, comment);
	if (!input)
		return RequestResult::Error(statusCode, comment);

	GetMediaInputStatusResponse resp{
		.mediaState = Utils::Json::ToProtocolMediaState(obs_source_media_get_state(input)),
	};

	if (IsMediaTimeValid(input)) {
		resp.mediaDuration = obs_source_media_get_duration(input);
		resp.mediaCursor = obs_source_media_get_time(input);
	} else {
		resp.mediaDuration = std::nullopt;
		resp.mediaCursor = std::nullopt;
	}

	return MakeResponse(resp);
}

static RequestResult Handle(Of<SetMediaInputCursorProc>, const Request &request)
{
	RequestStatus::RequestStatus statusCode;
	std::string comment;
	auto req = ParseRequest<SetMediaInputCursorRequest>(request, statusCode, comment);
	if (!req)
		return RequestResult::Error(statusCode, comment);

	OBSSourceAutoRelease input = AcquireInput(*req, statusCode, comment);
	if (!input)
		return RequestResult::Error(statusCode, comment);

	if (!IsMediaTimeValid(input))
		return RequestResult::Error(RequestStatus::InvalidResourceState,
					    "The media input must be playing or paused in order to set the cursor position.");

	// Yes, we're setting the time without checking if it's valid. Can't baby everything.
	obs_source_media_set_time(input, req->mediaCursor.value());

	return RequestResult::Success();
}

static RequestResult Handle(Of<OffsetMediaInputCursorProc>, const Request &request)
{
	RequestStatus::RequestStatus statusCode;
	std::string comment;
	auto req = ParseRequest<OffsetMediaInputCursorRequest>(request, statusCode, comment);
	if (!req)
		return RequestResult::Error(statusCode, comment);

	OBSSourceAutoRelease input = AcquireInput(*req, statusCode, comment);
	if (!input)
		return RequestResult::Error(statusCode, comment);

	if (!IsMediaTimeValid(input))
		return RequestResult::Error(RequestStatus::InvalidResourceState,
					    "The media input must be playing or paused in order to set the cursor position.");

	int64_t mediaCursor = obs_source_media_get_time(input) + req->mediaCursorOffset;
	if (mediaCursor < 0)
		mediaCursor = 0;

	obs_source_media_set_time(input, mediaCursor);

	return RequestResult::Success();
}

static RequestResult Handle(Of<TriggerMediaInputActionProc>, const Request &request)
{
	RequestStatus::RequestStatus statusCode;
	std::string comment;
	auto req = ParseRequest<TriggerMediaInputActionRequest>(request, statusCode, comment);
	if (!req)
		return RequestResult::Error(statusCode, comment);

	OBSSourceAutoRelease input = AcquireInput(*req, statusCode, comment);
	if (!input)
		return RequestResult::Error(statusCode, comment);

	switch (req->mediaAction) {
	default:
	case OBS_WEBSOCKET_MEDIA_INPUT_ACTION_NONE:
		return RequestResult::Error(RequestStatus::InvalidRequestField,
					    "You have specified an invalid media input action.");
	case OBS_WEBSOCKET_MEDIA_INPUT_ACTION_PLAY:
		// Shoutout to whoever implemented this API call like this
		obs_source_media_play_pause(input, false);
		break;
	case OBS_WEBSOCKET_MEDIA_INPUT_ACTION_PAUSE:
		obs_source_media_play_pause(input, true);
		break;
	case OBS_WEBSOCKET_MEDIA_INPUT_ACTION_STOP:
		obs_source_media_stop(input);
		break;
	case OBS_WEBSOCKET_MEDIA_INPUT_ACTION_RESTART:
		// I'm only implementing this because I'm nice. I think its a really dumb action.
		obs_source_media_restart(input);
		break;
	case OBS_WEBSOCKET_MEDIA_INPUT_ACTION_NEXT:
		obs_source_media_next(input);
		break;
	case OBS_WEBSOCKET_MEDIA_INPUT_ACTION_PREVIOUS:
		obs_source_media_previous(input);
		break;
	}

	return RequestResult::Success();
}

OBS_BIND_CATEGORY(MediaInputs, MediaInputsRequestProcedures)
