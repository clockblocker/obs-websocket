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
#include "rpc/TypedRequest.h"
#include "../protocol/procedures/Filters.h"
#include "../utils/Json.h"
#include "../utils/Obs_ActionHelper.h"
#include "../utils/Obs_ArrayHelper.h"
#include "../utils/Obs_NumberHelper.h"

using namespace ObsWebSocket::Protocol;
using namespace ObsWebSocket::Rpc;

static RequestResult Handle(Of<GetSourceFilterKindListProc>, const Request &)
{
	GetSourceFilterKindListResponse resp{
		.sourceFilterKinds = Utils::Obs::ArrayHelper::GetFilterKindList(),
	};
	return MakeResponse(resp);
}

static RequestResult Handle(Of<GetSourceFilterListProc>, const Request &request)
{
	RequestStatus::RequestStatus statusCode;
	std::string comment;
	auto req = ParseRequest<GetSourceFilterListRequest>(request, statusCode, comment);
	if (!req)
		return RequestResult::Error(statusCode, comment);

	OBSSourceAutoRelease source = AcquireSource(*req, statusCode, comment);
	if (!source)
		return RequestResult::Error(statusCode, comment);

	GetSourceFilterListResponse resp{
		.filters = Utils::Obs::ArrayHelper::GetSourceFilterList(source),
	};
	return MakeResponse(resp);
}

static RequestResult Handle(Of<GetSourceFilterDefaultSettingsProc>, const Request &request)
{
	RequestStatus::RequestStatus statusCode;
	std::string comment;
	auto req = ParseRequest<GetSourceFilterDefaultSettingsRequest>(request, statusCode, comment);
	if (!req)
		return RequestResult::Error(statusCode, comment);

	const std::string &filterKind = req->filterKind.value();
	auto kinds = Utils::Obs::ArrayHelper::GetFilterKindList();
	if (std::find(kinds.begin(), kinds.end(), filterKind) == kinds.end())
		return RequestResult::Error(RequestStatus::InvalidFilterKind);

	OBSDataAutoRelease defaultSettings = obs_get_source_defaults(filterKind.c_str());
	if (!defaultSettings)
		return RequestResult::Error(RequestStatus::InvalidFilterKind);

	GetSourceFilterDefaultSettingsResponse resp{
		.defaultFilterSettings = Utils::Json::ObsDataToRawJson(defaultSettings, true),
	};
	return MakeResponse(resp);
}

static RequestResult Handle(Of<CreateSourceFilterProc>, const Request &request)
{
	RequestStatus::RequestStatus statusCode;
	std::string comment;
	auto req = ParseRequest<CreateSourceFilterRequest>(request, statusCode, comment);
	if (!req)
		return RequestResult::Error(statusCode, comment);

	OBSSourceAutoRelease source = AcquireSource(*req, statusCode, comment);
	if (!source)
		return RequestResult::Error(statusCode, comment);

	const std::string &filterName = req->filterName.value();
	OBSSourceAutoRelease existingFilter = obs_source_get_filter_by_name(source, filterName.c_str());
	if (existingFilter)
		return RequestResult::Error(RequestStatus::ResourceAlreadyExists, "A filter already exists by that name.");

	const std::string &filterKind = req->filterKind.value();
	auto kinds = Utils::Obs::ArrayHelper::GetFilterKindList();
	if (std::find(kinds.begin(), kinds.end(), filterKind) == kinds.end())
		return RequestResult::Error(
			RequestStatus::InvalidFilterKind,
			"Your specified filter kind is not supported by OBS. Check that any necessary plugins are loaded.");

	OBSDataAutoRelease filterSettings =
		req->filterSettings.has_value() ? Utils::Json::RawJsonToObsData(*req->filterSettings) : nullptr;

	OBSSourceAutoRelease filter = Utils::Obs::ActionHelper::CreateSourceFilter(source, filterName, filterKind, filterSettings);
	if (!filter)
		return RequestResult::Error(RequestStatus::ResourceCreationFailed, "Creation of the filter failed.");

	return RequestResult::Success();
}

static RequestResult Handle(Of<RemoveSourceFilterProc>, const Request &request)
{
	RequestStatus::RequestStatus statusCode;
	std::string comment;
	auto req = ParseRequest<RemoveSourceFilterRequest>(request, statusCode, comment);
	if (!req)
		return RequestResult::Error(statusCode, comment);

	FilterPair pair = AcquireFilter(*req, statusCode, comment);
	if (!pair.filter)
		return RequestResult::Error(statusCode, comment);

	obs_source_filter_remove(pair.source, pair.filter);

	return RequestResult::Success();
}

