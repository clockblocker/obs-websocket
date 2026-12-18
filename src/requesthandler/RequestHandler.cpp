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
#include <span>
#include <string_view>

#include "RequestHandler.h"
#include "rpc/BindingType.h"

using ObsWebSocket::Rpc::Binding;

std::span<const Binding> CanvasesBindings();
std::span<const Binding> ConfigBindings();
std::span<const Binding> FiltersBindings();
std::span<const Binding> GeneralBindings();
std::span<const Binding> InputsBindings();
std::span<const Binding> MediaInputsBindings();
std::span<const Binding> OutputsBindings();
std::span<const Binding> RecordBindings();
std::span<const Binding> SceneItemsBindings();
std::span<const Binding> ScenesBindings();
std::span<const Binding> SourcesBindings();
std::span<const Binding> StreamBindings();
std::span<const Binding> TransitionsBindings();
std::span<const Binding> UiBindings();

namespace {
const auto &Handlers()
{
	static const auto handlers = [] {
		std::unordered_map<std::string_view, decltype(Binding::invoke)> result;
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
		for (auto group : groups)
			count += group.size();
		result.max_load_factor(0.5f);
		result.reserve(count);
		for (auto group : groups) {
			for (auto [name, invoke] : group) {
				if (!result.emplace(name, invoke).second)
					std::abort();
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
