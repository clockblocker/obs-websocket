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

#include <optional>
#include <string>

#include "../types/DynamicObject.h"
#include "../types/Validation.h"

namespace ObsWebSocket::Protocol {

struct GetSourceActiveRequest {
	std::optional<NonEmptyString> canvasUuid;
	std::optional<NonEmptyString> sourceName;
	std::optional<NonEmptyString> sourceUuid;
};

struct GetSourceActiveResponse {
	bool videoActive = false;
	bool videoShowing = false;
};

struct GetSourceScreenshotRequest {
	std::optional<NonEmptyString> canvasUuid;
	std::optional<NonEmptyString> sourceName;
	std::optional<NonEmptyString> sourceUuid;
	NonEmptyString imageFormat;
	std::optional<ScreenshotDimension> imageWidth;
	std::optional<ScreenshotDimension> imageHeight;
	std::optional<ScreenshotQuality> imageCompressionQuality;
};

struct GetSourceScreenshotResponse {
	std::string imageData;
};

struct SaveSourceScreenshotRequest {
	std::optional<NonEmptyString> canvasUuid;
	std::optional<NonEmptyString> sourceName;
	std::optional<NonEmptyString> sourceUuid;
	NonEmptyString imageFormat;
	NonEmptyString imageFilePath;
	std::optional<ScreenshotDimension> imageWidth;
	std::optional<ScreenshotDimension> imageHeight;
	std::optional<ScreenshotQuality> imageCompressionQuality;
};

/// Intentionally undocumented private settings request.
struct GetSourcePrivateSettingsRequest {
	std::optional<NonEmptyString> canvasUuid;
	std::optional<NonEmptyString> sourceName;
	std::optional<NonEmptyString> sourceUuid;
};

struct GetSourcePrivateSettingsResponse {
	RawJsonObject sourceSettings = MakeEmptyRawJsonObject();
};

/// Intentionally undocumented private settings request.
struct SetSourcePrivateSettingsRequest {
	std::optional<NonEmptyString> canvasUuid;
	std::optional<NonEmptyString> sourceName;
	std::optional<NonEmptyString> sourceUuid;
	RawJsonObject sourceSettings;
};

} // namespace ObsWebSocket::Protocol
