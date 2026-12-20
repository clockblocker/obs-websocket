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

#include "RequestCodec.h"

#include <rfl/Generic.hpp>

namespace ObsWebSocket::Protocol {

std::string FormatIssuePath(const std::vector<rfl::rpc::PathSegment> &path)
{
	std::string out;
	for (size_t i = 0; i < path.size(); ++i) {
		if (const auto *key = std::get_if<std::string>(&path[i])) {
			if (!out.empty())
				out.push_back('.');
			out.append(*key);
		} else if (const auto *idx = std::get_if<size_t>(&path[i])) {
			out.push_back('[');
			out.append(std::to_string(*idx));
			out.push_back(']');
		}
	}
	return out;
}

namespace detail {

bool IsPathExplicitlyNull(std::string_view rawJson, const std::vector<rfl::rpc::PathSegment> &path)
{
	if (path.empty() || !IsRawJsonObject(rawJson))
		return false;
	const auto parsed = rfl::json::read<rfl::Generic>(rawJson);
	if (!parsed)
		return false;
	const rfl::Generic *cur = &(*parsed);
	for (const auto &seg : path) {
		if (const auto *key = std::get_if<std::string>(&seg)) {
			const auto *objPtr = std::get_if<rfl::Generic::Object>(&cur->get());
			if (!objPtr)
				return false;
			const rfl::Generic *found = nullptr;
			for (const auto &[k, v] : *objPtr) {
				if (k == *key) {
					found = &v;
					break;
				}
			}
			if (!found)
				return false;
			cur = found;
		} else if (const auto *idx = std::get_if<size_t>(&seg)) {
			const auto *arrPtr = std::get_if<rfl::Generic::Array>(&cur->get());
			if (!arrPtr || *idx >= arrPtr->size())
				return false;
			cur = &(*arrPtr)[*idx];
		}
	}
	return cur->is_null();
}

} // namespace detail

MappedRequestError MapErrorToRequestStatus(const rfl::Error &err, std::string_view rawJson)
{
	auto issues = rfl::rpc::issues_from(err);
	const auto &primary = issues.front();
	const std::string fieldPath = FormatIssuePath(primary.path);
	const std::string &msg = primary.message;

	auto makeComment = [&](std::string_view fallback) -> std::string {
		if (!fieldPath.empty())
			return std::string("Field `") + fieldPath + "`: " + msg;
		return msg.empty() ? std::string(fallback) : msg;
	};

	// 1. Missing required field (including NonNullJsonConstraint explicit null)
	if ((msg.find("Field named '") != std::string::npos && msg.find("' not found") != std::string::npos) ||
	    msg.find("Field is required.") != std::string::npos) {
		return MappedRequestError{
			.statusCode = RequestStatus::MissingRequestField,
			.comment = fieldPath.empty() ? makeComment("A required request field is missing.")
						     : std::string("Your request is missing the `") + fieldPath + "` field.",
			.issues = std::move(issues),
		};
	}

	// 2. Empty string / empty object / empty array (rfl::Size<rfl::Minimum<1>>)
	if (msg.find("Size validation failed:") != std::string::npos) {
		return MappedRequestError{
			.statusCode = RequestStatus::RequestFieldEmpty,
			.comment = fieldPath.empty()
					   ? makeComment("A request field must not be empty.")
					   : std::string("The field value of `") + fieldPath + "` must not be empty.",
			.issues = std::move(issues),
		};
	}

	// 3. Numeric range validation (rfl::Minimum / rfl::Maximum / integer overflow)
	if (msg.find("Value expected to be greater than") != std::string::npos ||
	    msg.find("Value expected to be less than") != std::string::npos ||
	    msg.find("Integer is out of range") != std::string::npos ||
	    msg.find("out of range") != std::string::npos) {
		return MappedRequestError{
			.statusCode = RequestStatus::RequestFieldOutOfRange,
			.comment = makeComment("A request field is outside of the allowed range."),
			.issues = std::move(issues),
		};
	}

	// 4. Invalid enum / Literal / EqualTo value (string or scalar of valid type, invalid domain value)
	if (msg.find("Invalid enum value:") != std::string::npos ||
	    msg.find("did not match") != std::string::npos ||
	    msg.find("Value expected to be equal to") != std::string::npos ||
	    msg.find("Value expected not to be equal to") != std::string::npos ||
	    msg.find("Could not parse Literal") != std::string::npos ||
	    msg.find("must be one of") != std::string::npos) {
		return MappedRequestError{
			.statusCode = RequestStatus::InvalidRequestField,
			.comment = makeComment("A request field has an invalid value."),
			.issues = std::move(issues),
		};
	}

	// 5. Type cast mismatch (or explicit `null` on a required top-level field -> MissingRequestField)
	if (msg.find("Could not cast to ") != std::string::npos ||
	    msg.find("Expected ") != std::string::npos ||
	    msg.find("not an object") != std::string::npos ||
	    msg.find("not an array") != std::string::npos) {
		if (!rawJson.empty() && primary.path.size() == 1 && detail::IsPathExplicitlyNull(rawJson, primary.path)) {
			return MappedRequestError{
				.statusCode = RequestStatus::MissingRequestField,
				.comment = std::string("Your request is missing the `") + fieldPath + "` field.",
				.issues = std::move(issues),
			};
		}
		return MappedRequestError{
			.statusCode = RequestStatus::InvalidRequestFieldType,
			.comment = makeComment("A request field has the wrong data type."),
			.issues = std::move(issues),
		};
	}

	// 6. Malformed JSON / root document error
	if (fieldPath.empty()) {
		return MappedRequestError{
			.statusCode = RequestStatus::MissingRequestData,
			.comment = makeComment("Your request data is missing or invalid (non-object)."),
			.issues = std::move(issues),
		};
	}

	return MappedRequestError{
		.statusCode = RequestStatus::InvalidRequestField,
		.comment = makeComment("Invalid request field."),
		.issues = std::move(issues),
	};
}

std::string_view SelectObjectRequestPayload(bool hasRequestData, std::string_view rawRequestData) noexcept
{
	if (!hasRequestData)
		return "{}";
	if (!IsRawJsonObject(rawRequestData))
		return {};
	return rawRequestData;
}

MappedRequestError MakeNonObjectRequestDataError()
{
	return MappedRequestError{
		.statusCode = RequestStatus::MissingRequestData,
		.comment = "Your request data is missing or invalid (non-object)",
		.issues = {rfl::rpc::Issue{.message = "Request data must be a JSON object.", .path = {}}},
	};
}

MappedRequestError MakeParseRequestDataError(bool hasRequestData, const rfl::Error &err, std::string_view rawRequestData)
{
	if (!hasRequestData) {
		return MappedRequestError{
			.statusCode = RequestStatus::MissingRequestData,
			.comment = "Your request data is missing or invalid (non-object)",
			.issues = rfl::rpc::issues_from(err),
		};
	}
	if (!IsRawJsonObject(rawRequestData)) {
		return MakeNonObjectRequestDataError();
	}
	return MapErrorToRequestStatus(err, rawRequestData);
}

void PopulateNonObjectRequestError(RequestStatus::RequestStatus &statusCode, std::string &comment)
{
	statusCode = RequestStatus::MissingRequestData;
	comment = "Your request data is missing or invalid (non-object)";
}

void PopulateParseRequestError(bool hasRequestData, const rfl::Error &err, std::string_view rawRequestData,
			       RequestStatus::RequestStatus &statusCode, std::string &comment)
{
	if (!hasRequestData || !IsRawJsonObject(rawRequestData)) {
		PopulateNonObjectRequestError(statusCode, comment);
		return;
	}
	auto mapped = MapErrorToRequestStatus(err, rawRequestData);
	statusCode = mapped.statusCode;
	comment = std::move(mapped.comment);
}

} // namespace ObsWebSocket::Protocol
