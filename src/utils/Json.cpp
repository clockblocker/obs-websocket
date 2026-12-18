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

#include <filesystem>
#include <fstream>
#include <sstream>
#include <variant>

#include <rfl/json/read.hpp>
#include <rfl/json/write.hpp>

#include "Json.h"
#include "plugin-macros.generated.h"

bool Utils::Json::JsonArrayIsValidObsArray(const rfl::Generic::Array &arr)
{
	for (const auto &it : arr) {
		if (!std::holds_alternative<rfl::Generic::Object>(it.get()))
			return false;
	}
	return true;
}

static void obs_data_set_generic_object_item(obs_data_t *d, const rfl::Generic::Object &obj);

static void obs_data_set_generic_object(obs_data_t *d, const char *key, const rfl::Generic::Object &obj)
{
	obs_data_t *subObj = obs_data_create();
	obs_data_set_generic_object_item(subObj, obj);
	obs_data_set_obj(d, key, subObj);
	obs_data_release(subObj);
}

static void obs_data_set_generic_array(obs_data_t *d, const char *key, const rfl::Generic::Array &arr)
{
	obs_data_array_t *array = obs_data_array_create();

	for (const auto &value : arr) {
		const auto *subObj = std::get_if<rfl::Generic::Object>(&value.get());
		if (!subObj)
			continue;

		obs_data_t *item = obs_data_create();
		obs_data_set_generic_object_item(item, *subObj);
		obs_data_array_push_back(array, item);
		obs_data_release(item);
	}

	obs_data_set_array(d, key, array);
	obs_data_array_release(array);
}

static void obs_data_set_generic_object_item(obs_data_t *d, const rfl::Generic::Object &obj)
{
	for (const auto &[key, value] : obj) {
		std::visit(
			[&](const auto &v) {
				using T = std::decay_t<decltype(v)>;
				if constexpr (std::is_same_v<T, rfl::Generic::Object>) {
					obs_data_set_generic_object(d, key.c_str(), v);
				} else if constexpr (std::is_same_v<T, rfl::Generic::Array>) {
					obs_data_set_generic_array(d, key.c_str(), v);
				} else if constexpr (std::is_same_v<T, std::string>) {
					obs_data_set_string(d, key.c_str(), v.c_str());
				} else if constexpr (std::is_same_v<T, int64_t>) {
					obs_data_set_int(d, key.c_str(), v);
				} else if constexpr (std::is_same_v<T, double>) {
					obs_data_set_double(d, key.c_str(), v);
				} else if constexpr (std::is_same_v<T, bool>) {
					obs_data_set_bool(d, key.c_str(), v);
				} else if constexpr (std::is_same_v<T, std::nullopt_t>) {
					obs_data_set_obj(d, key.c_str(), nullptr);
				}
			},
			value.get());
	}
}

obs_data_t *Utils::Json::GenericObjectToObsData(const rfl::Generic::Object &obj)
{
	obs_data_t *data = obs_data_create();
	obs_data_set_generic_object_item(data, obj);
	return data;
}

obs_data_t *Utils::Json::RawJsonToObsData(std::string_view rawJson)
{
	auto parsed = rfl::json::read<rfl::Generic>(rawJson);
	if (!parsed)
		return nullptr;
	const auto *obj = std::get_if<rfl::Generic::Object>(&parsed->get());
	if (!obj)
		return nullptr;
	return GenericObjectToObsData(*obj);
}

static void set_generic_string(rfl::Generic::Object &obj, const char *name, obs_data_item_t *item)
{
	const char *val = obs_data_item_get_string(item);
	obj[name] = std::string(val ? val : "");
}

static void set_generic_number(rfl::Generic::Object &obj, const char *name, obs_data_item_t *item)
{
	enum obs_data_number_type type = obs_data_item_numtype(item);

	if (type == OBS_DATA_NUM_INT) {
		int64_t val = obs_data_item_get_int(item);
		obj[name] = val;
	} else {
		double val = obs_data_item_get_double(item);
		obj[name] = val;
	}
}

static void set_generic_bool(rfl::Generic::Object &obj, const char *name, obs_data_item_t *item)
{
	bool val = obs_data_item_get_bool(item);
	obj[name] = val;
}

static void set_generic_object(rfl::Generic::Object &obj, const char *name, obs_data_item_t *item, bool includeDefault)
{
	obs_data_t *sub = obs_data_item_get_obj(item);
	obj[name] = Utils::Json::ObsDataToGenericObject(sub, includeDefault);
	obs_data_release(sub);
}

static void set_generic_array(rfl::Generic::Object &obj, const char *name, obs_data_item_t *item, bool includeDefault)
{
	rfl::Generic::Array arr;
	obs_data_array_t *array = obs_data_item_get_array(item);
	size_t count = obs_data_array_count(array);
	arr.reserve(count);

	for (size_t idx = 0; idx < count; idx++) {
		obs_data_t *subItem = obs_data_array_item(array, idx);
		arr.emplace_back(Utils::Json::ObsDataToGenericObject(subItem, includeDefault));
		obs_data_release(subItem);
	}

	obs_data_array_release(array);
	obj[name] = std::move(arr);
}

