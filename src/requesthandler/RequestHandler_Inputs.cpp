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
#include <cmath>

#include <rfl/Omittable.hpp>
#include <rfl/json/Raw.hpp>

#include "RequestHandler.h"
#include "rpc/Binding.h"
#include "rpc/TypedRequest.h"
#include "../protocol/procedures/Inputs.h"
#include "../utils/Json.h"
#include "../utils/Obs_ActionHelper.h"
#include "../utils/Obs_ArrayHelper.h"

using namespace ObsWebSocket::Protocol;
using namespace ObsWebSocket::Rpc;

namespace {

struct AudioTracksObjectProbe {
	rfl::Omittable<rfl::json::Raw> inputAudioTracks;
};

} // namespace

static RequestResult Handle(Of<GetInputListProc>, const Request &request)
{
	RequestStatus::RequestStatus statusCode;
	std::string comment;
	auto req = ParseRequest<GetInputListRequest>(request, statusCode, comment);
	if (!req)
		return RequestResult::Error(statusCode, comment);

	std::string inputKind = req->inputKind.has_value() ? req->inputKind->value() : std::string{};

	GetInputListResponse resp{
		.inputs = Utils::Obs::ArrayHelper::GetInputList(std::move(inputKind)),
	};
	return MakeResponse(resp);
}

static RequestResult Handle(Of<GetInputKindListProc>, const Request &request)
{
	RequestStatus::RequestStatus statusCode;
	std::string comment;
	auto req = ParseRequest<GetInputKindListRequest>(request, statusCode, comment);
	if (!req)
		return RequestResult::Error(statusCode, comment);

	const bool unversioned = req->unversioned.value_or(false);

	GetInputKindListResponse resp{
		.inputKinds = Utils::Obs::ArrayHelper::GetInputKindList(unversioned),
	};
	return MakeResponse(resp);
}

static RequestResult Handle(Of<GetSpecialInputsProc>, const Request &)
{
	auto getChannelName = [](uint32_t channelId) -> std::optional<std::string> {
		OBSSourceAutoRelease input = obs_get_output_source(channelId);
		if (!input)
			return std::nullopt;
		return std::string(obs_source_get_name(input));
	};

	GetSpecialInputsResponse resp{
		.desktop1 = getChannelName(1),
		.desktop2 = getChannelName(2),
		.mic1 = getChannelName(3),
		.mic2 = getChannelName(4),
		.mic3 = getChannelName(5),
		.mic4 = getChannelName(6),
	};
	return MakeResponse(resp);
}

static RequestResult Handle(Of<CreateInputProc>, const Request &request)
{
	RequestStatus::RequestStatus statusCode;
	std::string comment;
	auto req = ParseRequest<CreateInputRequest>(request, statusCode, comment);
	if (!req)
		return RequestResult::Error(statusCode, comment);

	OBSSourceAutoRelease sceneSource = AcquireScene(*req, statusCode, comment);
	if (!sceneSource)
		return RequestResult::Error(statusCode, comment);

	const std::string &inputName = req->inputName.value();
	OBSSourceAutoRelease existingInput = obs_get_source_by_name(inputName.c_str());
	if (existingInput)
		return RequestResult::Error(RequestStatus::ResourceAlreadyExists, "A source already exists by that input name.");

	const std::string &inputKind = req->inputKind.value();
	auto kinds = Utils::Obs::ArrayHelper::GetInputKindList();
	if (std::find(kinds.begin(), kinds.end(), inputKind) == kinds.end())
		return RequestResult::Error(
			RequestStatus::InvalidInputKind,
			"Your specified input kind is not supported by OBS. Check that your specified kind is properly versioned and that any necessary plugins are loaded.");

	OBSDataAutoRelease inputSettings =
		req->inputSettings.has_value() ? Utils::Json::RawJsonToObsData(*req->inputSettings) : nullptr;

	OBSScene scene = obs_scene_from_source(sceneSource);
	const bool sceneItemEnabled = req->sceneItemEnabled.value_or(true);

	// Create the input and add it as a scene item to the destination scene
	OBSSceneItemAutoRelease sceneItem =
		Utils::Obs::ActionHelper::CreateInput(inputName, inputKind, inputSettings, scene, sceneItemEnabled);
	if (!sceneItem)
		return RequestResult::Error(RequestStatus::ResourceCreationFailed, "Creation of the input or scene item failed.");

	CreateInputResponse resp{
		.inputUuid = obs_source_get_uuid(obs_sceneitem_get_source(sceneItem)),
		.sceneItemId = obs_sceneitem_get_id(sceneItem),
	};
	return MakeResponse(resp);
}

