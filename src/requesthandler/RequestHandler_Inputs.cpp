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
#include <array>
#include <cmath>

#include <rfl/Omittable.hpp>
#include <rfl/json/Raw.hpp>

#include "RequestHandler.h"
#include "rpc/Binding.h"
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

static RpcResult<GetInputListResponse> Handle(Of<GetInputListProc>, const GetInputListRequest &req)
{
	std::string inputKind = req.inputKind.has_value() ? req.inputKind->value() : std::string{};

	return GetInputListResponse{
		.inputs = Utils::Obs::ArrayHelper::GetInputList(std::move(inputKind)),
	};
}

static RpcResult<GetInputKindListResponse> Handle(Of<GetInputKindListProc>, const GetInputKindListRequest &req)
{
	return GetInputKindListResponse{
		.inputKinds = Utils::Obs::ArrayHelper::GetInputKindList(req.unversioned.value_or(false)),
	};
}

static RpcResult<GetSpecialInputsResponse> Handle(Of<GetSpecialInputsProc>)
{
	auto getChannelName = [](uint32_t channelId) -> std::optional<std::string> {
		OBSSourceAutoRelease input = obs_get_output_source(channelId);
		if (!input)
			return std::nullopt;
		return std::string(obs_source_get_name(input));
	};

	return GetSpecialInputsResponse{
		.desktop1 = getChannelName(1),
		.desktop2 = getChannelName(2),
		.mic1 = getChannelName(3),
		.mic2 = getChannelName(4),
		.mic3 = getChannelName(5),
		.mic4 = getChannelName(6),
	};
}

static RpcResult<CreateInputResponse> Handle(Of<CreateInputProc>, const CreateInputRequest &req)
{
	auto sceneSource = TryAcquireScene(req);
	if (!sceneSource)
		return std::move(sceneSource).error();

	const std::string &inputName = req.inputName.value();
	OBSSourceAutoRelease existingInput = obs_get_source_by_name(inputName.c_str());
	if (existingInput)
		return RpcError{RequestStatus::ResourceAlreadyExists, "A source already exists by that input name."};

	const std::string &inputKind = req.inputKind.value();
	auto kinds = Utils::Obs::ArrayHelper::GetInputKindList();
	if (std::find(kinds.begin(), kinds.end(), inputKind) == kinds.end())
		return RpcError{
			RequestStatus::InvalidInputKind,
			"Your specified input kind is not supported by OBS. Check that your specified kind is properly versioned and that any necessary plugins are loaded.",
		};

	OBSDataAutoRelease inputSettings =
		req.inputSettings.has_value() ? Utils::Json::RawJsonToObsData(*req.inputSettings) : nullptr;

	OBSScene scene = obs_scene_from_source(*sceneSource);
	const bool sceneItemEnabled = req.sceneItemEnabled.value_or(true);

	// Create the input and add it as a scene item to the destination scene
	OBSSceneItemAutoRelease sceneItem =
		Utils::Obs::ActionHelper::CreateInput(inputName, inputKind, inputSettings, scene, sceneItemEnabled);
	if (!sceneItem)
		return RpcError{RequestStatus::ResourceCreationFailed, "Creation of the input or scene item failed."};

	return CreateInputResponse{
		.inputUuid = obs_source_get_uuid(obs_sceneitem_get_source(sceneItem)),
		.sceneItemId = obs_sceneitem_get_id(sceneItem),
	};
}

static RpcResult<EmptyPayload> Handle(Of<RemoveInputProc>, const RemoveInputRequest &req)
{
	auto input = TryAcquireInput(req);
	if (!input)
		return std::move(input).error();

	// Some implementations of removing sources release before remove, and some release after.
	// Releasing afterwards guarantees that we don't accidentally destroy the source before
	// remove if we happen to hold the last ref (very, very rare)
	obs_source_remove(*input);

	return {};
}

static RpcResult<EmptyPayload> Handle(Of<SetInputNameProc>, const SetInputNameRequest &req)
{
	auto input = TryAcquireInput(req);
	if (!input)
		return std::move(input).error();

	const std::string &newInputName = req.newInputName.value();

	OBSSourceAutoRelease existingSource = obs_get_source_by_name(newInputName.c_str());
	if (existingSource)
		return RpcError{RequestStatus::ResourceAlreadyExists, "A source already exists by that new input name."};

	obs_source_set_name(*input, newInputName.c_str());

	return {};
}

