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

#include <string>
#include <string_view>

#include <obs.hpp>
#include <rfl/Generic.hpp>

#include "../protocol/CommonTypes.h"
#include "../protocol/Enums.h"

namespace Utils {
	namespace Json {
		// Conversion helpers between libobs C enums and OBS-independent protocol enums
		inline ObsWebSocket::Protocol::ObsSourceType ToProtocolSourceType(enum obs_source_type t) noexcept
		{
			switch (t) {
			case OBS_SOURCE_TYPE_INPUT:
				return ObsWebSocket::Protocol::ObsSourceType::OBS_SOURCE_TYPE_INPUT;
			case OBS_SOURCE_TYPE_FILTER:
				return ObsWebSocket::Protocol::ObsSourceType::OBS_SOURCE_TYPE_FILTER;
			case OBS_SOURCE_TYPE_TRANSITION:
				return ObsWebSocket::Protocol::ObsSourceType::OBS_SOURCE_TYPE_TRANSITION;
			case OBS_SOURCE_TYPE_SCENE:
				return ObsWebSocket::Protocol::ObsSourceType::OBS_SOURCE_TYPE_SCENE;
			default:
				return ObsWebSocket::Protocol::ObsSourceType::OBS_SOURCE_TYPE_INPUT;
			}
		}

		inline ObsWebSocket::Protocol::ObsMonitoringType ToProtocolMonitoringType(enum obs_monitoring_type t) noexcept
		{
			switch (t) {
			case OBS_MONITORING_TYPE_MONITOR_ONLY:
				return ObsWebSocket::Protocol::ObsMonitoringType::OBS_MONITORING_TYPE_MONITOR_ONLY;
			case OBS_MONITORING_TYPE_MONITOR_AND_OUTPUT:
				return ObsWebSocket::Protocol::ObsMonitoringType::OBS_MONITORING_TYPE_MONITOR_AND_OUTPUT;
			default:
				return ObsWebSocket::Protocol::ObsMonitoringType::OBS_MONITORING_TYPE_NONE;
			}
		}

		inline enum obs_monitoring_type FromProtocolMonitoringType(ObsWebSocket::Protocol::ObsMonitoringType t) noexcept
		{
			switch (t) {
			case ObsWebSocket::Protocol::ObsMonitoringType::OBS_MONITORING_TYPE_MONITOR_ONLY:
				return OBS_MONITORING_TYPE_MONITOR_ONLY;
			case ObsWebSocket::Protocol::ObsMonitoringType::OBS_MONITORING_TYPE_MONITOR_AND_OUTPUT:
				return OBS_MONITORING_TYPE_MONITOR_AND_OUTPUT;
			default:
				return OBS_MONITORING_TYPE_NONE;
			}
		}

		inline ObsWebSocket::Protocol::ObsMediaState ToProtocolMediaState(enum obs_media_state s) noexcept
		{
			switch (s) {
			case OBS_MEDIA_STATE_PLAYING:
				return ObsWebSocket::Protocol::ObsMediaState::OBS_MEDIA_STATE_PLAYING;
			case OBS_MEDIA_STATE_OPENING:
				return ObsWebSocket::Protocol::ObsMediaState::OBS_MEDIA_STATE_OPENING;
			case OBS_MEDIA_STATE_BUFFERING:
				return ObsWebSocket::Protocol::ObsMediaState::OBS_MEDIA_STATE_BUFFERING;
			case OBS_MEDIA_STATE_PAUSED:
				return ObsWebSocket::Protocol::ObsMediaState::OBS_MEDIA_STATE_PAUSED;
			case OBS_MEDIA_STATE_STOPPED:
				return ObsWebSocket::Protocol::ObsMediaState::OBS_MEDIA_STATE_STOPPED;
			case OBS_MEDIA_STATE_ENDED:
				return ObsWebSocket::Protocol::ObsMediaState::OBS_MEDIA_STATE_ENDED;
			case OBS_MEDIA_STATE_ERROR:
				return ObsWebSocket::Protocol::ObsMediaState::OBS_MEDIA_STATE_ERROR;
			default:
				return ObsWebSocket::Protocol::ObsMediaState::OBS_MEDIA_STATE_NONE;
			}
		}