static RequestResult Handle(Of<RemoveInputProc>, const Request &request)
{
	RequestStatus::RequestStatus statusCode;
	std::string comment;
	auto req = ParseRequest<RemoveInputRequest>(request, statusCode, comment);
	if (!req)
		return RequestResult::Error(statusCode, comment);

	OBSSourceAutoRelease input = AcquireInput(*req, statusCode, comment);
	if (!input)
		return RequestResult::Error(statusCode, comment);

	// Some implementations of removing sources release before remove, and some release after.
	// Releasing afterwards guarantees that we don't accidentally destroy the source before
	// remove if we happen to hold the last ref (very, very rare)
	obs_source_remove(input);

	return RequestResult::Success();
}

static RequestResult Handle(Of<SetInputNameProc>, const Request &request)
{
	RequestStatus::RequestStatus statusCode;
	std::string comment;
	auto req = ParseRequest<SetInputNameRequest>(request, statusCode, comment);
	if (!req)
		return RequestResult::Error(statusCode, comment);

	OBSSourceAutoRelease input = AcquireInput(*req, statusCode, comment);
	if (!input)
		return RequestResult::Error(statusCode, comment);

	const std::string &newInputName = req->newInputName.value();

	OBSSourceAutoRelease existingSource = obs_get_source_by_name(newInputName.c_str());
	if (existingSource)
		return RequestResult::Error(RequestStatus::ResourceAlreadyExists,
					    "A source already exists by that new input name.");

	obs_source_set_name(input, newInputName.c_str());

	return RequestResult::Success();
}

static RequestResult Handle(Of<GetInputDefaultSettingsProc>, const Request &request)
{
	RequestStatus::RequestStatus statusCode;
	std::string comment;
	auto req = ParseRequest<GetInputDefaultSettingsRequest>(request, statusCode, comment);
	if (!req)
		return RequestResult::Error(statusCode, comment);

	const std::string &inputKind = req->inputKind.value();
	auto kinds = Utils::Obs::ArrayHelper::GetInputKindList();
	if (std::find(kinds.begin(), kinds.end(), inputKind) == kinds.end())
		return RequestResult::Error(RequestStatus::InvalidInputKind);

	OBSDataAutoRelease defaultSettings = obs_get_source_defaults(inputKind.c_str());
	if (!defaultSettings)
		return RequestResult::Error(RequestStatus::InvalidInputKind);

	GetInputDefaultSettingsResponse resp{
		.defaultInputSettings = Utils::Json::ObsDataToRawJson(defaultSettings, true),
	};
	return MakeResponse(resp);
}

static RequestResult Handle(Of<GetInputSettingsProc>, const Request &request)
{
	RequestStatus::RequestStatus statusCode;
	std::string comment;
	auto req = ParseRequest<GetInputSettingsRequest>(request, statusCode, comment);
	if (!req)
		return RequestResult::Error(statusCode, comment);

	OBSSourceAutoRelease input = AcquireInput(*req, statusCode, comment);
	if (!input)
		return RequestResult::Error(statusCode, comment);

	OBSDataAutoRelease inputSettings = obs_source_get_settings(input);

	GetInputSettingsResponse resp{
		.inputSettings = Utils::Json::ObsDataToRawJson(inputSettings),
		.inputKind = obs_source_get_id(input),
	};
	return MakeResponse(resp);
}