static RpcResult<GetInputDefaultSettingsResponse> Handle(Of<GetInputDefaultSettingsProc>,
							 const GetInputDefaultSettingsRequest &req)
{
	const std::string &inputKind = req.inputKind.value();
	auto kinds = Utils::Obs::ArrayHelper::GetInputKindList();
	if (std::find(kinds.begin(), kinds.end(), inputKind) == kinds.end())
		return RpcError{RequestStatus::InvalidInputKind};

	OBSDataAutoRelease defaultSettings = obs_get_source_defaults(inputKind.c_str());
	if (!defaultSettings)
		return RpcError{RequestStatus::InvalidInputKind};

	return GetInputDefaultSettingsResponse{
		.defaultInputSettings = Utils::Json::ObsDataToRawJson(defaultSettings, true),
	};
}

static RpcResult<GetInputSettingsResponse> Handle(Of<GetInputSettingsProc>, const GetInputSettingsRequest &req)
{
	auto input = TryAcquireInput(req);
	if (!input)
		return std::move(input).error();

	OBSDataAutoRelease inputSettings = obs_source_get_settings(*input);

	return GetInputSettingsResponse{
		.inputSettings = Utils::Json::ObsDataToRawJson(inputSettings),
		.inputKind = obs_source_get_id(*input),
	};
}

static RpcResult<EmptyPayload> Handle(Of<SetInputSettingsProc>, const SetInputSettingsRequest &req)
{
	auto input = TryAcquireInput(req);
	if (!input)
		return std::move(input).error();

	OBSDataAutoRelease newSettings = Utils::Json::RawJsonToObsData(req.inputSettings);
	if (!newSettings)
		return RpcError{RequestStatus::RequestProcessingFailed,
				"An internal data conversion operation failed. Please report this!"};

	if (req.overlay.value_or(true))
		obs_source_update(*input, newSettings);
	else
		obs_source_reset_settings(*input, newSettings);

	// Tells any open source properties windows to perform a UI refresh
	obs_source_update_properties(*input);

	return {};
}

static RpcResult<GetInputMuteResponse> Handle(Of<GetInputMuteProc>, const GetInputMuteRequest &req)
{
	auto input = TryAcquireAudioInput(req);
	if (!input)
		return std::move(input).error();

	return GetInputMuteResponse{
		.inputMuted = obs_source_muted(*input),
	};
}

static RpcResult<EmptyPayload> Handle(Of<SetInputMuteProc>, const SetInputMuteRequest &req)
{
	auto input = TryAcquireAudioInput(req);
	if (!input)
		return std::move(input).error();

	obs_source_set_muted(*input, req.inputMuted);

	return {};
}

static RpcResult<ToggleInputMuteResponse> Handle(Of<ToggleInputMuteProc>, const ToggleInputMuteRequest &req)
{
	auto input = TryAcquireAudioInput(req);
	if (!input)
		return std::move(input).error();

	const bool inputMuted = !obs_source_muted(*input);
	obs_source_set_muted(*input, inputMuted);

	return ToggleInputMuteResponse{
		.inputMuted = inputMuted,
	};
}

static RpcResult<GetInputVolumeResponse> Handle(Of<GetInputVolumeProc>, const GetInputVolumeRequest &req)
{
	auto input = TryAcquireAudioInput(req);
	if (!input)
		return std::move(input).error();

	float inputVolumeMul = obs_source_get_volume(*input);
	float inputVolumeDb = obs_mul_to_db(inputVolumeMul);
	if (inputVolumeDb == -INFINITY)
		inputVolumeDb = -100.0f;

	return GetInputVolumeResponse{
		.inputVolumeMul = inputVolumeMul,
		.inputVolumeDb = inputVolumeDb,
	};
}

static RpcResult<EmptyPayload> Handle(Of<SetInputVolumeProc>, const SetInputVolumeRequest &req)
{
	auto input = TryAcquireAudioInput(req);
	if (!input)
		return std::move(input).error();

	const bool hasMul = req.inputVolumeMul.has_value();
	const bool hasDb = req.inputVolumeDb.has_value();

	if (hasMul && hasDb)
		return RpcError{RequestStatus::TooManyRequestFields, "You may only specify one volume field."};

	if (!hasMul && !hasDb)
		return RpcError{RequestStatus::MissingRequestField, "You must specify one volume field."};

	const float inputVolumeMul = hasMul ? static_cast<float>(req.inputVolumeMul->value())
					    : obs_db_to_mul(static_cast<float>(req.inputVolumeDb->value()));

	obs_source_set_volume(*input, inputVolumeMul);

	return {};
}

