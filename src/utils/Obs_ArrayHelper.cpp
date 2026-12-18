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

#include <algorithm>
#include <obs-frontend-api.h>

#include <rfl/make_field.hpp>

#include "../protocol/types/Audio.h"
#include "../protocol/types/Filters.h"
#include "../protocol/types/ListProperty.h"
#include "../protocol/types/Outputs.h"
#include "../protocol/types/SceneItems.h"
#include "../protocol/types/Scenes.h"
#include "../protocol/types/Transitions.h"
#include "Json.h"
#include "Obs_ArrayHelper.h"
#include "Obs_ArrayHelper_SceneItems.h"
#include "Obs_ObjectHelper.h"
#include "plugin-macros.generated.h"

static std::vector<std::string> ConvertStringArray(char **array)
{
	std::vector<std::string> ret;
	if (!array)
		return ret;

	size_t index = 0;
	char *value = nullptr;
	do {
		value = array[index];
		if (value)
			ret.push_back(value);
		index++;
	} while (value);

	return ret;
}

std::vector<std::string> Utils::Obs::ArrayHelper::GetSceneCollectionList()
{
	char **sceneCollections = obs_frontend_get_scene_collections();
	auto ret = ConvertStringArray(sceneCollections);
	bfree(sceneCollections);
	return ret;
}

std::vector<std::string> Utils::Obs::ArrayHelper::GetProfileList()
{
	char **profiles = obs_frontend_get_profiles();
	auto ret = ConvertStringArray(profiles);
	bfree(profiles);
	return ret;
}

std::vector<obs_hotkey_t *> Utils::Obs::ArrayHelper::GetHotkeyList()
{
	std::vector<obs_hotkey_t *> ret;

	auto cb = [](void *data, obs_hotkey_id, obs_hotkey_t *hotkey) {
		auto ret = static_cast<std::vector<obs_hotkey_t *> *>(data);

		ret->push_back(hotkey);

		return true;
	};

	obs_enum_hotkeys(cb, &ret);

	return ret;
}

std::vector<std::string> Utils::Obs::ArrayHelper::GetHotkeyNameList()
{
	auto hotkeys = GetHotkeyList();

	std::vector<std::string> ret;
	for (auto hotkey : hotkeys)
		ret.emplace_back(obs_hotkey_get_name(hotkey));

	return ret;
}

std::vector<ObsWebSocket::Protocol::SceneEntry> Utils::Obs::ArrayHelper::GetSceneList()
{
	obs_frontend_source_list sceneList = {};
	obs_frontend_get_scenes(&sceneList);

	std::vector<ObsWebSocket::Protocol::SceneEntry> ret;
	ret.reserve(sceneList.sources.num);
	for (size_t i = 0; i < sceneList.sources.num; i++) {
		obs_source_t *scene = sceneList.sources.array[i];

		ret.push_back(ObsWebSocket::Protocol::SceneEntry{
			.sceneName = obs_source_get_name(scene),
			.sceneUuid = obs_source_get_uuid(scene),
			.sceneIndex = static_cast<int64_t>(sceneList.sources.num - i - 1),
		});
	}

	obs_frontend_source_list_free(&sceneList);

	// Reverse the vector order to match other array returns
	std::reverse(ret.begin(), ret.end());

	return ret;
}

std::vector<ObsWebSocket::Protocol::SceneEntry> Utils::Obs::ArrayHelper::GetCanvasSceneList(obs_canvas_t *canvas)
{
	std::vector<ObsWebSocket::Protocol::SceneEntry> ret;

	auto cb = [](void *param, obs_source_t *scene) {
		auto ret = static_cast<std::vector<ObsWebSocket::Protocol::SceneEntry> *>(param);

		ret->push_back(ObsWebSocket::Protocol::SceneEntry{
			.sceneName = obs_source_get_name(scene),
			.sceneUuid = obs_source_get_uuid(scene),
			.sceneIndex = std::nullopt,
		});

		return true;
	};

	obs_canvas_enum_scenes(canvas, cb, &ret);

	return ret;
}

std::vector<std::string> Utils::Obs::ArrayHelper::GetCanvasGroupList(obs_canvas_t *canvas)
{
	std::vector<std::string> ret;

	auto cb = [](void *priv_data, obs_source_t *scene) {
		auto ret = static_cast<std::vector<std::string> *>(priv_data);

		if (!obs_source_is_group(scene))
			return true;

		ret->emplace_back(obs_source_get_name(scene));

		return true;
	};

	obs_canvas_enum_scenes(canvas, cb, &ret);

	return ret;
}

