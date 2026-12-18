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

#include <array>
#include <cstdint>
#include <optional>
#include <span>
#include <string>
#include <vector>

// Interim Qt keyword collision guard (see Envelopes.h; fixed in reflect-cpp #375).
#pragma push_macro("emit")
#undef emit
#include <rfl/rpc/Types.hpp>
#pragma pop_macro("emit")

#include "../CommonTypes.h"
#include "../ContractMeta.h"

namespace ObsWebSocket::Protocol {

struct GetSourceFilterKindListResponse {
	std::vector<std::string> sourceFilterKinds;
};

struct GetSourceFilterListRequest {
	std::optional<NonEmptyString> canvasUuid;
	std::optional<NonEmptyString> sourceName;
	std::optional<NonEmptyString> sourceUuid;
};

struct GetSourceFilterListResponse {
	std::vector<SourceFilterEntry> filters;
};

struct GetSourceFilterDefaultSettingsRequest {
	NonEmptyString filterKind;
};

struct GetSourceFilterDefaultSettingsResponse {
	RawJsonObject defaultFilterSettings = MakeEmptyRawJsonObject();
};

struct CreateSourceFilterRequest {
	std::optional<NonEmptyString> canvasUuid;
	std::optional<NonEmptyString> sourceName;
	std::optional<NonEmptyString> sourceUuid;
	NonEmptyString filterName;
	NonEmptyString filterKind;
	std::optional<RawJsonObject> filterSettings;
};

struct RemoveSourceFilterRequest {
	std::optional<NonEmptyString> canvasUuid;
	std::optional<NonEmptyString> sourceName;
	std::optional<NonEmptyString> sourceUuid;
	NonEmptyString filterName;
};

struct SetSourceFilterNameRequest {
	std::optional<NonEmptyString> canvasUuid;
	std::optional<NonEmptyString> sourceName;
	std::optional<NonEmptyString> sourceUuid;
	NonEmptyString filterName;
	NonEmptyString newFilterName;
};

struct GetSourceFilterRequest {
	std::optional<NonEmptyString> canvasUuid;
	std::optional<NonEmptyString> sourceName;
	std::optional<NonEmptyString> sourceUuid;
	NonEmptyString filterName;
};

using GetSourceFilterResponse = SourceFilterDetail;

struct SetSourceFilterIndexRequest {
	std::optional<NonEmptyString> canvasUuid;
	std::optional<NonEmptyString> sourceName;
	std::optional<NonEmptyString> sourceUuid;
	NonEmptyString filterName;
	FilterIndex filterIndex;
};

struct SetSourceFilterSettingsRequest {
	std::optional<NonEmptyString> canvasUuid;
	std::optional<NonEmptyString> sourceName;
	std::optional<NonEmptyString> sourceUuid;
	NonEmptyString filterName;
	RawJsonObject filterSettings;
	std::optional<bool> overlay;
};

struct SetSourceFilterEnabledRequest {
	std::optional<NonEmptyString> canvasUuid;
	std::optional<NonEmptyString> sourceName;
	std::optional<NonEmptyString> sourceUuid;
	NonEmptyString filterName;
	bool filterEnabled = false;
};

} // namespace ObsWebSocket::Protocol