		inline ObsWebSocket::Protocol::ObsBoundsType ToProtocolBoundsType(enum obs_bounds_type t) noexcept
		{
			switch (t) {
			case OBS_BOUNDS_STRETCH:
				return ObsWebSocket::Protocol::ObsBoundsType::OBS_BOUNDS_STRETCH;
			case OBS_BOUNDS_SCALE_INNER:
				return ObsWebSocket::Protocol::ObsBoundsType::OBS_BOUNDS_SCALE_INNER;
			case OBS_BOUNDS_SCALE_OUTER:
				return ObsWebSocket::Protocol::ObsBoundsType::OBS_BOUNDS_SCALE_OUTER;
			case OBS_BOUNDS_SCALE_TO_WIDTH:
				return ObsWebSocket::Protocol::ObsBoundsType::OBS_BOUNDS_SCALE_TO_WIDTH;
			case OBS_BOUNDS_SCALE_TO_HEIGHT:
				return ObsWebSocket::Protocol::ObsBoundsType::OBS_BOUNDS_SCALE_TO_HEIGHT;
			case OBS_BOUNDS_MAX_ONLY:
				return ObsWebSocket::Protocol::ObsBoundsType::OBS_BOUNDS_MAX_ONLY;
			default:
				return ObsWebSocket::Protocol::ObsBoundsType::OBS_BOUNDS_NONE;
			}
		}

		inline enum obs_bounds_type FromProtocolBoundsType(ObsWebSocket::Protocol::ObsBoundsType t) noexcept
		{
			switch (t) {
			case ObsWebSocket::Protocol::ObsBoundsType::OBS_BOUNDS_STRETCH:
				return OBS_BOUNDS_STRETCH;
			case ObsWebSocket::Protocol::ObsBoundsType::OBS_BOUNDS_SCALE_INNER:
				return OBS_BOUNDS_SCALE_INNER;
			case ObsWebSocket::Protocol::ObsBoundsType::OBS_BOUNDS_SCALE_OUTER:
				return OBS_BOUNDS_SCALE_OUTER;
			case ObsWebSocket::Protocol::ObsBoundsType::OBS_BOUNDS_SCALE_TO_WIDTH:
				return OBS_BOUNDS_SCALE_TO_WIDTH;
			case ObsWebSocket::Protocol::ObsBoundsType::OBS_BOUNDS_SCALE_TO_HEIGHT:
				return OBS_BOUNDS_SCALE_TO_HEIGHT;
			case ObsWebSocket::Protocol::ObsBoundsType::OBS_BOUNDS_MAX_ONLY:
				return OBS_BOUNDS_MAX_ONLY;
			default:
				return OBS_BOUNDS_NONE;
			}
		}

		inline ObsWebSocket::Protocol::ObsBlendingType ToProtocolBlendingType(enum obs_blending_type t) noexcept
		{
			switch (t) {
			case OBS_BLEND_ADDITIVE:
				return ObsWebSocket::Protocol::ObsBlendingType::OBS_BLEND_ADDITIVE;
			case OBS_BLEND_SUBTRACT:
				return ObsWebSocket::Protocol::ObsBlendingType::OBS_BLEND_SUBTRACT;
			case OBS_BLEND_SCREEN:
				return ObsWebSocket::Protocol::ObsBlendingType::OBS_BLEND_SCREEN;
			case OBS_BLEND_MULTIPLY:
				return ObsWebSocket::Protocol::ObsBlendingType::OBS_BLEND_MULTIPLY;
			case OBS_BLEND_LIGHTEN:
				return ObsWebSocket::Protocol::ObsBlendingType::OBS_BLEND_LIGHTEN;
			case OBS_BLEND_DARKEN:
				return ObsWebSocket::Protocol::ObsBlendingType::OBS_BLEND_DARKEN;
			default:
				return ObsWebSocket::Protocol::ObsBlendingType::OBS_BLEND_NORMAL;
			}
		}