static RequestResult Handle(Of<SetInputSettingsProc>, const Request &request)
{
	RequestStatus::RequestStatus statusCode;
	std::string comment;
	auto req = ParseRequest<SetInputSettingsRequest>(request, statusCode, comment);
	if (!req)
		return RequestResult::Error(statusCode, comment);

	OBSSourceAutoRelease input = AcquireInput(*req, statusCode, comment);
	if (!input)
		return RequestResult::Error(statusCode, comment);

	const bool overlay = req->overlay.value_or(true);

	OBSDataAutoRelease newSettings = Utils::Json::RawJsonToObsData(req->inputSettings);
	if (!newSettings)
		return RequestResult::Error(RequestStatus::RequestProcessingFailed,
					    "An internal data conversion operation failed. Please report this!");

	if (overlay)
		obs_source_update(input, newSettings);
	else
		obs_source_reset_settings(input, newSettings);

	// Tells any open source properties windows to perform a UI refresh
	obs_source_update_properties(input);

	return RequestResult::Success();
}

static RequestResult Handle(Of<GetInputMuteProc>, const Request &request)
{
	RequestStatus::RequestStatus statusCode;
	std::string comment;
	auto req = ParseRequest<GetInputMuteRequest>(request, statusCode, comment);
	if (!req)
		return RequestResult::Error(statusCode, comment);

	OBSSourceAutoRelease input = AcquireInput(*req, statusCode, comment);
	if (!input)
		return RequestResult::Error(statusCode, comment);

	if (!(obs_source_get_output_flags(input) & OBS_SOURCE_AUDIO))
		return RequestResult::Error(RequestStatus::InvalidResourceState, "The specified input does not support audio.");

	GetInputMuteResponse resp{
		.inputMuted = obs_source_muted(input),
	};
	return MakeResponse(resp);
}

static RequestResult Handle(Of<SetInputMuteProc>, const Request &request)
{
	RequestStatus::RequestStatus statusCode;
	std::string comment;
	auto req = ParseRequest<SetInputMuteRequest>(request, statusCode, comment);
	if (!req)
		return RequestResult::Error(statusCode, comment);

	OBSSourceAutoRelease input = AcquireInput(*req, statusCode, comment);
	if (!input)
		return RequestResult::Error(statusCode, comment);

	if (!(obs_source_get_output_flags(input) & OBS_SOURCE_AUDIO))
		return RequestResult::Error(RequestStatus::InvalidResourceState, "The specified input does not support audio.");

	obs_source_set_muted(input, req->inputMuted);

	return RequestResult::Success();
}

static RequestResult Handle(Of<ToggleInputMuteProc>, const Request &request)
{
	RequestStatus::RequestStatus statusCode;
	std::string comment;
	auto req = ParseRequest<ToggleInputMuteRequest>(request, statusCode, comment);
	if (!req)
		return RequestResult::Error(statusCode, comment);

	OBSSourceAutoRelease input = AcquireInput(*req, statusCode, comment);
	if (!input)
		return RequestResult::Error(statusCode, comment);

	if (!(obs_source_get_output_flags(input) & OBS_SOURCE_AUDIO))
		return RequestResult::Error(RequestStatus::InvalidResourceState, "The specified input does not support audio.");

	bool inputMuted = !obs_source_muted(input);
	obs_source_set_muted(input, inputMuted);

	ToggleInputMuteResponse resp{
		.inputMuted = inputMuted,
	};
	return MakeResponse(resp);
}

static RequestResult Handle(Of<GetInputVolumeProc>, const Request &request)
{
	RequestStatus::RequestStatus statusCode;
	std::string comment;
	auto req = ParseRequest<GetInputVolumeRequest>(request, statusCode, comment);
	if (!req)
		return RequestResult::Error(statusCode, comment);

	OBSSourceAutoRelease input = AcquireInput(*req, statusCode, comment);
	if (!input)
		return RequestResult::Error(statusCode, comment);

	if (!(obs_source_get_output_flags(input) & OBS_SOURCE_AUDIO))
		return RequestResult::Error(RequestStatus::InvalidResourceState, "The specified input does not support audio.");

	float inputVolumeMul = obs_source_get_volume(input);
	float inputVolumeDb = obs_mul_to_db(inputVolumeMul);
	if (inputVolumeDb == -INFINITY)
		inputVolumeDb = -100.0f;

	GetInputVolumeResponse resp{
		.inputVolumeMul = inputVolumeMul,
		.inputVolumeDb = inputVolumeDb,
	};
	return MakeResponse(resp);
}

