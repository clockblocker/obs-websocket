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

#include "../../procedures/Sources.h"
#include "../CatalogMeta.h"
#include "../SelectorProse.h"

namespace ObsWebSocket::Protocol {

struct SourcesRequestDocs {
	static constexpr auto entries = []() consteval {
		constexpr auto d = ObsCategoryBuilder("sources");
		return rfl::doc_section(
			d.proc<GetSourceActiveProc>(
				{.description = "Gets the active and show state of a source.\n\n**Compatible with inputs and scenes.**", .complexity = 2},
				rfl::resp_fields({
					{"videoActive", "Whether the source is showing in Program"},
					{"videoShowing", "Whether the source is showing in the UI (Preview, Projector, Properties)"},
				}),
				rfl::req_overrides({
					{"canvasUuid", "UUID of the canvas the source is in, if using sourceName field"},
					{"sourceName", "Name of the source to get the active state of"},
					{"sourceUuid", "UUID of the source to get the active state of"},
				})),
			d.proc<GetSourceScreenshotProc>(
				{.description = "Gets a Base64-encoded screenshot of a source.\n\nThe `imageWidth` and `imageHeight` parameters are treated as \"scale to inner\", meaning the smallest ratio will be used and the aspect ratio of the original resolution is kept.\nIf `imageWidth` and `imageHeight` are not specified, the compressed image will use the full resolution of the source.\n\n**Compatible with inputs and scenes.**", .complexity = 4},
				rfl::req_fields({
					{"canvasUuid", "UUID of the canvas the source is in, if using sourceName field"},
					{"sourceName", "Name of the source to take a screenshot of"},
					{"sourceUuid", "UUID of the source to take a screenshot of"},
					{"imageFormat", "Image compression format to use. Use `GetVersion` to get compatible image formats"},
					{"imageWidth", "Width to scale the screenshot to"},
					{"imageHeight", "Height to scale the screenshot to"},
					{"imageCompressionQuality", "Compression quality to use. 0 for high compression, 100 for uncompressed. -1 to use \"default\" (whatever that means, idk)"},
				}),
				rfl::resp_fields({
					{"imageData", "Base64-encoded screenshot"},
				}),
				d.req_extras({
					{.wireName = "imageWidth", .optionalBehavior = "Source value is used"},
					{.wireName = "imageHeight", .optionalBehavior = "Source value is used"},
					{.wireName = "imageCompressionQuality", .optionalBehavior = "-1"},
				})),
			d.proc<SaveSourceScreenshotProc>(
				{.description = "Saves a screenshot of a source to the filesystem.\n\nThe `imageWidth` and `imageHeight` parameters are treated as \"scale to inner\", meaning the smallest ratio will be used and the aspect ratio of the original resolution is kept.\nIf `imageWidth` and `imageHeight` are not specified, the compressed image will use the full resolution of the source.\n\n**Compatible with inputs and scenes.**", .complexity = 3},
				rfl::req_fields({
					{"canvasUuid", "UUID of the canvas the source is in, if using sourceName field"},
					{"sourceName", "Name of the source to take a screenshot of"},
					{"sourceUuid", "UUID of the source to take a screenshot of"},
					{"imageFormat", "Image compression format to use. Use `GetVersion` to get compatible image formats"},
					{"imageFilePath", "Path to save the screenshot file to. Eg. `C:\\Users\\user\\Desktop\\screenshot.png`"},
					{"imageWidth", "Width to scale the screenshot to"},
					{"imageHeight", "Height to scale the screenshot to"},
					{"imageCompressionQuality", "Compression quality to use. 0 for high compression, 100 for uncompressed. -1 to use \"default\" (whatever that means, idk)"},
				}),
				d.req_extras({
					{.wireName = "imageWidth", .optionalBehavior = "Source value is used"},
					{.wireName = "imageHeight", .optionalBehavior = "Source value is used"},
					{.wireName = "imageCompressionQuality", .optionalBehavior = "-1"},
				})));
	}();
};

} // namespace ObsWebSocket::Protocol
