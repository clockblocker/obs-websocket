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

#include <cstring>

#include <QBuffer>
#include <QImageWriter>
#include <QFileInfo>
#include <QImage>
#include <QDir>

#include "RequestHandler.h"
#include "rpc/Binding.h"
#include "rpc/TypedRequest.h"
#include "../protocol/procedures/Sources.h"
#include "../utils/Json.h"

using namespace ObsWebSocket::Protocol;
using namespace ObsWebSocket::Rpc;

static QImage TakeSourceScreenshot(obs_source_t *source, bool &success, uint32_t requestedWidth = 0, uint32_t requestedHeight = 0)
{
	// Get info about the requested source
	const uint32_t sourceWidth = obs_source_get_width(source);
	const uint32_t sourceHeight = obs_source_get_height(source);
	const double sourceAspectRatio = ((double)sourceWidth / (double)sourceHeight);

	uint32_t imgWidth = sourceWidth;
	uint32_t imgHeight = sourceHeight;

	// Determine suitable image width
	if (requestedWidth) {
		imgWidth = requestedWidth;

		if (!requestedHeight)
			imgHeight = static_cast<uint32_t>((double)imgWidth / sourceAspectRatio);
	}

	// Determine suitable image height
	if (requestedHeight) {
		imgHeight = requestedHeight;

		if (!requestedWidth)
			imgWidth = static_cast<uint32_t>((double)imgHeight * sourceAspectRatio);
	}

	// Create final image texture
	QImage ret(imgWidth, imgHeight, QImage::Format::Format_RGBA8888);
	ret.fill(0);

	// Video image buffer
	uint8_t *videoData = nullptr;
	uint32_t videoLinesize = 0;

	// Enter graphics context
	obs_enter_graphics();

	gs_texrender_t *texRender = gs_texrender_create(GS_RGBA, GS_ZS_NONE);
	gs_stagesurf_t *stageSurface = gs_stagesurface_create(imgWidth, imgHeight, GS_RGBA);

	success = false;
	gs_texrender_reset(texRender);
	if (gs_texrender_begin(texRender, imgWidth, imgHeight)) {
		vec4 background;
		vec4_zero(&background);

		gs_clear(GS_CLEAR_COLOR, &background, 0.0f, 0);
		gs_ortho(0.0f, (float)sourceWidth, 0.0f, (float)sourceHeight, -100.0f, 100.0f);

		gs_blend_state_push();
		gs_blend_function(GS_BLEND_ONE, GS_BLEND_ZERO);

		obs_source_inc_showing(source);
		obs_source_video_render(source);
		obs_source_dec_showing(source);

		gs_blend_state_pop();
		gs_texrender_end(texRender);

		gs_stage_texture(stageSurface, gs_texrender_get_texture(texRender));
		if (gs_stagesurface_map(stageSurface, &videoData, &videoLinesize)) {
			int lineSize = ret.bytesPerLine();
			for (uint32_t y = 0; y < imgHeight; y++) {
				memcpy(ret.scanLine(y), videoData + (y * videoLinesize), lineSize);
			}
			gs_stagesurface_unmap(stageSurface);
			success = true;
		}
	}

	gs_stagesurface_destroy(stageSurface);
	gs_texrender_destroy(texRender);

	obs_leave_graphics();

	return ret;
}

static bool IsImageFormatValid(const std::string &format)
{
	QByteArrayList supportedFormats = QImageWriter::supportedImageFormats();
	return supportedFormats.contains(format.c_str());
}

static RequestResult Handle(Of<GetSourceActiveProc>, const Request &request)
{
	RequestStatus::RequestStatus statusCode;
	std::string comment;
	auto req = ParseRequest<GetSourceActiveRequest>(request, statusCode, comment);
	if (!req)
		return RequestResult::Error(statusCode, comment);

	OBSSourceAutoRelease source = AcquireSource(*req, statusCode, comment);
	if (!source)
		return RequestResult::Error(statusCode, comment);

	if (obs_source_get_type(source) != OBS_SOURCE_TYPE_INPUT && obs_source_get_type(source) != OBS_SOURCE_TYPE_SCENE)
		return RequestResult::Error(RequestStatus::InvalidResourceType, "The specified source is not an input or a scene.");

	GetSourceActiveResponse resp{
		.videoActive = obs_source_active(source),
		.videoShowing = obs_source_showing(source),
	};
	return MakeResponse(resp);
}