std::vector<ObsWebSocket::Protocol::SceneItemEntry> Utils::Obs::ArrayHelper::GetSceneItemList(obs_scene_t *scene)
{
	std::vector<ObsWebSocket::Protocol::SceneItemEntry> ret;

	auto cb = [](obs_scene_t *, obs_sceneitem_t *sceneItem, void *param) {
		auto items = static_cast<std::vector<ObsWebSocket::Protocol::SceneItemEntry> *>(param);

		OBSSource itemSource = obs_sceneitem_get_source(sceneItem);
		const enum obs_source_type sourceType = obs_source_get_type(itemSource);

		ObsWebSocket::Protocol::SceneItemEntry entry{
			.sceneItemId = obs_sceneitem_get_id(sceneItem),
			.sceneItemIndex = items->size(),
			.sceneItemEnabled = obs_sceneitem_visible(sceneItem),
			.sceneItemLocked = obs_sceneitem_locked(sceneItem),
			.sceneItemTransform = ObjectHelper::GetSceneItemTransform(sceneItem),
			.sceneItemBlendMode = Utils::Json::ToProtocolBlendingType(obs_sceneitem_get_blending_mode(sceneItem)),
			.sceneItemBlendMethod = Utils::Json::ToProtocolBlendingMethod(obs_sceneitem_get_blending_method(sceneItem)),
			.sourceName = obs_source_get_name(itemSource),
			.sourceUuid = obs_source_get_uuid(itemSource),
			.sourceType = Utils::Json::ToProtocolSourceType(sourceType),
			.inputKind = (sourceType == OBS_SOURCE_TYPE_INPUT)
					     ? std::optional<std::string>(obs_source_get_id(itemSource))
					     : std::nullopt,
			.isGroup = (sourceType == OBS_SOURCE_TYPE_SCENE)
					   ? std::optional<bool>(obs_source_is_group(itemSource))
					   : std::nullopt,
		};

		items->push_back(std::move(entry));

		return true;
	};

	obs_scene_enum_items(scene, cb, &ret);

	return ret;
}

std::vector<ObsWebSocket::Protocol::SceneItemBasic> Utils::Obs::ArrayHelper::GetSceneItemBasicList(obs_scene_t *scene)
{
	std::vector<ObsWebSocket::Protocol::SceneItemBasic> ret;

	auto cb = [](obs_scene_t *, obs_sceneitem_t *sceneItem, void *param) {
		auto items = static_cast<std::vector<ObsWebSocket::Protocol::SceneItemBasic> *>(param);

		items->emplace_back(rfl::make_field<"sceneItemId">(obs_sceneitem_get_id(sceneItem)),
				    rfl::make_field<"sceneItemIndex">(items->size()));

		return true;
	};

	obs_scene_enum_items(scene, cb, &ret);

	return ret;
}

struct EnumInputInfo {
	std::string inputKind; // For searching by input kind
	std::vector<ObsWebSocket::Protocol::InputEntry> inputs;
};

std::vector<ObsWebSocket::Protocol::InputEntry> Utils::Obs::ArrayHelper::GetInputList(std::string inputKind)
{
	EnumInputInfo inputInfo;
	inputInfo.inputKind = std::move(inputKind);

	auto cb = [](void *param, obs_source_t *input) {
		// Sanity check in case the API changes
		if (obs_source_get_type(input) != OBS_SOURCE_TYPE_INPUT)
			return true;

		auto inputInfo = static_cast<EnumInputInfo *>(param);

		std::string inputKind = obs_source_get_id(input);

		if (!inputInfo->inputKind.empty() && inputInfo->inputKind != inputKind)
			return true;

		inputInfo->inputs.push_back(ObsWebSocket::Protocol::InputEntry{
			.inputName = obs_source_get_name(input),
			.inputUuid = obs_source_get_uuid(input),
			.inputKind = std::move(inputKind),
			.unversionedInputKind = obs_source_get_unversioned_id(input),
			.inputKindCaps = obs_source_get_output_flags(input),
		});
		return true;
	};

	// Actually enumerates only public inputs, despite the name
	obs_enum_sources(cb, &inputInfo);

	return inputInfo.inputs;
}

std::vector<std::string> Utils::Obs::ArrayHelper::GetInputKindList(bool unversioned, bool includeDisabled)
{
	std::vector<std::string> ret;

	size_t idx = 0;
	const char *kind;
	const char *unversioned_kind;
	while (obs_enum_input_types2(idx++, &kind, &unversioned_kind)) {
		uint32_t caps = obs_get_source_output_flags(kind);

		if (!includeDisabled && (caps & OBS_SOURCE_CAP_DISABLED) != 0)
			continue;

		if (unversioned)
			ret.push_back(unversioned_kind);
		else
			ret.push_back(kind);
	}

	return ret;
}