static RequestResult Handle(Of<SetSourceFilterNameProc>, const Request &request)
{
	RequestStatus::RequestStatus statusCode;
	std::string comment;
	auto req = ParseRequest<SetSourceFilterNameRequest>(request, statusCode, comment);
	if (!req)
		return RequestResult::Error(statusCode, comment);

	FilterPair pair = AcquireFilter(*req, statusCode, comment);
	if (!pair.filter)
		return RequestResult::Error(statusCode, comment);

	const std::string &newFilterName = req->newFilterName.value();

	OBSSourceAutoRelease existingFilter = obs_source_get_filter_by_name(pair.source, newFilterName.c_str());
	if (existingFilter)
		return RequestResult::Error(RequestStatus::ResourceAlreadyExists, "A filter already exists by that new name.");

	obs_source_set_name(pair.filter, newFilterName.c_str());

	return RequestResult::Success();
}

static RequestResult Handle(Of<GetSourceFilterProc>, const Request &request)
{
	RequestStatus::RequestStatus statusCode;
	std::string comment;
	auto req = ParseRequest<GetSourceFilterRequest>(request, statusCode, comment);
	if (!req)
		return RequestResult::Error(statusCode, comment);

	FilterPair pair = AcquireFilter(*req, statusCode, comment);
	if (!pair.filter)
		return RequestResult::Error(statusCode, comment);

	OBSDataAutoRelease filterSettings = obs_source_get_settings(pair.filter);

	SourceFilterEntry entry{
		.filterEnabled = obs_source_enabled(pair.filter),
		.filterIndex = Utils::Obs::NumberHelper::GetSourceFilterIndex(pair.source, pair.filter),
		.filterKind = obs_source_get_id(pair.filter),
		.filterName = obs_source_get_name(pair.filter),
		.filterSettings = Utils::Json::ObsDataToRawJson(filterSettings),
	};

	const GetSourceFilterResponse resp = rfl::omit<"filterName">(std::move(entry));
	return MakeResponse(resp);
}

static RequestResult Handle(Of<SetSourceFilterIndexProc>, const Request &request)
{
	RequestStatus::RequestStatus statusCode;
	std::string comment;
	auto req = ParseRequest<SetSourceFilterIndexRequest>(request, statusCode, comment);
	if (!req)
		return RequestResult::Error(statusCode, comment);

	FilterPair pair = AcquireFilter(*req, statusCode, comment);
	if (!pair.filter)
		return RequestResult::Error(statusCode, comment);

	Utils::Obs::ActionHelper::SetSourceFilterIndex(pair.source, pair.filter, static_cast<size_t>(req->filterIndex.value()));

	return RequestResult::Success();
}

static RequestResult Handle(Of<SetSourceFilterSettingsProc>, const Request &request)
{
	RequestStatus::RequestStatus statusCode;
	std::string comment;
	auto req = ParseRequest<SetSourceFilterSettingsRequest>(request, statusCode, comment);
	if (!req)
		return RequestResult::Error(statusCode, comment);

	FilterPair pair = AcquireFilter(*req, statusCode, comment);
	if (!pair.filter)
		return RequestResult::Error(statusCode, comment);

	const bool overlay = req->overlay.value_or(true);

	OBSDataAutoRelease newSettings = Utils::Json::RawJsonToObsData(req->filterSettings);
	if (!newSettings)
		return RequestResult::Error(RequestStatus::RequestProcessingFailed,
					    "An internal data conversion operation failed. Please report this!");

	if (overlay)
		obs_source_update(pair.filter, newSettings);
	else
		obs_source_reset_settings(pair.filter, newSettings);

	obs_source_update_properties(pair.filter);

	return RequestResult::Success();
}

static RequestResult Handle(Of<SetSourceFilterEnabledProc>, const Request &request)
{
	RequestStatus::RequestStatus statusCode;
	std::string comment;
	auto req = ParseRequest<SetSourceFilterEnabledRequest>(request, statusCode, comment);
	if (!req)
		return RequestResult::Error(statusCode, comment);

	FilterPair pair = AcquireFilter(*req, statusCode, comment);
	if (!pair.filter)
		return RequestResult::Error(statusCode, comment);

	obs_source_set_enabled(pair.filter, req->filterEnabled);

	return RequestResult::Success();
}

OBS_BIND_CATEGORY(Filters, FiltersRequestProcedures)
