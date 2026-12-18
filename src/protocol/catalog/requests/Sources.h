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

#include <array>
#include <string_view>

#include <rfl/SchemaName.hpp>

#include "../../procedures/Sources.h"
#include "../CatalogMeta.h"

namespace rfl {

template <>
struct Documentation<ObsWebSocket::Protocol::GetSourceActiveRequest, ObsWebSocket::Protocol::ObsCatalog> {
	static constexpr std::array<FieldDoc, 3> fields = {{
		{.name = "canvasUuid", .description = "UUID of the canvas the source is in, if using sourceName field"},
		{.name = "sourceName", .description = "Name of the source to get the active state of"},
		{.name = "sourceUuid", .description = "UUID of the source to get the active state of"},
	}};
};

template <>
struct Documentation<ObsWebSocket::Protocol::GetSourceActiveResponse, ObsWebSocket::Protocol::ObsCatalog> {
	static constexpr std::array<FieldDoc, 2> fields = {{
		{.name = "videoActive", .description = "Whether the source is showing in Program"},
		{.name = "videoShowing", .description = "Whether the source is showing in the UI (Preview, Projector, Properties)"},
	}};
};

template <>
struct Documentation<ObsWebSocket::Protocol::GetSourceScreenshotRequest, ObsWebSocket::Protocol::ObsCatalog> {
	static constexpr std::array<FieldDoc, 7> fields = {{
		{.name = "canvasUuid", .description = "UUID of the canvas the source is in, if using sourceName field"},
		{.name = "sourceName", .description = "Name of the source to take a screenshot of"},
		{.name = "sourceUuid", .description = "UUID of the source to take a screenshot of"},
		{.name = "imageFormat", .description = "Image compression format to use. Use `GetVersion` to get compatible image formats"},
		{.name = "imageWidth", .description = "Width to scale the screenshot to"},
		{.name = "imageHeight", .description = "Height to scale the screenshot to"},
		{.name = "imageCompressionQuality", .description = "Compression quality to use. 0 for high compression, 100 for uncompressed. -1 to use \"default\" (whatever that means, idk)"},
	}};
};

template <>
struct Documentation<ObsWebSocket::Protocol::GetSourceScreenshotResponse, ObsWebSocket::Protocol::ObsCatalog> {
	static constexpr std::array<FieldDoc, 1> fields = {{
		{.name = "imageData", .description = "Base64-encoded screenshot"},
	}};
};

template <>
struct Documentation<ObsWebSocket::Protocol::SaveSourceScreenshotRequest, ObsWebSocket::Protocol::ObsCatalog> {
	static constexpr std::array<FieldDoc, 8> fields = {{
		{.name = "canvasUuid", .description = "UUID of the canvas the source is in, if using sourceName field"},
		{.name = "sourceName", .description = "Name of the source to take a screenshot of"},
		{.name = "sourceUuid", .description = "UUID of the source to take a screenshot of"},
		{.name = "imageFormat", .description = "Image compression format to use. Use `GetVersion` to get compatible image formats"},
		{.name = "imageFilePath", .description = "Path to save the screenshot file to. Eg. `C:\\Users\\user\\Desktop\\screenshot.png`"},
		{.name = "imageWidth", .description = "Width to scale the screenshot to"},
		{.name = "imageHeight", .description = "Height to scale the screenshot to"},
		{.name = "imageCompressionQuality", .description = "Compression quality to use. 0 for high compression, 100 for uncompressed. -1 to use \"default\" (whatever that means, idk)"},
	}};
};


template <> struct SchemaName<ObsWebSocket::Protocol::GetSourceActiveRequest> { static constexpr std::string_view value = "GetSourceActiveRequest"; };
template <> struct SchemaName<ObsWebSocket::Protocol::GetSourceActiveResponse> { static constexpr std::string_view value = "GetSourceActiveResponse"; };
template <> struct SchemaName<ObsWebSocket::Protocol::GetSourceScreenshotRequest> { static constexpr std::string_view value = "GetSourceScreenshotRequest"; };
template <> struct SchemaName<ObsWebSocket::Protocol::GetSourceScreenshotResponse> { static constexpr std::string_view value = "GetSourceScreenshotResponse"; };
template <> struct SchemaName<ObsWebSocket::Protocol::SaveSourceScreenshotRequest> { static constexpr std::string_view value = "SaveSourceScreenshotRequest"; };
template <> struct SchemaName<ObsWebSocket::Protocol::GetSourcePrivateSettingsRequest> { static constexpr std::string_view value = "GetSourcePrivateSettingsRequest"; };
template <> struct SchemaName<ObsWebSocket::Protocol::GetSourcePrivateSettingsResponse> { static constexpr std::string_view value = "GetSourcePrivateSettingsResponse"; };
template <> struct SchemaName<ObsWebSocket::Protocol::SetSourcePrivateSettingsRequest> { static constexpr std::string_view value = "SetSourcePrivateSettingsRequest"; };

} // namespace rfl

namespace ObsWebSocket::Protocol {

template <>
struct FieldCatalogExtras<GetSourceScreenshotRequest> {
	static constexpr std::array<FieldCatalogExtra, 3> entries = {{
		{.wireName = "imageWidth", .optionalBehavior = "Source value is used"},
		{.wireName = "imageHeight", .optionalBehavior = "Source value is used"},
		{.wireName = "imageCompressionQuality", .optionalBehavior = "-1"},
	}};
};

template <>
struct FieldCatalogExtras<SaveSourceScreenshotRequest> {
	static constexpr std::array<FieldCatalogExtra, 3> entries = {{
		{.wireName = "imageWidth", .optionalBehavior = "Source value is used"},
		{.wireName = "imageHeight", .optionalBehavior = "Source value is used"},
		{.wireName = "imageCompressionQuality", .optionalBehavior = "-1"},
	}};
};

template <>
struct RequestContract<GetSourceActiveProc> {
	static constexpr RequestContractMeta meta{
		.description = "Gets the active and show state of a source.\n\n**Compatible with inputs and scenes.**",
		.category = "sources",
		.complexity = 2,
		.initialVersion = "5.0.0",
		.rpcVersion = -1,
	};
};

template <>
struct RequestContract<GetSourceScreenshotProc> {
	static constexpr RequestContractMeta meta{
		.description = "Gets a Base64-encoded screenshot of a source.\n\nThe `imageWidth` and `imageHeight` parameters are treated as \"scale to inner\", meaning the smallest ratio will be used and the aspect ratio of the original resolution is kept.\nIf `imageWidth` and `imageHeight` are not specified, the compressed image will use the full resolution of the source.\n\n**Compatible with inputs and scenes.**",
		.category = "sources",
		.complexity = 4,
		.initialVersion = "5.0.0",
		.rpcVersion = -1,
	};
};

template <>
struct RequestContract<SaveSourceScreenshotProc> {
	static constexpr RequestContractMeta meta{
		.description = "Saves a screenshot of a source to the filesystem.\n\nThe `imageWidth` and `imageHeight` parameters are treated as \"scale to inner\", meaning the smallest ratio will be used and the aspect ratio of the original resolution is kept.\nIf `imageWidth` and `imageHeight` are not specified, the compressed image will use the full resolution of the source.\n\n**Compatible with inputs and scenes.**",
		.category = "sources",
		.complexity = 3,
		.initialVersion = "5.0.0",
		.rpcVersion = -1,
	};
};

} // namespace ObsWebSocket::Protocol