std::vector<ObsWebSocket::Protocol::ListPropertyItem> Utils::Obs::ArrayHelper::GetListPropertyItems(obs_property_t *property)
{
	std::vector<ObsWebSocket::Protocol::ListPropertyItem> ret;

	enum obs_combo_format itemFormat = obs_property_list_format(property);
	size_t itemCount = obs_property_list_item_count(property);

	ret.reserve(itemCount);

	for (size_t i = 0; i < itemCount; i++) {
		std::optional<rfl::Generic> val;
		if (itemFormat == OBS_COMBO_FORMAT_INT) {
			val = rfl::Generic(static_cast<int64_t>(obs_property_list_item_int(property, i)));
		} else if (itemFormat == OBS_COMBO_FORMAT_FLOAT) {
			val = rfl::Generic(static_cast<double>(obs_property_list_item_float(property, i)));
		} else if (itemFormat == OBS_COMBO_FORMAT_STRING) {
			const char *s = obs_property_list_item_string(property, i);
			val = rfl::Generic(std::string(s ? s : ""));
		}

		ret.push_back(ObsWebSocket::Protocol::ListPropertyItem{
			.itemName = obs_property_list_item_name(property, i),
			.itemEnabled = !obs_property_list_item_disabled(property, i),
			.itemValue = std::move(val),
		});
	}

	return ret;
}

std::vector<std::string> Utils::Obs::ArrayHelper::GetTransitionKindList()
{
	std::vector<std::string> ret;

	size_t idx = 0;
	const char *kind;
	while (obs_enum_transition_types(idx++, &kind))
		ret.emplace_back(kind);

	return ret;
}

std::vector<ObsWebSocket::Protocol::SceneTransitionEntry> Utils::Obs::ArrayHelper::GetSceneTransitionList()
{
	obs_frontend_source_list transitionList = {};
	obs_frontend_get_transitions(&transitionList);

	std::vector<ObsWebSocket::Protocol::SceneTransitionEntry> ret;
	ret.reserve(transitionList.sources.num);
	for (size_t i = 0; i < transitionList.sources.num; i++) {
		obs_source_t *transition = transitionList.sources.array[i];
		ret.push_back(ObsWebSocket::Protocol::SceneTransitionEntry{
			.transitionName = obs_source_get_name(transition),
			.transitionUuid = obs_source_get_uuid(transition),
			.transitionKind = obs_source_get_id(transition),
			.transitionFixed = obs_transition_fixed(transition),
			.transitionConfigurable = obs_source_configurable(transition),
		});
	}

	obs_frontend_source_list_free(&transitionList);

	return ret;
}

std::vector<std::string> Utils::Obs::ArrayHelper::GetFilterKindList()
{
	std::vector<std::string> ret;

	size_t idx = 0;
	const char *kind;
	while (obs_enum_filter_types(idx++, &kind))
		ret.push_back(kind);

	return ret;
}

std::vector<ObsWebSocket::Protocol::SourceFilterEntry> Utils::Obs::ArrayHelper::GetSourceFilterList(obs_source_t *source)
{
	std::vector<ObsWebSocket::Protocol::SourceFilterEntry> filters;

	auto cb = [](obs_source_t *, obs_source_t *filter, void *param) {
		auto filters = reinterpret_cast<std::vector<ObsWebSocket::Protocol::SourceFilterEntry> *>(param);

		OBSDataAutoRelease filterSettings = obs_source_get_settings(filter);

		filters->push_back(ObsWebSocket::Protocol::SourceFilterEntry{
			.filterEnabled = obs_source_enabled(filter),
			.filterIndex = filters->size(),
			.filterKind = obs_source_get_id(filter),
			.filterName = obs_source_get_name(filter),
			.filterSettings = Utils::Json::ObsDataToRawJson(filterSettings),
		});
	};

	obs_source_enum_filters(source, cb, &filters);

	return filters;
}

std::vector<ObsWebSocket::Protocol::OutputEntry> Utils::Obs::ArrayHelper::GetOutputList()
{
	std::vector<ObsWebSocket::Protocol::OutputEntry> outputs;

	auto cb = [](void *param, obs_output_t *output) {
		auto outputs = reinterpret_cast<std::vector<ObsWebSocket::Protocol::OutputEntry> *>(param);

		auto rawFlags = obs_output_get_flags(output);

		outputs->push_back(ObsWebSocket::Protocol::OutputEntry{
			.outputName = obs_output_get_name(output),
			.outputKind = obs_output_get_id(output),
			.outputWidth = obs_output_get_width(output),
			.outputHeight = obs_output_get_height(output),
			.outputActive = obs_output_active(output),
			.outputFlags =
				ObsWebSocket::Protocol::OutputFlags{
					.audio = !!(rawFlags & OBS_OUTPUT_AUDIO),
					.video = !!(rawFlags & OBS_OUTPUT_VIDEO),
					.encoded = !!(rawFlags & OBS_OUTPUT_ENCODED),
					.multiTrack = !!(rawFlags & OBS_OUTPUT_MULTI_TRACK),
					.service = !!(rawFlags & OBS_OUTPUT_SERVICE),
				},
		});
		return true;
	};

	obs_enum_outputs(cb, &outputs);

	return outputs;
}