static RequestResult Handle(Of<SetInputVolumeProc>, const Request &request)
{
	RequestStatus::RequestStatus statusCode;
	std::string comment;
	auto req = ParseRequest<SetInputVolumeRequest>(request, statusCode, comment);
	if (!req)
		return RequestResult::Error(statusCode, comment);

	OBSSourceAutoRelease input = AcquireInput(*req, statusCode, comment);
	if (!input)
		return RequestResult::Error(statusCode, comment);

	if (!(obs_source_get_output_flags(input) & OBS_SOURCE_AUDIO))
		return RequestResult::Error(RequestStatus::InvalidResourceState, "The specified input does not support audio.");

	const bool hasMul = req->inputVolumeMul.has_value();
	const bool hasDb = req->inputVolumeDb.has_value();

	if (hasMul && hasDb)
		return RequestResult::Error(RequestStatus::TooManyRequestFields, "You may only specify one volume field.");

	if (!hasMul && !hasDb)
		return RequestResult::Error(RequestStatus::MissingRequestField, "You must specify one volume field.");

	const float inputVolumeMul = hasMul ? static_cast<float>(req->inputVolumeMul->value())
					    : obs_db_to_mul(static_cast<float>(req->inputVolumeDb->value()));

	obs_source_set_volume(input, inputVolumeMul);

	return RequestResult::Success();
}

static RequestResult Handle(Of<GetInputAudioBalanceProc>, const Request &request)
{
	RequestStatus::RequestStatus statusCode;
	std::string comment;
	auto req = ParseRequest<GetInputAudioBalanceRequest>(request, statusCode, comment);
	if (!req)
		return RequestResult::Error(statusCode, comment);

	OBSSourceAutoRelease input = AcquireInput(*req, statusCode, comment);
	if (!input)
		return RequestResult::Error(statusCode, comment);

	if (!(obs_source_get_output_flags(input) & OBS_SOURCE_AUDIO))
		return RequestResult::Error(RequestStatus::InvalidResourceState, "The specified input does not support audio.");

	GetInputAudioBalanceResponse resp{
		.inputAudioBalance = obs_source_get_balance_value(input),
	};
	return MakeResponse(resp);
}

static RequestResult Handle(Of<SetInputAudioBalanceProc>, const Request &request)
{
	RequestStatus::RequestStatus statusCode;
	std::string comment;
	auto req = ParseRequest<SetInputAudioBalanceRequest>(request, statusCode, comment);
	if (!req)
		return RequestResult::Error(statusCode, comment);

	OBSSourceAutoRelease input = AcquireInput(*req, statusCode, comment);
	if (!input)
		return RequestResult::Error(statusCode, comment);

	if (!(obs_source_get_output_flags(input) & OBS_SOURCE_AUDIO))
		return RequestResult::Error(RequestStatus::InvalidResourceState, "The specified input does not support audio.");

	obs_source_set_balance_value(input, static_cast<float>(req->inputAudioBalance.value()));

	return RequestResult::Success();
}

static RequestResult Handle(Of<GetInputAudioSyncOffsetProc>, const Request &request)
{
	RequestStatus::RequestStatus statusCode;
	std::string comment;
	auto req = ParseRequest<GetInputAudioSyncOffsetRequest>(request, statusCode, comment);
	if (!req)
		return RequestResult::Error(statusCode, comment);

	OBSSourceAutoRelease input = AcquireInput(*req, statusCode, comment);
	if (!input)
		return RequestResult::Error(statusCode, comment);

	if (!(obs_source_get_output_flags(input) & OBS_SOURCE_AUDIO))
		return RequestResult::Error(RequestStatus::InvalidResourceState, "The specified input does not support audio.");

	GetInputAudioSyncOffsetResponse resp{
		// Offset is stored in nanoseconds in OBS.
		.inputAudioSyncOffset = obs_source_get_sync_offset(input) / 1000000,
	};
	return MakeResponse(resp);
}

