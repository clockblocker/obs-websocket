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

#include <rfl/Flatten.hpp>
#include <rfl/rpc/Types.hpp>

#include "../types/DynamicObject.h"
#include "../types/EmptyPayload.h"
#include "../types/Selectors.h"
#include "../types/Validation.h"

namespace ObsWebSocket::Protocol {

using GetSourceActiveRequest = SourceSelector;

struct GetSourceActiveResponse {
	bool videoActive = false;
	bool videoShowing = false;
};

struct GetSourceScreenshotRequest {
	rfl::Flatten<SourceSelector> source;
	NonEmptyString imageFormat;
	std::optional<ScreenshotDimension> imageWidth;
	std::optional<ScreenshotDimension> imageHeight;
	std::optional<ScreenshotQuality> imageCompressionQuality;
};

struct GetSourceScreenshotResponse {
	std::string imageData;
};

struct SaveSourceScreenshotRequest {
	rfl::Flatten<SourceSelector> source;
	NonEmptyString imageFormat;
	NonEmptyString imageFilePath;
	std::optional<ScreenshotDimension> imageWidth;
	std::optional<ScreenshotDimension> imageHeight;
	std::optional<ScreenshotQuality> imageCompressionQuality;
};

/// Intentionally undocumented private settings request.
using GetSourcePrivateSettingsRequest = SourceSelector;

struct GetSourcePrivateSettingsResponse {
	RawJsonObject sourceSettings = MakeEmptyRawJsonObject();
};

/// Intentionally undocumented private settings request.
struct SetSourcePrivateSettingsRequest {
	rfl::Flatten<SourceSelector> source;
	RawJsonObject sourceSettings;
};

using GetSourceActiveProc = rfl::rpc::Procedure<"GetSourceActive", GetSourceActiveRequest, GetSourceActiveResponse>;
using GetSourceScreenshotProc = rfl::rpc::Procedure<"GetSourceScreenshot", GetSourceScreenshotRequest, GetSourceScreenshotResponse>;
using SaveSourceScreenshotProc = rfl::rpc::Procedure<"SaveSourceScreenshot", SaveSourceScreenshotRequest, EmptyPayload>;
using GetSourcePrivateSettingsProc = rfl::rpc::Procedure<"GetSourcePrivateSettings", GetSourcePrivateSettingsRequest, GetSourcePrivateSettingsResponse>;
using SetSourcePrivateSettingsProc = rfl::rpc::Procedure<"SetSourcePrivateSettings", SetSourcePrivateSettingsRequest, EmptyPayload>;

using SourcesRequestProcedures = rfl::rpc::Group<
	GetSourceActiveProc,
	GetSourceScreenshotProc,
	SaveSourceScreenshotProc
>;

using SourcesPrivateRequestProcedures = rfl::rpc::Group<
	GetSourcePrivateSettingsProc,
	SetSourcePrivateSettingsProc
>;

} // namespace ObsWebSocket::Protocol