rfl::Generic::Object Utils::Json::ObsDataToGenericObject(obs_data_t *d, bool includeDefault)
{
	rfl::Generic::Object obj;
	if (!d)
		return obj;

	for (obs_data_item_t *item = obs_data_first(d); item; obs_data_item_next(&item)) {
		enum obs_data_type type = obs_data_item_gettype(item);
		const char *name = obs_data_item_get_name(item);

		if (!obs_data_item_has_user_value(item) && !includeDefault)
			continue;

		switch (type) {
		case OBS_DATA_STRING:
			set_generic_string(obj, name, item);
			break;
		case OBS_DATA_NUMBER:
			set_generic_number(obj, name, item);
			break;
		case OBS_DATA_BOOLEAN:
			set_generic_bool(obj, name, item);
			break;
		case OBS_DATA_OBJECT:
			set_generic_object(obj, name, item, includeDefault);
			break;
		case OBS_DATA_ARRAY:
			set_generic_array(obj, name, item, includeDefault);
			break;
		default:
			break;
		}
	}

	return obj;
}

ObsWebSocket::Protocol::RawJsonObject Utils::Json::ObsDataToRawJson(obs_data_t *d, bool includeDefault)
{
	if (!d)
		return ObsWebSocket::Protocol::MakeEmptyRawJsonObject();
	const auto obj = ObsDataToGenericObject(d, includeDefault);
	return ObsWebSocket::Protocol::MakeRawJsonObjectFromTrusted(rfl::json::write(rfl::Generic(obj)));
}

bool Utils::Json::GetJsonFileContent(const std::string &fileName, rfl::Generic::Object &content)
{
	std::ifstream f(std::filesystem::u8path(fileName));
	if (!f.is_open())
		return false;

	std::ostringstream buffer;
	buffer << f.rdbuf();

	auto parsed = rfl::json::read<rfl::Generic>(buffer.str());
	if (!parsed) {
		blog(LOG_WARNING, "[Utils::Json::GetJsonFileContent] Failed to decode content of JSON file `%s`. Error: %s",
		     fileName.c_str(), parsed.error().what().c_str());
		return false;
	}

	auto *obj = std::get_if<rfl::Generic::Object>(&parsed->get());
	if (!obj) {
		blog(LOG_WARNING, "[Utils::Json::GetJsonFileContent] Root of JSON file `%s` is not an object.", fileName.c_str());
		return false;
	}

	content = std::move(*obj);
	return true;
}

static bool OpenJsonOutputFile(const std::string &fileName, bool makeDirs, std::ofstream &f)
{
	auto jsonFilePath = std::filesystem::u8path(fileName);

	if (makeDirs) {
		auto p = jsonFilePath.parent_path();
		std::error_code ec;
		if (!p.empty() && !std::filesystem::exists(p, ec))
			std::filesystem::create_directories(p, ec);
		if (ec) {
			blog(LOG_ERROR, "[Utils::Json::SetJsonFileContent] Failed to create path directories: %s",
			     ec.message().c_str());
			return false;
		}
	}

	f.open(jsonFilePath);
	if (!f.is_open()) {
		blog(LOG_ERROR, "[Utils::Json::SetJsonFileContent] Failed to open file `%s` for writing", fileName.c_str());
		return false;
	}

	return true;
}

bool Utils::Json::SetJsonFileContent(const std::string &fileName, const rfl::Generic::Object &content, bool makeDirs)
{
	std::ofstream f;
	if (!OpenJsonOutputFile(fileName, makeDirs, f))
		return false;

	f << rfl::json::write(rfl::Generic(content), rfl::json::pretty_two_spaces);
	f.close();
	return static_cast<bool>(f);
}

bool Utils::Json::GetJsonFileContent(const std::string &fileName, std::map<std::string, rfl::json::Raw> &content,
				     bool *fileMissing)
{
	if (fileMissing)
		*fileMissing = false;

	const auto jsonFilePath = std::filesystem::u8path(fileName);
	std::error_code ec;
	const bool exists = std::filesystem::exists(jsonFilePath, ec);
	if (ec) {
		blog(LOG_WARNING, "[Utils::Json::GetJsonFileContent] Failed to inspect JSON file `%s`: %s", fileName.c_str(),
		     ec.message().c_str());
		return false;
	}
	if (!exists) {
		if (fileMissing)
			*fileMissing = true;
		return false;
	}

	std::ifstream f(jsonFilePath);
	if (!f.is_open()) {
		blog(LOG_WARNING, "[Utils::Json::GetJsonFileContent] Failed to open JSON file `%s` for reading.",
		     fileName.c_str());
		return false;
	}

	std::ostringstream buffer;
	buffer << f.rdbuf();
	if (f.bad()) {
		blog(LOG_WARNING, "[Utils::Json::GetJsonFileContent] Failed to read JSON file `%s`.", fileName.c_str());
		return false;
	}

	auto parsed = rfl::json::read<std::map<std::string, rfl::json::Raw>>(buffer.str());
	if (!parsed) {
		blog(LOG_WARNING, "[Utils::Json::GetJsonFileContent] Failed to decode content of JSON file `%s`. Error: %s",
		     fileName.c_str(), parsed.error().what().c_str());
		return false;
	}

	content = std::move(*parsed);
	return true;
}

bool Utils::Json::SetJsonFileContent(const std::string &fileName, const std::map<std::string, rfl::json::Raw> &content,
				     bool makeDirs)
{
	std::ofstream f;
	if (!OpenJsonOutputFile(fileName, makeDirs, f))
		return false;

	f << rfl::json::write(content);
	f.close();
	return static_cast<bool>(f);
}