		inline enum obs_blending_type FromProtocolBlendingType(ObsWebSocket::Protocol::ObsBlendingType t) noexcept
		{
			switch (t) {
			case ObsWebSocket::Protocol::ObsBlendingType::OBS_BLEND_ADDITIVE:
				return OBS_BLEND_ADDITIVE;
			case ObsWebSocket::Protocol::ObsBlendingType::OBS_BLEND_SUBTRACT:
				return OBS_BLEND_SUBTRACT;
			case ObsWebSocket::Protocol::ObsBlendingType::OBS_BLEND_SCREEN:
				return OBS_BLEND_SCREEN;
			case ObsWebSocket::Protocol::ObsBlendingType::OBS_BLEND_MULTIPLY:
				return OBS_BLEND_MULTIPLY;
			case ObsWebSocket::Protocol::ObsBlendingType::OBS_BLEND_LIGHTEN:
				return OBS_BLEND_LIGHTEN;
			case ObsWebSocket::Protocol::ObsBlendingType::OBS_BLEND_DARKEN:
				return OBS_BLEND_DARKEN;
			default:
				return OBS_BLEND_NORMAL;
			}
		}

		inline ObsWebSocket::Protocol::ObsBlendingMethod ToProtocolBlendingMethod(enum obs_blending_method m) noexcept
		{
			switch (m) {
			case OBS_BLEND_METHOD_SRGB_OFF:
				return ObsWebSocket::Protocol::ObsBlendingMethod::OBS_BLEND_METHOD_SRGB_OFF;
			default:
				return ObsWebSocket::Protocol::ObsBlendingMethod::OBS_BLEND_METHOD_DEFAULT;
			}
		}

		inline enum obs_blending_method FromProtocolBlendingMethod(ObsWebSocket::Protocol::ObsBlendingMethod m) noexcept
		{
			switch (m) {
			case ObsWebSocket::Protocol::ObsBlendingMethod::OBS_BLEND_METHOD_SRGB_OFF:
				return OBS_BLEND_METHOD_SRGB_OFF;
			default:
				return OBS_BLEND_METHOD_DEFAULT;
			}
		}

		inline ObsWebSocket::Protocol::ObsDeinterlaceMode ToProtocolDeinterlaceMode(enum obs_deinterlace_mode m) noexcept
		{
			switch (m) {
			case OBS_DEINTERLACE_MODE_DISCARD:
				return ObsWebSocket::Protocol::ObsDeinterlaceMode::OBS_DEINTERLACE_MODE_DISCARD;
			case OBS_DEINTERLACE_MODE_RETRO:
				return ObsWebSocket::Protocol::ObsDeinterlaceMode::OBS_DEINTERLACE_MODE_RETRO;
			case OBS_DEINTERLACE_MODE_BLEND:
				return ObsWebSocket::Protocol::ObsDeinterlaceMode::OBS_DEINTERLACE_MODE_BLEND;
			case OBS_DEINTERLACE_MODE_BLEND_2X:
				return ObsWebSocket::Protocol::ObsDeinterlaceMode::OBS_DEINTERLACE_MODE_BLEND_2X;
			case OBS_DEINTERLACE_MODE_LINEAR:
				return ObsWebSocket::Protocol::ObsDeinterlaceMode::OBS_DEINTERLACE_MODE_LINEAR;
			case OBS_DEINTERLACE_MODE_LINEAR_2X:
				return ObsWebSocket::Protocol::ObsDeinterlaceMode::OBS_DEINTERLACE_MODE_LINEAR_2X;
			case OBS_DEINTERLACE_MODE_YADIF:
				return ObsWebSocket::Protocol::ObsDeinterlaceMode::OBS_DEINTERLACE_MODE_YADIF;
			case OBS_DEINTERLACE_MODE_YADIF_2X:
				return ObsWebSocket::Protocol::ObsDeinterlaceMode::OBS_DEINTERLACE_MODE_YADIF_2X;
			default:
				return ObsWebSocket::Protocol::ObsDeinterlaceMode::OBS_DEINTERLACE_MODE_DISABLE;
			}
		}

