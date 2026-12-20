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

#include "RequestHandler.h"
#include "rpc/Binding.h"
#include "../protocol/procedures/Filters.h"
#include "../utils/Json.h"
#include "../utils/Obs_ActionHelper.h"
#include "../utils/Obs_ArrayHelper.h"
#include "../utils/Obs_NumberHelper.h"

using namespace ObsWebSocket::Protocol;
using namespace ObsWebSocket::Rpc;

static GetSourceFilterKindListResponse Handle(Of<GetSourceFilterKindListProc>)
{
	return GetSourceFilterKindListResponse{
		.sourceFilterKinds = Utils::Obs::ArrayHelper::GetFilterKindList(),
	};
}

static RpcResult<GetSourceFilterListResponse> Handle(Of<GetSourceFilterListProc>, const GetSourceFilterListRequest &req)
{
	auto source = TryAcquireSource(req);
	if (!source)
		return std::move(source).error();

	return GetSourceFilterListResponse{
		.filters = Utils::Obs::ArrayHelper::GetSourceFilterList(*source),
	};
}

static RpcResult<GetSourceFilterDefaultSettingsResponse> Handle(Of<GetSourceFilterDefaultSettingsProc>,
								const GetSourceFilterDefaultSettingsRequest &req)
{
	const std::string &filterKind = req.filterKind.value();
	auto kinds = Utils::Obs::ArrayHelper::GetFilterKindList();
	if (std::find(kinds.begin(), kinds.end(), filterKind) == kinds.end())
		return RpcError{RequestStatus::InvalidFilterKind};

	OBSDataAutoRelease defaultSettings = obs_get_source_defaults(filterKind.c_str());
	if (!defaultSettings)
		return RpcError{RequestStatus::InvalidFilterKind};

	return GetSourceFilterDefaultSettingsResponse{
		.defaultFilterSettings = Utils::Json::ObsDataToRawJson(defaultSettings, true),
	};
}

static RpcResult<EmptyPayload> Handle(Of<CreateSourceFilterProc>, const CreateSourceFilterRequest &req)
{
	auto source = TryAcquireSource(req);
	if (!source)
		return std::move(source).error();

	const std::string &filterName = req.filterName.value();
	OBSSourceAutoRelease existingFilter = obs_source_get_filter_by_name(*source, filterName.c_str());
	if (existingFilter)
		return RpcError{RequestStatus::ResourceAlreadyExists, "A filter already exists by that name."};

	const std::string &filterKind = req.filterKind.value();
	auto kinds = Utils::Obs::ArrayHelper::GetFilterKindList();
	if (std::find(kinds.begin(), kinds.end(), filterKind) == kinds.end())
		return RpcError{
			RequestStatus::InvalidFilterKind,
			"Your specified filter kind is not supported by OBS. Check that any necessary plugins are loaded."};

	OBSDataAutoRelease filterSettings =
		req.filterSettings.has_value() ? Utils::Json::RawJsonToObsData(*req.filterSettings) : nullptr;

	OBSSourceAutoRelease filter = Utils::Obs::ActionHelper::CreateSourceFilter(*source, filterName, filterKind, filterSettings);
	if (!filter)
		return RpcError{RequestStatus::ResourceCreationFailed, "Creation of the filter failed."};

	return {};
}

static RpcResult<EmptyPayload> Handle(Of<RemoveSourceFilterProc>, const RemoveSourceFilterRequest &req)
{
	auto pair = TryAcquireFilter(req);
	if (!pair)
		return std::move(pair).error();

	obs_source_filter_remove(pair->source, pair->filter);

	return {};
}

static RpcResult<EmptyPayload> Handle(Of<SetSourceFilterNameProc>, const SetSourceFilterNameRequest &req)
{
	auto pair = TryAcquireFilter(req);
	if (!pair)
		return std::move(pair).error();

	const std::string &newFilterName = req.newFilterName.value();

	OBSSourceAutoRelease existingFilter = obs_source_get_filter_by_name(pair->source, newFilterName.c_str());
	if (existingFilter)
		return RpcError{RequestStatus::ResourceAlreadyExists, "A filter already exists by that new name."};

	obs_source_set_name(pair->filter, newFilterName.c_str());

	return {};
}

static RpcResult<GetSourceFilterResponse> Handle(Of<GetSourceFilterProc>, const GetSourceFilterRequest &req)
{
	auto pair = TryAcquireFilter(req);
	if (!pair)
		return std::move(pair).error();

	OBSDataAutoRelease filterSettings = obs_source_get_settings(pair->filter);

	SourceFilterEntry entry{
		.filterEnabled = obs_source_enabled(pair->filter),
		.filterIndex = Utils::Obs::NumberHelper::GetSourceFilterIndex(pair->source, pair->filter),
		.filterKind = obs_source_get_id(pair->filter),
		.filterName = obs_source_get_name(pair->filter),
		.filterSettings = Utils::Json::ObsDataToRawJson(filterSettings),
	};

	return rfl::omit<"filterName">(std::move(entry));
}

static RpcResult<EmptyPayload> Handle(Of<SetSourceFilterIndexProc>, const SetSourceFilterIndexRequest &req)
{
	auto pair = TryAcquireFilter(req);
	if (!pair)
		return std::move(pair).error();

	Utils::Obs::ActionHelper::SetSourceFilterIndex(pair->source, pair->filter, static_cast<size_t>(req.filterIndex.value()));

	return {};
}

static RpcResult<EmptyPayload> Handle(Of<SetSourceFilterSettingsProc>, const SetSourceFilterSettingsRequest &req)
{
	auto pair = TryAcquireFilter(req);
	if (!pair)
		return std::move(pair).error();

	OBSDataAutoRelease newSettings = Utils::Json::RawJsonToObsData(req.filterSettings);
	if (!newSettings)
		return RpcError{RequestStatus::RequestProcessingFailed,
				"An internal data conversion operation failed. Please report this!"};

	if (req.overlay.value_or(true))
		obs_source_update(pair->filter, newSettings);
	else
		obs_source_reset_settings(pair->filter, newSettings);

	obs_source_update_properties(pair->filter);

	return {};
}

static RpcResult<EmptyPayload> Handle(Of<SetSourceFilterEnabledProc>, const SetSourceFilterEnabledRequest &req)
{
	auto pair = TryAcquireFilter(req);
	if (!pair)
		return std::move(pair).error();

	obs_source_set_enabled(pair->filter, req.filterEnabled);

	return {};
}

OBS_BIND_CATEGORY(Filters, FiltersRequestProcedures)