static RequestResult Handle(Of<SetInputAudioSyncOffsetProc>, const Request &request)
{
	RequestStatus::RequestStatus statusCode;
	std::string comment;
	auto req = ParseRequest<SetInputAudioSyncOffsetRequest>(request, statusCode, comment);
	if (!req)
		return RequestResult::Error(statusCode, comment);

	OBSSourceAutoRelease input = AcquireInput(*req, statusCode, comment);
	if (!input)
		return RequestResult::Error(statusCode, comment);

	if (!(obs_source_get_output_flags(input) & OBS_SOURCE_AUDIO))
		return RequestResult::Error(RequestStatus::InvalidResourceState, "The specified input does not support audio.");

	obs_source_set_sync_offset(input, req->inputAudioSyncOffset.value() * 1000000);

	return RequestResult::Success();
}

static RequestResult Handle(Of<GetInputAudioMonitorTypeProc>, const Request &request)
{
	RequestStatus::RequestStatus statusCode;
	std::string comment;
	auto req = ParseRequest<GetInputAudioMonitorTypeRequest>(request, statusCode, comment);
	if (!req)
		return RequestResult::Error(statusCode, comment);

	OBSSourceAutoRelease input = AcquireInput(*req, statusCode, comment);
	if (!input)
		return RequestResult::Error(statusCode, comment);

	if (!(obs_source_get_output_flags(input) & OBS_SOURCE_AUDIO))
		return RequestResult::Error(RequestStatus::InvalidResourceState, "The specified input does not support audio.");

	GetInputAudioMonitorTypeResponse resp{
		.monitorType = Utils::Json::ToProtocolMonitoringType(obs_source_get_monitoring_type(input)),
	};
	return MakeResponse(resp);
}

static RequestResult Handle(Of<SetInputAudioMonitorTypeProc>, const Request &request)
{
	RequestStatus::RequestStatus statusCode;
	std::string comment;
	auto req = ParseRequest<SetInputAudioMonitorTypeRequest>(request, statusCode, comment);
	if (!req)
		return RequestResult::Error(statusCode, comment);

	OBSSourceAutoRelease input = AcquireInput(*req, statusCode, comment);
	if (!input)
		return RequestResult::Error(statusCode, comment);

	if (!(obs_source_get_output_flags(input) & OBS_SOURCE_AUDIO))
		return RequestResult::Error(RequestStatus::InvalidResourceState, "The specified input does not support audio.");

	if (!obs_audio_monitoring_available())
		return RequestResult::Error(RequestStatus::InvalidResourceState,
					    "Audio monitoring is not available on this platform.");

	obs_source_set_monitoring_type(input, Utils::Json::FromProtocolMonitoringType(req->monitorType));

	return RequestResult::Success();
}

static RequestResult Handle(Of<GetInputAudioTracksProc>, const Request &request)
{
	RequestStatus::RequestStatus statusCode;
	std::string comment;
	auto req = ParseRequest<GetInputAudioTracksRequest>(request, statusCode, comment);
	if (!req)
		return RequestResult::Error(statusCode, comment);

	OBSSourceAutoRelease input = AcquireInput(*req, statusCode, comment);
	if (!input)
		return RequestResult::Error(statusCode, comment);

	if (!(obs_source_get_output_flags(input) & OBS_SOURCE_AUDIO))
		return RequestResult::Error(RequestStatus::InvalidResourceState, "The specified input does not support audio.");

	uint32_t tracks = obs_source_get_audio_mixers(input);

	GetInputAudioTracksResponse resp{
		.inputAudioTracks =
			InputAudioTracks{
				.track1 = static_cast<bool>((tracks >> 0) & 1),
				.track2 = static_cast<bool>((tracks >> 1) & 1),
				.track3 = static_cast<bool>((tracks >> 2) & 1),
				.track4 = static_cast<bool>((tracks >> 3) & 1),
				.track5 = static_cast<bool>((tracks >> 4) & 1),
				.track6 = static_cast<bool>((tracks >> 5) & 1),
			},
	};
	return MakeResponse(resp);
}