static RequestResult Handle(Of<GetSourceScreenshotProc>, const Request &request)
{
	RequestStatus::RequestStatus statusCode;
	std::string comment;
	auto req = ParseRequest<GetSourceScreenshotRequest>(request, statusCode, comment);
	if (!req)
		return RequestResult::Error(statusCode, comment);

	OBSSourceAutoRelease source = AcquireSource(*req, statusCode, comment);
	if (!source)
		return RequestResult::Error(statusCode, comment);

	if (obs_source_get_type(source) != OBS_SOURCE_TYPE_INPUT && obs_source_get_type(source) != OBS_SOURCE_TYPE_SCENE)
		return RequestResult::Error(RequestStatus::InvalidResourceType, "The specified source is not an input or a scene.");

	const std::string &imageFormat = req->imageFormat.value();
	if (!IsImageFormatValid(imageFormat))
		return RequestResult::Error(RequestStatus::InvalidRequestField,
					    "Your specified image format is invalid or not supported by this system.");

	const uint32_t requestedWidth = req->imageWidth.has_value() ? req->imageWidth->value() : 0;
	const uint32_t requestedHeight = req->imageHeight.has_value() ? req->imageHeight->value() : 0;
	const int compressionQuality = req->imageCompressionQuality.has_value() ? req->imageCompressionQuality->value() : -1;

	bool success;
	QImage renderedImage = TakeSourceScreenshot(source, success, requestedWidth, requestedHeight);

	if (!success)
		return RequestResult::Error(RequestStatus::RequestProcessingFailed, "Failed to render screenshot.");

	QByteArray encodedImgBytes;
	QBuffer buffer(&encodedImgBytes);
	buffer.open(QBuffer::WriteOnly);

	if (!renderedImage.save(&buffer, imageFormat.c_str(), compressionQuality))
		return RequestResult::Error(RequestStatus::RequestProcessingFailed, "Failed to encode screenshot.");

	buffer.close();

	QString encodedPicture = QString("data:image/%1;base64,").arg(imageFormat.c_str()).append(encodedImgBytes.toBase64());

	GetSourceScreenshotResponse resp{
		.imageData = encodedPicture.toStdString(),
	};
	return MakeResponse(resp);
}

static RequestResult Handle(Of<SaveSourceScreenshotProc>, const Request &request)
{
	RequestStatus::RequestStatus statusCode;
	std::string comment;
	auto req = ParseRequest<SaveSourceScreenshotRequest>(request, statusCode, comment);
	if (!req)
		return RequestResult::Error(statusCode, comment);

	OBSSourceAutoRelease source = AcquireSource(*req, statusCode, comment);
	if (!source)
		return RequestResult::Error(statusCode, comment);

	if (obs_source_get_type(source) != OBS_SOURCE_TYPE_INPUT && obs_source_get_type(source) != OBS_SOURCE_TYPE_SCENE)
		return RequestResult::Error(RequestStatus::InvalidResourceType, "The specified source is not an input or a scene.");

	const std::string &imageFormat = req->imageFormat.value();
	const std::string &imageFilePath = req->imageFilePath.value();

	if (!IsImageFormatValid(imageFormat))
		return RequestResult::Error(RequestStatus::InvalidRequestField,
					    "Your specified image format is invalid or not supported by this system.");

	QFileInfo filePathInfo(QString::fromStdString(imageFilePath));
	if (!filePathInfo.absoluteDir().exists())
		return RequestResult::Error(RequestStatus::ResourceNotFound, "The directory for your file path does not exist.");

	const uint32_t requestedWidth = req->imageWidth.has_value() ? req->imageWidth->value() : 0;
	const uint32_t requestedHeight = req->imageHeight.has_value() ? req->imageHeight->value() : 0;
	const int compressionQuality = req->imageCompressionQuality.has_value() ? req->imageCompressionQuality->value() : -1;

	bool success;
	QImage renderedImage = TakeSourceScreenshot(source, success, requestedWidth, requestedHeight);

	if (!success)
		return RequestResult::Error(RequestStatus::RequestProcessingFailed, "Failed to render screenshot.");

	QString absoluteFilePath = filePathInfo.absoluteFilePath();

	if (!renderedImage.save(absoluteFilePath, imageFormat.c_str(), compressionQuality))
		return RequestResult::Error(RequestStatus::RequestProcessingFailed, "Failed to save screenshot.");

	return RequestResult::Success();
}

// Intentionally undocumented
static RequestResult Handle(Of<GetSourcePrivateSettingsProc>, const Request &request)
{
	RequestStatus::RequestStatus statusCode;
	std::string comment;
	auto req = ParseRequest<GetSourcePrivateSettingsRequest>(request, statusCode, comment);
	if (!req)
		return RequestResult::Error(statusCode, comment);

	OBSSourceAutoRelease source = AcquireSource(*req, statusCode, comment);
	if (!source)
		return RequestResult::Error(statusCode, comment);

	OBSDataAutoRelease privateSettings = obs_source_get_private_settings(source);

	GetSourcePrivateSettingsResponse resp{
		.sourceSettings = Utils::Json::ObsDataToRawJson(privateSettings),
	};

	return MakeResponse(resp);
}

// Intentionally undocumented
static RequestResult Handle(Of<SetSourcePrivateSettingsProc>, const Request &request)
{
	RequestStatus::RequestStatus statusCode;
	std::string comment;
	auto req = ParseRequest<SetSourcePrivateSettingsRequest>(request, statusCode, comment);
	if (!req)
		return RequestResult::Error(statusCode, comment);

	OBSSourceAutoRelease source = AcquireSource(*req, statusCode, comment);
	if (!source)
		return RequestResult::Error(statusCode, comment);

	OBSDataAutoRelease privateSettings = obs_source_get_private_settings(source);
	OBSDataAutoRelease newSettings = Utils::Json::RawJsonToObsData(req->sourceSettings);

	// Always overlays to prevent destroying internal source data unintentionally
	obs_data_apply(privateSettings, newSettings);

	return RequestResult::Success();
}

OBS_BIND_CATEGORY(Sources, SourcesRequestProcedures, SourcesPrivateRequestProcedures)
