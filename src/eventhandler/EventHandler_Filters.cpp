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

#include "EventHandler.h"
#include "../protocol/events/Filters.h"
#include "../utils/Json.h"
#include "../utils/Obs_ArrayHelper.h"
#include "../utils/Obs_NumberHelper.h"

using namespace ObsWebSocket::Protocol;

void EventHandler::FilterAddMultiHandler(void *param, calldata_t *data)
{
	auto eventHandler = static_cast<EventHandler *>(param);

	obs_source_t *source = GetCalldataPointer<obs_source_t>(data, "source");
	obs_source_t *filter = GetCalldataPointer<obs_source_t>(data, "filter");

	if (!(source && filter))
		return;

	eventHandler->ConnectSourceSignals(filter);

	eventHandler->HandleSourceFilterCreated(source, filter);
}

void EventHandler::FilterRemoveMultiHandler(void *param, calldata_t *data)
{
	auto eventHandler = static_cast<EventHandler *>(param);

	obs_source_t *source = GetCalldataPointer<obs_source_t>(data, "source");
	obs_source_t *filter = GetCalldataPointer<obs_source_t>(data, "filter");

	if (!(source && filter))
		return;

	eventHandler->DisconnectSourceSignals(filter);

	eventHandler->HandleSourceFilterRemoved(source, filter);
}

void EventHandler::HandleSourceFilterListReindexed(void *param, calldata_t *data)
{
	auto eventHandler = static_cast<EventHandler *>(param);

	obs_source_t *source = GetCalldataPointer<obs_source_t>(data, "source");
	if (!source)
		return;

	eventHandler->BroadcastTypedEvent<SourceFilterListReindexedEvent>({
		.sourceName = obs_source_get_name(source),
		.filters = Utils::Obs::ArrayHelper::GetSourceFilterList(source),
	});
}

void EventHandler::HandleSourceFilterCreated(obs_source_t *source, obs_source_t *filter)
{
	std::string filterKind = obs_source_get_id(filter);
	OBSDataAutoRelease filterSettings = obs_source_get_settings(filter);
	OBSDataAutoRelease defaultFilterSettings = obs_get_source_defaults(filterKind.c_str());

	BroadcastTypedEvent<SourceFilterCreatedEvent>({
		.sourceName = obs_source_get_name(source),
		.filterName = obs_source_get_name(filter),
		.filterKind = std::move(filterKind),
		.filterIndex = Utils::Obs::NumberHelper::GetSourceFilterIndex(source, filter),
		.filterSettings = Utils::Json::ObsDataToRawJson(filterSettings),
		.defaultFilterSettings = Utils::Json::ObsDataToRawJson(defaultFilterSettings, true),
	});
}

void EventHandler::HandleSourceFilterRemoved(obs_source_t *source, obs_source_t *filter)
{
	BroadcastTypedEvent<SourceFilterRemovedEvent>({
		.sourceName = obs_source_get_name(source),
		.filterName = obs_source_get_name(filter),
	});
}

void EventHandler::HandleSourceFilterNameChanged(void *param, calldata_t *data)
{
	auto eventHandler = static_cast<EventHandler *>(param);

	obs_source_t *filter = GetCalldataPointer<obs_source_t>(data, "source");
	if (!filter)
		return;

	eventHandler->BroadcastTypedEvent<SourceFilterNameChangedEvent>({
		.sourceName = obs_source_get_name(obs_filter_get_parent(filter)),
		.oldFilterName = calldata_string(data, "prev_name"),
		.filterName = calldata_string(data, "new_name"),
	});
}

void EventHandler::HandleSourceFilterSettingsChanged(obs_source_t *source)
{
	OBSDataAutoRelease filterSettings = obs_source_get_settings(source);

	BroadcastTypedEvent<SourceFilterSettingsChangedEvent>({
		.sourceName = obs_source_get_name(obs_filter_get_parent(source)),
		.filterName = obs_source_get_name(source),
		.filterSettings = Utils::Json::ObsDataToRawJson(filterSettings),
	});
}

void EventHandler::HandleSourceFilterEnableStateChanged(void *param, calldata_t *data)
{
	auto eventHandler = static_cast<EventHandler *>(param);

	obs_source_t *filter = GetCalldataPointer<obs_source_t>(data, "source");
	if (!filter)
		return;

	// Not OBSSourceAutoRelease as get_parent doesn't increment refcount
	obs_source_t *source = obs_filter_get_parent(filter);
	if (!source)
		return;

	bool filterEnabled = calldata_bool(data, "enabled");

	eventHandler->BroadcastTypedEvent<SourceFilterEnableStateChangedEvent>({
		.sourceName = obs_source_get_name(source),
		.filterName = obs_source_get_name(filter),
		.filterEnabled = filterEnabled,
	});
}