static RpcResult<GetInputAudioBalanceResponse> Handle(Of<GetInputAudioBalanceProc>, const GetInputAudioBalanceRequest &req)
{
	auto input = TryAcquireAudioInput(req);
	if (!input)
		return std::move(input).error();

	return GetInputAudioBalanceResponse{
		.inputAudioBalance = obs_source_get_balance_value(*input),
	};
}

static RpcResult<EmptyPayload> Handle(Of<SetInputAudioBalanceProc>, const SetInputAudioBalanceRequest &req)
{
	auto input = TryAcquireAudioInput(req);
	if (!input)
		return std::move(input).error();

	obs_source_set_balance_value(*input, static_cast<float>(req.inputAudioBalance.value()));

	return {};
}

static RpcResult<GetInputAudioSyncOffsetResponse> Handle(Of<GetInputAudioSyncOffsetProc>,
							 const GetInputAudioSyncOffsetRequest &req)
{
	auto input = TryAcquireAudioInput(req);
	if (!input)
		return std::move(input).error();

	return GetInputAudioSyncOffsetResponse{
		// Offset is stored in nanoseconds in OBS.
		.inputAudioSyncOffset = obs_source_get_sync_offset(*input) / 1000000,
	};
}

static RpcResult<EmptyPayload> Handle(Of<SetInputAudioSyncOffsetProc>, const SetInputAudioSyncOffsetRequest &req)
{
	auto input = TryAcquireAudioInput(req);
	if (!input)
		return std::move(input).error();

	obs_source_set_sync_offset(*input, req.inputAudioSyncOffset.value() * 1000000);

	return {};
}

static RpcResult<GetInputAudioMonitorTypeResponse> Handle(Of<GetInputAudioMonitorTypeProc>,
							  const GetInputAudioMonitorTypeRequest &req)
{
	auto input = TryAcquireAudioInput(req);
	if (!input)
		return std::move(input).error();

	return GetInputAudioMonitorTypeResponse{
		.monitorType = Utils::Json::ToProtocolMonitoringType(obs_source_get_monitoring_type(*input)),
	};
}

static RpcResult<EmptyPayload> Handle(Of<SetInputAudioMonitorTypeProc>, const SetInputAudioMonitorTypeRequest &req)
{
	auto input = TryAcquireAudioInput(req);
	if (!input)
		return std::move(input).error();

	if (!obs_audio_monitoring_available())
		return RpcError{RequestStatus::InvalidResourceState, "Audio monitoring is not available on this platform."};

	obs_source_set_monitoring_type(*input, Utils::Json::FromProtocolMonitoringType(req.monitorType));

	return {};
}

static RpcResult<GetInputAudioTracksResponse> Handle(Of<GetInputAudioTracksProc>, const GetInputAudioTracksRequest &req)
{
	auto input = TryAcquireAudioInput(req);
	if (!input)
		return std::move(input).error();

	uint32_t tracks = obs_source_get_audio_mixers(*input);

	return GetInputAudioTracksResponse{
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
}

// Takes RequestContext solely to inspect `ctx.raw.RequestDataRaw` via AudioTracksObjectProbe
// when no known track keys ("1".."6") are specified, preserving OBS v5's distinction between
// empty `{}` (403 RequestFieldEmpty) and non-empty unknown-key objects (100 Success).
static RpcResult<EmptyPayload> Handle(Of<SetInputAudioTracksProc>, const SetInputAudioTracksRequest &req, const RequestContext &ctx)
{
	auto input = TryAcquireAudioInput(req);
	if (!input)
		return std::move(input).error();

	const InputAudioTracksPatch &patch = req.inputAudioTracks;
	const std::array<std::optional<bool>, 6> trackValues = {
		patch.track1, patch.track2, patch.track3, patch.track4, patch.track5, patch.track6,
	};

	bool anyTrackSpecified = false;
	uint32_t mixers = obs_source_get_audio_mixers(*input);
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
		if (auto probe = rfl::json::read<AudioTracksObjectProbe>(ctx.raw.RequestDataRaw);
		    probe && probe->inputAudioTracks.has_value() && IsRawJsonEmptyObject(probe->inputAudioTracks->str())) {
			return RpcError{RequestStatus::RequestFieldEmpty,
					"The field value of `inputAudioTracks` must not be empty."};
		}
	}

	// Decided that checking if tracks have actually changed is unnecessary
	obs_source_set_audio_mixers(*input, mixers);

	return {};
}