static RequestResult Handle(Of<SetInputAudioTracksProc>, const Request &request)
{
	RequestStatus::RequestStatus statusCode;
	std::string comment;
	auto req = ParseRequest<SetInputAudioTracksRequest>(request, statusCode, comment);
	if (!req)
		return RequestResult::Error(statusCode, comment);

	OBSSourceAutoRelease input = AcquireInput(*req, statusCode, comment);
	if (!input)
		return RequestResult::Error(statusCode, comment);

	if (!(obs_source_get_output_flags(input) & OBS_SOURCE_AUDIO))
		return RequestResult::Error(RequestStatus::InvalidResourceState, "The specified input does not support audio.");

	const InputAudioTracksPatch &patch = req->inputAudioTracks;
	const std::array<std::optional<bool>, 6> trackValues = {
		patch.track1, patch.track2, patch.track3, patch.track4, patch.track5, patch.track6,
	};

	bool anyTrackSpecified = false;
	uint32_t mixers = obs_source_get_audio_mixers(input);
	for (uint32_t i = 0; i < 6; ++i) {
		if (!trackValues[i].has_value())
			continue;
		anyTrackSpecified = true;
		if (*trackValues[i])
			mixers |= (1U << i);
		else
			mixers &= ~(1U << i);
	}

	if (!anyTrackSpecified) {
		if (auto probe = rfl::json::read<AudioTracksObjectProbe>(request.RequestDataRaw);
		    probe && probe->inputAudioTracks.has_value() && IsRawJsonEmptyObject(probe->inputAudioTracks->str())) {
			return RequestResult::Error(RequestStatus::RequestFieldEmpty,
						    "The field value of `inputAudioTracks` must not be empty.");
		}
	}

	// Decided that checking if tracks have actually changed is unnecessary
	obs_source_set_audio_mixers(input, mixers);

	return RequestResult::Success();
}

static RequestResult Handle(Of<GetInputDeinterlaceModeProc>, const Request &request)
{
	RequestStatus::RequestStatus statusCode;
	std::string comment;
	auto req = ParseRequest<GetInputDeinterlaceModeRequest>(request, statusCode, comment);
	if (!req)
		return RequestResult::Error(statusCode, comment);

	OBSSourceAutoRelease input = AcquireInput(*req, statusCode, comment);
	if (!input)
		return RequestResult::Error(statusCode, comment);

	if (!(obs_source_get_output_flags(input) & OBS_SOURCE_ASYNC))
		return RequestResult::Error(RequestStatus::InvalidResourceState, "The specified input is not async.");

	GetInputDeinterlaceModeResponse resp{
		.inputDeinterlaceMode = Utils::Json::ToProtocolDeinterlaceMode(obs_source_get_deinterlace_mode(input)),
	};
	return MakeResponse(resp);
}

static RequestResult Handle(Of<SetInputDeinterlaceModeProc>, const Request &request)
{
	RequestStatus::RequestStatus statusCode;
	std::string comment;
	auto req = ParseRequest<SetInputDeinterlaceModeRequest>(request, statusCode, comment);
	if (!req)
		return RequestResult::Error(statusCode, comment);

	OBSSourceAutoRelease input = AcquireInput(*req, statusCode, comment);
	if (!input)
		return RequestResult::Error(statusCode, comment);

	if (!(obs_source_get_output_flags(input) & OBS_SOURCE_ASYNC))
		return RequestResult::Error(RequestStatus::InvalidResourceState, "The specified input is not async.");

	obs_source_set_deinterlace_mode(input, Utils::Json::FromProtocolDeinterlaceMode(req->inputDeinterlaceMode));

	return RequestResult::Success();
}