namespace rfl {

template <>
struct Metadata<ObsWebSocket::Protocol::GetSourceFilterKindListResponse> {
	static constexpr std::array<FieldMeta, 1> fields = {{
		{.name = "sourceFilterKinds", .description = "Array of source filter kinds"},
	}};
};

template <>
struct Metadata<ObsWebSocket::Protocol::GetSourceFilterListRequest> {
	static constexpr std::array<FieldMeta, 3> fields = {{
		{.name = "canvasUuid", .description = "UUID of the canvas the source is in, if using the sourceName field"},
		{.name = "sourceName", .description = "Name of the source"},
		{.name = "sourceUuid", .description = "UUID of the source"},
	}};
};

template <>
struct Metadata<ObsWebSocket::Protocol::GetSourceFilterListResponse> {
	static constexpr std::array<FieldMeta, 1> fields = {{
		{.name = "filters", .description = "Array of filters"},
	}};
};

template <>
struct Metadata<ObsWebSocket::Protocol::GetSourceFilterDefaultSettingsRequest> {
	static constexpr std::array<FieldMeta, 1> fields = {{
		{.name = "filterKind", .description = "Filter kind to get the default settings for"},
	}};
};

template <>
struct Metadata<ObsWebSocket::Protocol::GetSourceFilterDefaultSettingsResponse> {
	static constexpr std::array<FieldMeta, 1> fields = {{
		{.name = "defaultFilterSettings", .description = "Object of default settings for the filter kind"},
	}};
};

template <>
struct Metadata<ObsWebSocket::Protocol::CreateSourceFilterRequest> {
	static constexpr std::array<FieldMeta, 6> fields = {{
		{.name = "canvasUuid", .description = "UUID of the canvas the source is in, if using the sourceName field"},
		{.name = "sourceName", .description = "Name of the source to add the filter to"},
		{.name = "sourceUuid", .description = "UUID of the source to add the filter to"},
		{.name = "filterName", .description = "Name of the new filter to be created"},
		{.name = "filterKind", .description = "The kind of filter to be created"},
		{.name = "filterSettings", .description = "Settings object to initialize the filter with"},
	}};
};

template <>
struct Metadata<ObsWebSocket::Protocol::RemoveSourceFilterRequest> {
	static constexpr std::array<FieldMeta, 4> fields = {{
		{.name = "canvasUuid", .description = "UUID of the canvas the source is in, if using the sourceName field"},
		{.name = "sourceName", .description = "Name of the source the filter is on"},
		{.name = "sourceUuid", .description = "UUID of the source the filter is on"},
		{.name = "filterName", .description = "Name of the filter to remove"},
	}};
};

template <>
struct Metadata<ObsWebSocket::Protocol::SetSourceFilterNameRequest> {
	static constexpr std::array<FieldMeta, 5> fields = {{
		{.name = "canvasUuid", .description = "UUID of the canvas the source is in, if using the sourceName field"},
		{.name = "sourceName", .description = "Name of the source the filter is on"},
		{.name = "sourceUuid", .description = "UUID of the source the filter is on"},
		{.name = "filterName", .description = "Current name of the filter"},
		{.name = "newFilterName", .description = "New name for the filter"},
	}};
};

template <>
struct Metadata<ObsWebSocket::Protocol::GetSourceFilterRequest> {
	static constexpr std::array<FieldMeta, 4> fields = {{
		{.name = "canvasUuid", .description = "UUID of the canvas the source is in, if using the sourceName field"},
		{.name = "sourceName", .description = "Name of the source"},
		{.name = "sourceUuid", .description = "UUID of the source"},
		{.name = "filterName", .description = "Name of the filter"},
	}};
};

template <>
struct Metadata<ObsWebSocket::Protocol::GetSourceFilterResponse> {
	static constexpr std::array<FieldMeta, 4> fields = {{
		{.name = "filterEnabled", .description = "Whether the filter is enabled"},
		{.name = "filterIndex", .description = "Index of the filter in the list, beginning at 0"},
		{.name = "filterKind", .description = "The kind of filter"},
		{.name = "filterSettings", .description = "Settings object associated with the filter"},
	}};
};

template <>
struct Metadata<ObsWebSocket::Protocol::SetSourceFilterIndexRequest> {
	static constexpr std::array<FieldMeta, 5> fields = {{
		{.name = "canvasUuid", .description = "UUID of the canvas the source is in, if using the sourceName field"},
		{.name = "sourceName", .description = "Name of the source the filter is on"},
		{.name = "sourceUuid", .description = "UUID of the source the filter is on"},
		{.name = "filterName", .description = "Name of the filter"},
		{.name = "filterIndex", .description = "New index position of the filter"},
	}};
};

template <>
struct Metadata<ObsWebSocket::Protocol::SetSourceFilterSettingsRequest> {
	static constexpr std::array<FieldMeta, 6> fields = {{
		{.name = "canvasUuid", .description = "UUID of the canvas the source is in, if using the sourceName field"},
		{.name = "sourceName", .description = "Name of the source the filter is on"},
		{.name = "sourceUuid", .description = "UUID of the source the filter is on"},
		{.name = "filterName", .description = "Name of the filter to set the settings of"},
		{.name = "filterSettings", .description = "Object of settings to apply"},
		{.name = "overlay", .description = "True == apply the settings on top of existing ones, False == reset the input to its defaults, then apply settings."},
	}};
};

template <>
struct Metadata<ObsWebSocket::Protocol::SetSourceFilterEnabledRequest> {
	static constexpr std::array<FieldMeta, 5> fields = {{
		{.name = "canvasUuid", .description = "UUID of the canvas the source is in, if using the sourceName field"},
		{.name = "sourceName", .description = "Name of the source the filter is on"},
		{.name = "sourceUuid", .description = "UUID of the source the filter is on"},
		{.name = "filterName", .description = "Name of the filter"},
		{.name = "filterEnabled", .description = "New enable state of the filter"},
	}};
};

template <> struct SchemaName<ObsWebSocket::Protocol::GetSourceFilterKindListResponse> { static constexpr std::string_view value = "GetSourceFilterKindListResponse"; };
template <> struct SchemaName<ObsWebSocket::Protocol::GetSourceFilterListRequest> { static constexpr std::string_view value = "GetSourceFilterListRequest"; };
template <> struct SchemaName<ObsWebSocket::Protocol::GetSourceFilterListResponse> { static constexpr std::string_view value = "GetSourceFilterListResponse"; };
template <> struct SchemaName<ObsWebSocket::Protocol::GetSourceFilterDefaultSettingsRequest> { static constexpr std::string_view value = "GetSourceFilterDefaultSettingsRequest"; };
template <> struct SchemaName<ObsWebSocket::Protocol::GetSourceFilterDefaultSettingsResponse> { static constexpr std::string_view value = "GetSourceFilterDefaultSettingsResponse"; };
template <> struct SchemaName<ObsWebSocket::Protocol::CreateSourceFilterRequest> { static constexpr std::string_view value = "CreateSourceFilterRequest"; };
template <> struct SchemaName<ObsWebSocket::Protocol::RemoveSourceFilterRequest> { static constexpr std::string_view value = "RemoveSourceFilterRequest"; };
template <> struct SchemaName<ObsWebSocket::Protocol::SetSourceFilterNameRequest> { static constexpr std::string_view value = "SetSourceFilterNameRequest"; };
template <> struct SchemaName<ObsWebSocket::Protocol::GetSourceFilterRequest> { static constexpr std::string_view value = "GetSourceFilterRequest"; };
template <> struct SchemaName<ObsWebSocket::Protocol::SetSourceFilterIndexRequest> { static constexpr std::string_view value = "SetSourceFilterIndexRequest"; };
template <> struct SchemaName<ObsWebSocket::Protocol::SetSourceFilterSettingsRequest> { static constexpr std::string_view value = "SetSourceFilterSettingsRequest"; };
template <> struct SchemaName<ObsWebSocket::Protocol::SetSourceFilterEnabledRequest> { static constexpr std::string_view value = "SetSourceFilterEnabledRequest"; };

} // namespace rfl

