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

#include "../../events/Outputs.h"
#include "../CatalogMeta.h"

namespace ObsWebSocket::Protocol {

consteval auto DescribeFields(DocFor<StreamStateChangedEventData>)
{
	return rfl::doc({
		{.name = "outputActive", .description = "Whether the output is active"},
		{.name = "outputState", .description = "The specific state of the output"},
	});
}

consteval auto DescribeFields(DocFor<RecordStateChangedEventData>)
{
	return rfl::doc({
		{.name = "outputActive", .description = "Whether the output is active"},
		{.name = "outputState", .description = "The specific state of the output"},
		{.name = "outputPath", .description = "File name for the saved recording, if record stopped. `null` otherwise"},
	});
}

consteval auto DescribeFields(DocFor<RecordFileChangedEventData>)
{
	return rfl::doc({
		{.name = "newOutputPath", .description = "File name that the output has begun writing to"},
	});
}

consteval auto DescribeFields(DocFor<ReplayBufferStateChangedEventData>)
{
	return rfl::doc({
		{.name = "outputActive", .description = "Whether the output is active"},
		{.name = "outputState", .description = "The specific state of the output"},
	});
}

consteval auto DescribeFields(DocFor<VirtualcamStateChangedEventData>)
{
	return rfl::doc({
		{.name = "outputActive", .description = "Whether the output is active"},
		{.name = "outputState", .description = "The specific state of the output"},
	});
}

consteval auto DescribeFields(DocFor<ReplayBufferSavedEventData>)
{
	return rfl::doc({
		{.name = "savedReplayPath", .description = "Path of the saved replay file"},
	});
}

consteval ContractDoc Describe(DocFor<StreamStateChangedEvent>)
{
	return {.description = "The state of the stream output has changed.",
		.category = "outputs", .complexity = 2};
}

consteval ContractDoc Describe(DocFor<RecordStateChangedEvent>)
{
	return {.description = "The state of the record output has changed.",
		.category = "outputs", .complexity = 2};
}

consteval ContractDoc Describe(DocFor<RecordFileChangedEvent>)
{
	return {.description = "The record output has started writing to a new file. For example, when a file split happens.",
		.category = "outputs", .complexity = 2, .initialVersion = "5.5.0"};
}

consteval ContractDoc Describe(DocFor<ReplayBufferStateChangedEvent>)
{
	return {.description = "The state of the replay buffer output has changed.",
		.category = "outputs", .complexity = 2};
}

consteval ContractDoc Describe(DocFor<VirtualcamStateChangedEvent>)
{
	return {.description = "The state of the virtualcam output has changed.",
		.category = "outputs", .complexity = 2};
}

consteval ContractDoc Describe(DocFor<ReplayBufferSavedEvent>)
{
	return {.description = "The replay buffer has been saved.",
		.category = "outputs", .complexity = 2};
}

} // namespace ObsWebSocket::Protocol