static RequestResult Handle(Of<GetInputDeinterlaceFieldOrderProc>, const Request &request)
{
	RequestStatus::RequestStatus statusCode;
	std::string comment;
	auto req = ParseRequest<GetInputDeinterlaceFieldOrderRequest>(request, statusCode, comment);
	if (!req)
		return RequestResult::Error(statusCode, comment);

	OBSSourceAutoRelease input = AcquireInput(*req, statusCode, comment);
	if (!input)
		return RequestResult::Error(statusCode, comment);

	if (!(obs_source_get_output_flags(input) & OBS_SOURCE_ASYNC))
		return RequestResult::Error(RequestStatus::InvalidResourceState, "The specified input is not async.");

	GetInputDeinterlaceFieldOrderResponse resp{
		.inputDeinterlaceFieldOrder =
			Utils::Json::ToProtocolDeinterlaceFieldOrder(obs_source_get_deinterlace_field_order(input)),
	};
	return MakeResponse(resp);
}

static RequestResult Handle(Of<SetInputDeinterlaceFieldOrderProc>, const Request &request)
{
	RequestStatus::RequestStatus statusCode;
	std::string comment;
	auto req = ParseRequest<SetInputDeinterlaceFieldOrderRequest>(request, statusCode, comment);
	if (!req)
		return RequestResult::Error(statusCode, comment);

	OBSSourceAutoRelease input = AcquireInput(*req, statusCode, comment);
	if (!input)
		return RequestResult::Error(statusCode, comment);

	if (!(obs_source_get_output_flags(input) & OBS_SOURCE_ASYNC))
		return RequestResult::Error(RequestStatus::InvalidResourceState, "The specified input is not async.");

	obs_source_set_deinterlace_field_order(input,
					       Utils::Json::FromProtocolDeinterlaceFieldOrder(req->inputDeinterlaceFieldOrder));

	return RequestResult::Success();
}

static RequestResult Handle(Of<GetInputPropertiesListPropertyItemsProc>, const Request &request)
{
	RequestStatus::RequestStatus statusCode;
	std::string comment;
	auto req = ParseRequest<GetInputPropertiesListPropertyItemsRequest>(request, statusCode, comment);
	if (!req)
		return RequestResult::Error(statusCode, comment);

	OBSSourceAutoRelease input = AcquireInput(*req, statusCode, comment);
	if (!input)
		return RequestResult::Error(statusCode, comment);

	OBSPropertiesAutoDestroy inputProperties = obs_source_properties(input);
	obs_property_t *property = obs_properties_get(inputProperties, req->propertyName.value().c_str());
	if (!property)
		return RequestResult::Error(RequestStatus::ResourceNotFound, "Unable to find a property by that name.");
	if (obs_property_get_type(property) != OBS_PROPERTY_LIST)
		return RequestResult::Error(RequestStatus::InvalidResourceType, "The property found is not a list.");

	GetInputPropertiesListPropertyItemsResponse resp{
		.propertyItems = Utils::Obs::ArrayHelper::GetListPropertyItems(property),
	};
	return MakeResponse(resp);
}

static RequestResult Handle(Of<PressInputPropertiesButtonProc>, const Request &request)
{
	RequestStatus::RequestStatus statusCode;
	std::string comment;
	auto req = ParseRequest<PressInputPropertiesButtonRequest>(request, statusCode, comment);
	if (!req)
		return RequestResult::Error(statusCode, comment);

	OBSSourceAutoRelease input = AcquireInput(*req, statusCode, comment);
	if (!input)
		return RequestResult::Error(statusCode, comment);

	OBSPropertiesAutoDestroy inputProperties = obs_source_properties(input);
	obs_property_t *property = obs_properties_get(inputProperties, req->propertyName.value().c_str());
	if (!property)
		return RequestResult::Error(RequestStatus::ResourceNotFound, "Unable to find a property by that name.");
	if (obs_property_get_type(property) != OBS_PROPERTY_BUTTON)
		return RequestResult::Error(RequestStatus::InvalidResourceType, "The property found is not a button.");
	if (!obs_property_enabled(property))
		return RequestResult::Error(RequestStatus::InvalidResourceState, "The property item found is not enabled.");

	obs_property_button_clicked(property, input);

	return RequestResult::Success();
}

OBS_BIND_CATEGORY(Inputs, InputsRequestProcedures)