		inline enum obs_deinterlace_mode FromProtocolDeinterlaceMode(ObsWebSocket::Protocol::ObsDeinterlaceMode m) noexcept
		{
			switch (m) {
			case ObsWebSocket::Protocol::ObsDeinterlaceMode::OBS_DEINTERLACE_MODE_DISCARD:
				return OBS_DEINTERLACE_MODE_DISCARD;
			case ObsWebSocket::Protocol::ObsDeinterlaceMode::OBS_DEINTERLACE_MODE_RETRO:
				return OBS_DEINTERLACE_MODE_RETRO;
			case ObsWebSocket::Protocol::ObsDeinterlaceMode::OBS_DEINTERLACE_MODE_BLEND:
				return OBS_DEINTERLACE_MODE_BLEND;
			case ObsWebSocket::Protocol::ObsDeinterlaceMode::OBS_DEINTERLACE_MODE_BLEND_2X:
				return OBS_DEINTERLACE_MODE_BLEND_2X;
			case ObsWebSocket::Protocol::ObsDeinterlaceMode::OBS_DEINTERLACE_MODE_LINEAR:
				return OBS_DEINTERLACE_MODE_LINEAR;
			case ObsWebSocket::Protocol::ObsDeinterlaceMode::OBS_DEINTERLACE_MODE_LINEAR_2X:
				return OBS_DEINTERLACE_MODE_LINEAR_2X;
			case ObsWebSocket::Protocol::ObsDeinterlaceMode::OBS_DEINTERLACE_MODE_YADIF:
				return OBS_DEINTERLACE_MODE_YADIF;
			case ObsWebSocket::Protocol::ObsDeinterlaceMode::OBS_DEINTERLACE_MODE_YADIF_2X:
				return OBS_DEINTERLACE_MODE_YADIF_2X;
			default:
				return OBS_DEINTERLACE_MODE_DISABLE;
			}
		}

		inline ObsWebSocket::Protocol::ObsDeinterlaceFieldOrder
		ToProtocolDeinterlaceFieldOrder(enum obs_deinterlace_field_order o) noexcept
		{
			switch (o) {
			case OBS_DEINTERLACE_FIELD_ORDER_BOTTOM:
				return ObsWebSocket::Protocol::ObsDeinterlaceFieldOrder::OBS_DEINTERLACE_FIELD_ORDER_BOTTOM;
			default:
				return ObsWebSocket::Protocol::ObsDeinterlaceFieldOrder::OBS_DEINTERLACE_FIELD_ORDER_TOP;
			}
		}

		inline enum obs_deinterlace_field_order
		FromProtocolDeinterlaceFieldOrder(ObsWebSocket::Protocol::ObsDeinterlaceFieldOrder o) noexcept
		{
			switch (o) {
			case ObsWebSocket::Protocol::ObsDeinterlaceFieldOrder::OBS_DEINTERLACE_FIELD_ORDER_BOTTOM:
				return OBS_DEINTERLACE_FIELD_ORDER_BOTTOM;
			default:
				return OBS_DEINTERLACE_FIELD_ORDER_TOP;
			}
		}

		// Dynamic obs_data_t <-> reflect-cpp JSON adapters (for arbitrary plugin settings & vendor data)
		bool JsonArrayIsValidObsArray(const rfl::Generic::Array &arr);
		obs_data_t *GenericObjectToObsData(const rfl::Generic::Object &obj);
		obs_data_t *RawJsonToObsData(std::string_view rawJson);
		inline obs_data_t *RawJsonToObsData(const ObsWebSocket::Protocol::RawJsonObject &obj)
		{
			return RawJsonToObsData(obj.value().str());
		}
		inline obs_data_t *RawJsonToObsData(const ObsWebSocket::Protocol::NonEmptyRawJsonObject &obj)
		{
			return RawJsonToObsData(obj.value().str());
		}

		rfl::Generic::Object ObsDataToGenericObject(obs_data_t *d, bool includeDefault = false);
		ObsWebSocket::Protocol::RawJsonObject ObsDataToRawJson(obs_data_t *d, bool includeDefault = false);

		// Config / persistent data JSON file I/O
		bool GetJsonFileContent(const std::string &fileName, rfl::Generic::Object &content);
		bool SetJsonFileContent(const std::string &fileName, const rfl::Generic::Object &content, bool makeDirs = true);
	}
}
