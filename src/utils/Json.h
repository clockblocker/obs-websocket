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

#include <map>
#include <string>
#include <string_view>

#include <obs.hpp>
#include <rfl/Generic.hpp>

#include "../protocol/types/DynamicObject.h"
#include "ObsEnumConvert.h"

namespace Utils {
	namespace Json {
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
		bool GetJsonFileContent(const std::string &fileName, std::map<std::string, rfl::json::Raw> &content,
					bool *fileMissing = nullptr);
		bool SetJsonFileContent(const std::string &fileName, const std::map<std::string, rfl::json::Raw> &content,
					bool makeDirs = true);
	}
}