namespace ObsWebSocket::Protocol {

template <>
struct FieldCatalogExtras<CreateSourceFilterRequest> {
	static constexpr std::array<FieldCatalogExtra, 1> entries = {{
		{.wireName = "filterSettings", .optionalBehavior = "Default settings used"},
	}};
};

template <>
struct FieldCatalogExtras<SetSourceFilterIndexRequest> {
	static constexpr std::array<FieldCatalogExtra, 1> entries = {{
		{.wireName = "filterIndex", .hasRestrictionsOverride = true, .restrictionsOverride = ">= 0"},
	}};
};

template <>
struct FieldCatalogExtras<SetSourceFilterSettingsRequest> {
	static constexpr std::array<FieldCatalogExtra, 1> entries = {{
		{.wireName = "overlay", .optionalBehavior = "true"},
	}};
};

using GetSourceFilterKindListProc = rfl::rpc::Procedure<"GetSourceFilterKindList", EmptyPayload, GetSourceFilterKindListResponse>;
template <>
struct RequestContract<GetSourceFilterKindListProc> {
	static constexpr RequestContractMeta meta{
		.description = "Gets an array of all available source filter kinds.\n\nSimilar to `GetInputKindList`",
		.category = "filters",
		.complexity = 2,
		.initialVersion = "5.4.0",
		.rpcVersion = -1,
	};
};

using GetSourceFilterListProc = rfl::rpc::Procedure<"GetSourceFilterList", GetSourceFilterListRequest, GetSourceFilterListResponse>;
template <>
struct RequestContract<GetSourceFilterListProc> {
	static constexpr RequestContractMeta meta{
		.description = "Gets an array of all of a source's filters.",
		.category = "filters",
		.complexity = 2,
		.initialVersion = "5.0.0",
		.rpcVersion = -1,
	};
};

using GetSourceFilterDefaultSettingsProc = rfl::rpc::Procedure<"GetSourceFilterDefaultSettings", GetSourceFilterDefaultSettingsRequest, GetSourceFilterDefaultSettingsResponse>;
template <>
struct RequestContract<GetSourceFilterDefaultSettingsProc> {
	static constexpr RequestContractMeta meta{
		.description = "Gets the default settings for a filter kind.",
		.category = "filters",
		.complexity = 3,
		.initialVersion = "5.0.0",
		.rpcVersion = -1,
	};
};

using CreateSourceFilterProc = rfl::rpc::Procedure<"CreateSourceFilter", CreateSourceFilterRequest, EmptyPayload>;
template <>
struct RequestContract<CreateSourceFilterProc> {
	static constexpr RequestContractMeta meta{
		.description = "Creates a new filter, adding it to the specified source.",
		.category = "filters",
		.complexity = 3,
		.initialVersion = "5.0.0",
		.rpcVersion = -1,
	};
};

using RemoveSourceFilterProc = rfl::rpc::Procedure<"RemoveSourceFilter", RemoveSourceFilterRequest, EmptyPayload>;
template <>
struct RequestContract<RemoveSourceFilterProc> {
	static constexpr RequestContractMeta meta{
		.description = "Removes a filter from a source.",
		.category = "filters",
		.complexity = 2,
		.initialVersion = "5.0.0",
		.rpcVersion = -1,
	};
};

using SetSourceFilterNameProc = rfl::rpc::Procedure<"SetSourceFilterName", SetSourceFilterNameRequest, EmptyPayload>;
template <>
struct RequestContract<SetSourceFilterNameProc> {
	static constexpr RequestContractMeta meta{
		.description = "Sets the name of a source filter (rename).",
		.category = "filters",
		.complexity = 2,
		.initialVersion = "5.0.0",
		.rpcVersion = -1,
	};
};

using GetSourceFilterProc = rfl::rpc::Procedure<"GetSourceFilter", GetSourceFilterRequest, GetSourceFilterResponse>;
template <>
struct RequestContract<GetSourceFilterProc> {
	static constexpr RequestContractMeta meta{
		.description = "Gets the info for a specific source filter.",
		.category = "filters",
		.complexity = 2,
		.initialVersion = "5.0.0",
		.rpcVersion = -1,
	};
};

using SetSourceFilterIndexProc = rfl::rpc::Procedure<"SetSourceFilterIndex", SetSourceFilterIndexRequest, EmptyPayload>;
template <>
struct RequestContract<SetSourceFilterIndexProc> {
	static constexpr RequestContractMeta meta{
		.description = "Sets the index position of a filter on a source.",
		.category = "filters",
		.complexity = 3,
		.initialVersion = "5.0.0",
		.rpcVersion = -1,
	};
};

using SetSourceFilterSettingsProc = rfl::rpc::Procedure<"SetSourceFilterSettings", SetSourceFilterSettingsRequest, EmptyPayload>;
template <>
struct RequestContract<SetSourceFilterSettingsProc> {
	static constexpr RequestContractMeta meta{
		.description = "Sets the settings of a source filter.",
		.category = "filters",
		.complexity = 3,
		.initialVersion = "5.0.0",
		.rpcVersion = -1,
	};
};

using SetSourceFilterEnabledProc = rfl::rpc::Procedure<"SetSourceFilterEnabled", SetSourceFilterEnabledRequest, EmptyPayload>;
template <>
struct RequestContract<SetSourceFilterEnabledProc> {
	static constexpr RequestContractMeta meta{
		.description = "Sets the enable state of a source filter.",
		.category = "filters",
		.complexity = 3,
		.initialVersion = "5.0.0",
		.rpcVersion = -1,
	};
};

using FiltersRequestProcedures = rfl::rpc::Group<
	GetSourceFilterKindListProc,
	GetSourceFilterListProc,
	GetSourceFilterDefaultSettingsProc,
	CreateSourceFilterProc,
	RemoveSourceFilterProc,
	SetSourceFilterNameProc,
	GetSourceFilterProc,
	SetSourceFilterIndexProc,
	SetSourceFilterSettingsProc,
	SetSourceFilterEnabledProc
>;

} // namespace ObsWebSocket::Protocol
