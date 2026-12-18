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

#include <util/config-file.h>

#include "../obs-websocket.h"
#include "../protocol/types/SceneTransform.h"
#include "../protocol/types/Stats.h"
#include "../protocol/types/Video.h"
#include "ObsEnumConvert.h"
#include "Obs_ObjectHelper.h"
#include "Obs_StringHelper.h"
#include "plugin-macros.generated.h"

ObsWebSocket::Protocol::ObsStats Utils::Obs::ObjectHelper::GetStats()
{
	std::string outputPath = Utils::Obs::StringHelper::GetCurrentRecordOutputPath();

	video_t *video = obs_get_video();

	return ObsWebSocket::Protocol::ObsStats{
		.cpuUsage = os_cpu_usage_info_query(GetCpuUsageInfo()),
		.memoryUsage = (double)os_get_proc_resident_size() / (1024.0 * 1024.0),
		.availableDiskSpace = (double)os_get_free_disk_space(outputPath.c_str()) / (1024.0 * 1024.0),
		.activeFps = obs_get_active_fps(),
		.averageFrameRenderTime = (double)obs_get_average_frame_time_ns() / 1000000.0,
		.renderSkippedFrames = obs_get_lagged_frames(),
		.renderTotalFrames = obs_get_total_frames(),
		.outputSkippedFrames = video_output_get_skipped_frames(video),
		.outputTotalFrames = video_output_get_total_frames(video),
	};
}

ObsWebSocket::Protocol::SceneItemTransform Utils::Obs::ObjectHelper::GetSceneItemTransform(obs_sceneitem_t *item)
{
	obs_transform_info osi;
	obs_sceneitem_crop crop;
	obs_sceneitem_get_info2(item, &osi);
	obs_sceneitem_get_crop(item, &crop);

	OBSSource source = obs_sceneitem_get_source(item);
	float sourceWidth = (float)obs_source_get_width(source);
	float sourceHeight = (float)obs_source_get_height(source);

	return ObsWebSocket::Protocol::SceneItemTransform{
		.sourceWidth = sourceWidth,
		.sourceHeight = sourceHeight,
		.positionX = osi.pos.x,
		.positionY = osi.pos.y,
		.rotation = osi.rot,
		.scaleX = osi.scale.x,
		.scaleY = osi.scale.y,
		.width = osi.scale.x * sourceWidth,
		.height = osi.scale.y * sourceHeight,
		.alignment = osi.alignment,
		.boundsType = Utils::Json::ToProtocolBoundsType(osi.bounds_type),
		.boundsAlignment = osi.bounds_alignment,
		.boundsWidth = osi.bounds.x,
		.boundsHeight = osi.bounds.y,
		.cropLeft = (int)crop.left,
		.cropRight = (int)crop.right,
		.cropTop = (int)crop.top,
		.cropBottom = (int)crop.bottom,
		.cropToBounds = osi.crop_to_bounds,
	};
}

ObsWebSocket::Protocol::CanvasVideoSettings Utils::Obs::ObjectHelper::GetCanvasVideoSettings(obs_canvas_t *canvas)
{
	struct obs_video_info ovi;
	if (canvas && obs_canvas_get_video_info(canvas, &ovi)) {
		return ObsWebSocket::Protocol::CanvasVideoSettings{
			.fpsNumerator = ovi.fps_num,
			.fpsDenominator = ovi.fps_den,
			.baseWidth = ovi.base_width,
			.baseHeight = ovi.base_height,
			.outputWidth = ovi.output_width,
			.outputHeight = ovi.output_height,
		};
	}

	return ObsWebSocket::Protocol::CanvasVideoSettings{
		.fpsNumerator = std::nullopt,
		.fpsDenominator = std::nullopt,
		.baseWidth = std::nullopt,
		.baseHeight = std::nullopt,
		.outputWidth = std::nullopt,
		.outputHeight = std::nullopt,
	};
}