static RpcResult<GetInputDeinterlaceModeResponse> Handle(Of<GetInputDeinterlaceModeProc>,
							 const GetInputDeinterlaceModeRequest &req)
{
	auto input = TryAcquireAsyncInput(req);
	if (!input)
		return std::move(input).error();

	return GetInputDeinterlaceModeResponse{
		.inputDeinterlaceMode = Utils::Json::ToProtocolDeinterlaceMode(obs_source_get_deinterlace_mode(*input)),
	};
}

static RpcResult<EmptyPayload> Handle(Of<SetInputDeinterlaceModeProc>, const SetInputDeinterlaceModeRequest &req)
{
	auto input = TryAcquireAsyncInput(req);
	if (!input)
		return std::move(input).error();

	obs_source_set_deinterlace_mode(*input, Utils::Json::FromProtocolDeinterlaceMode(req.inputDeinterlaceMode));

	return {};
}

static RpcResult<GetInputDeinterlaceFieldOrderResponse> Handle(Of<GetInputDeinterlaceFieldOrderProc>,
							       const GetInputDeinterlaceFieldOrderRequest &req)
{
	auto input = TryAcquireAsyncInput(req);
	if (!input)
		return std::move(input).error();

	return GetInputDeinterlaceFieldOrderResponse{
		.inputDeinterlaceFieldOrder =
			Utils::Json::ToProtocolDeinterlaceFieldOrder(obs_source_get_deinterlace_field_order(*input)),
	};
}

static RpcResult<EmptyPayload> Handle(Of<SetInputDeinterlaceFieldOrderProc>, const SetInputDeinterlaceFieldOrderRequest &req)
{
	auto input = TryAcquireAsyncInput(req);
	if (!input)
		return std::move(input).error();

	obs_source_set_deinterlace_field_order(*input,
					       Utils::Json::FromProtocolDeinterlaceFieldOrder(req.inputDeinterlaceFieldOrder));

	return {};
}

static RpcResult<GetInputPropertiesListPropertyItemsResponse> Handle(Of<GetInputPropertiesListPropertyItemsProc>,
								     const GetInputPropertiesListPropertyItemsRequest &req)
{
	auto input = TryAcquireInput(req);
	if (!input)
		return std::move(input).error();

	OBSPropertiesAutoDestroy inputProperties = obs_source_properties(*input);
	obs_property_t *property = obs_properties_get(inputProperties, req.propertyName.value().c_str());
	if (!property)
		return RpcError{RequestStatus::ResourceNotFound, "Unable to find a property by that name."};
	if (obs_property_get_type(property) != OBS_PROPERTY_LIST)
		return RpcError{RequestStatus::InvalidResourceType, "The property found is not a list."};

	return GetInputPropertiesListPropertyItemsResponse{
		.propertyItems = Utils::Obs::ArrayHelper::GetListPropertyItems(property),
	};
}

static RpcResult<EmptyPayload> Handle(Of<PressInputPropertiesButtonProc>, const PressInputPropertiesButtonRequest &req)
{
	auto input = TryAcquireInput(req);
	if (!input)
		return std::move(input).error();

	OBSPropertiesAutoDestroy inputProperties = obs_source_properties(*input);
	obs_property_t *property = obs_properties_get(inputProperties, req.propertyName.value().c_str());
	if (!property)
		return RpcError{RequestStatus::ResourceNotFound, "Unable to find a property by that name."};
	if (obs_property_get_type(property) != OBS_PROPERTY_BUTTON)
		return RpcError{RequestStatus::InvalidResourceType, "The property found is not a button."};
	if (!obs_property_enabled(property))
		return RpcError{RequestStatus::InvalidResourceState, "The property item found is not enabled."};

	obs_property_button_clicked(property, *input);

	return {};
}

OBS_BIND_CATEGORY(Inputs, InputsRequestProcedures)
