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

#ifdef PLUGIN_TESTS
#include <util/profiler.hpp>
#endif

#include <array>
#include <cstdlib>
#include <string_view>

#include "RequestHandler.h"
#include "rpc/BindingType.h"

using ObsWebSocket::Rpc::BindingGroup;
using ObsWebSocket::Rpc::InvokeFn;

BindingGroup CanvasesBindings();
BindingGroup ConfigBindings();
BindingGroup FiltersBindings();
BindingGroup GeneralBindings();
BindingGroup InputsBindings();
BindingGroup MediaInputsBindings();
BindingGroup OutputsBindings();
BindingGroup RecordBindings();
BindingGroup SceneItemsBindings();
BindingGroup ScenesBindings();
BindingGroup SourcesBindings();
BindingGroup StreamBindings();
BindingGroup TransitionsBindings();
BindingGroup UiBindings();

namespace {
const auto &Handlers()
{
	static const auto handlers = [] {
		std::unordered_map<std::string_view, InvokeFn> result;
		const std::array groups{
			CanvasesBindings(),
			ConfigBindings(),
			FiltersBindings(),
			GeneralBindings(),
			InputsBindings(),
			MediaInputsBindings(),
			OutputsBindings(),
			RecordBindings(),
			SceneItemsBindings(),
			ScenesBindings(),
			SourcesBindings(),
			StreamBindings(),
			TransitionsBindings(),
			UiBindings(),
		};
		std::size_t count = 0;
		for (const auto &group : groups)
			count += group.count;
		result.max_load_factor(0.5f);
		result.reserve(count);
		for (const auto &group : groups) {
			const char *namePtr = group.names;
			for (std::size_t i = 0; i < group.count; ++i) {
				const std::size_t len = group.nameLengths[i];
				if (!result.emplace(std::string_view(namePtr, len), group.handlers[i]).second)
					std::abort();
				namePtr += len;
			}
		}
		return result;
	}();
	return handlers;
}
} // namespace

RequestHandler::RequestHandler(SessionPtr session) : _session(session) {}

RequestResult RequestHandler::ProcessRequest(const Request &request)
{
#ifdef PLUGIN_TESTS
	ScopeProfiler prof{"obs_websocket_request_processing"};
#endif

	if (request.InvalidRequestDataType)
		return RequestResult::Error(RequestStatus::InvalidRequestFieldType, "Your request data is not an object.");

	if (request.RequestType.empty())
		return RequestResult::Error(RequestStatus::MissingRequestType, "Your request's `requestType` may not be empty.");

	const auto &handlers = Handlers();
	auto it = handlers.find(request.RequestType);
	if (it == handlers.end())
		return RequestResult::Error(RequestStatus::UnknownRequestType, "Your request type is not valid.");
	return it->second(request, _session);
}

std::vector<std::string> RequestHandler::GetRequestList()
{
	std::vector<std::string> result;
	result.reserve(Handlers().size());
	for (const auto &entry : Handlers())
		result.emplace_back(entry.first);
	return result;
}
