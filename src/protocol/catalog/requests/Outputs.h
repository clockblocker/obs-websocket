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

#include "../../procedures/Outputs.h"
#include "../CatalogMeta.h"
#include "../SelectorProse.h"

namespace ObsWebSocket::Protocol {

consteval auto DescribeFields(DocFor<GetVirtualCamStatusResponse>)
{
	return rfl::doc({
		{.name = "outputActive", .description = "Whether the output is active"},
	});
}

consteval auto DescribeFields(DocFor<ToggleVirtualCamResponse>)
{
	return rfl::doc({
		{.name = "outputActive", .description = "Whether the output is active"},
	});
}

consteval auto DescribeFields(DocFor<GetReplayBufferStatusResponse>)
{
	return rfl::doc({
		{.name = "outputActive", .description = "Whether the output is active"},
	});
}

consteval auto DescribeFields(DocFor<ToggleReplayBufferResponse>)
{
	return rfl::doc({
		{.name = "outputActive", .description = "Whether the output is active"},
	});
}

consteval auto DescribeFields(DocFor<GetLastReplayBufferReplayResponse>)
{
	return rfl::doc({
		{.name = "savedReplayPath", .description = "File path"},
	});
}

consteval auto DescribeFields(DocFor<GetOutputListResponse>)
{
	return rfl::doc({
		{.name = "outputs", .description = "Array of outputs"},
	});
}

consteval auto DescribeFields(DocFor<GetOutputStatusResponse>)
{
	return rfl::doc({
		{.name = "outputActive", .description = "Whether the output is active"},
		{.name = "outputReconnecting", .description = "Whether the output is reconnecting"},
		{.name = "outputTimecode", .description = "Current formatted timecode string for the output"},
		{.name = "outputDuration", .description = "Current duration in milliseconds for the output"},
		{.name = "outputCongestion", .description = "Congestion of the output"},
		{.name = "outputBytes", .description = "Number of bytes sent by the output"},
		{.name = "outputSkippedFrames", .description = "Number of frames skipped by the output's process"},
		{.name = "outputTotalFrames", .description = "Total number of frames delivered by the output's process"},
	});
}

consteval auto DescribeFields(DocFor<ToggleOutputResponse>)
{
	return rfl::doc({
		{.name = "outputActive", .description = "Whether the output is active"},
	});
}

consteval auto DescribeFields(DocFor<GetOutputSettingsResponse>)
{
	return rfl::doc({
		{.name = "outputSettings", .description = "Output settings"},
	});
}

consteval auto DescribeFields(DocFor<SetOutputSettingsRequest>)
{
	return rfl::doc({
		{.name = "outputSettings", .description = "Output settings"},
	});
}

consteval ContractDoc Describe(DocFor<GetVirtualCamStatusProc>)
{
	return {.description = "Gets the status of the virtualcam output.",
		.category = "outputs"};
}

consteval ContractDoc Describe(DocFor<ToggleVirtualCamProc>)
{
	return {.description = "Toggles the state of the virtualcam output.",
		.category = "outputs"};
}

consteval ContractDoc Describe(DocFor<StartVirtualCamProc>)
{
	return {.description = "Starts the virtualcam output.",
		.category = "outputs"};
}

consteval ContractDoc Describe(DocFor<StopVirtualCamProc>)
{
	return {.description = "Stops the virtualcam output.",
		.category = "outputs"};
}

consteval ContractDoc Describe(DocFor<GetReplayBufferStatusProc>)
{
	return {.description = "Gets the status of the replay buffer output.",
		.category = "outputs"};
}

consteval ContractDoc Describe(DocFor<ToggleReplayBufferProc>)
{
	return {.description = "Toggles the state of the replay buffer output.",
		.category = "outputs"};
}

consteval ContractDoc Describe(DocFor<StartReplayBufferProc>)
{
	return {.description = "Starts the replay buffer output.",
		.category = "outputs"};
}

consteval ContractDoc Describe(DocFor<StopReplayBufferProc>)
{
	return {.description = "Stops the replay buffer output.",
		.category = "outputs"};
}

consteval ContractDoc Describe(DocFor<SaveReplayBufferProc>)
{
	return {.description = "Saves the contents of the replay buffer output.",
		.category = "outputs"};
}

consteval ContractDoc Describe(DocFor<GetLastReplayBufferReplayProc>)
{
	return {.description = "Gets the filename of the last replay buffer save file.",
		.category = "outputs", .complexity = 2};
}

consteval ContractDoc Describe(DocFor<GetOutputListProc>)
{
	return {.description = "Gets the list of available outputs.",
		.category = "outputs", .complexity = 4};
}

consteval ContractDoc Describe(DocFor<GetOutputStatusProc>)
{
	return {.description = "Gets the status of an output.",
		.category = "outputs", .complexity = 4};
}

consteval ContractDoc Describe(DocFor<ToggleOutputProc>)
{
	return {.description = "Toggles the status of an output.",
		.category = "outputs", .complexity = 4};
}

consteval ContractDoc Describe(DocFor<StartOutputProc>)
{
	return {.description = "Starts an output.",
		.category = "outputs", .complexity = 4};
}

consteval ContractDoc Describe(DocFor<StopOutputProc>)
{
	return {.description = "Stops an output.",
		.category = "outputs", .complexity = 4};
}

consteval ContractDoc Describe(DocFor<GetOutputSettingsProc>)
{
	return {.description = "Gets the settings of an output.",
		.category = "outputs", .complexity = 4};
}

consteval ContractDoc Describe(DocFor<SetOutputSettingsProc>)
{
	return {.description = "Sets the settings of an output.",
		.category = "outputs", .complexity = 4};
}

} // namespace ObsWebSocket::Protocol
