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

#include <QMainWindow>
#include <util/config-file.h>

#include "RequestHandler.h"
#include "rpc/Binding.h"
#include "../protocol/procedures/Config.h"
#include "../utils/Json.h"
#include "../utils/Obs_ArrayHelper.h"
#include "../utils/Obs_ObjectHelper.h"
#include "../utils/Obs_StringHelper.h"

#define GLOBAL_PERSISTENT_DATA_FILE_NAME "persistent_data.json"

using namespace ObsWebSocket::Protocol;
using namespace ObsWebSocket::Rpc;

static RpcResult<std::string> ResolvePersistentDataPath(const std::string &realm)
{
	if (realm == "OBS_WEBSOCKET_DATA_REALM_GLOBAL")
		return Utils::Obs::StringHelper::GetModuleConfigPath(GLOBAL_PERSISTENT_DATA_FILE_NAME);
	if (realm == "OBS_WEBSOCKET_DATA_REALM_PROFILE")
		return Utils::Obs::StringHelper::GetCurrentProfilePath() + "/obsWebSocketPersistentData.json";
	return RpcError{RequestStatus::ResourceNotFound, "You have specified an invalid persistent data realm."};
}

static RpcResult<GetPersistentDataResponse> Handle(Of<GetPersistentDataProc>, const GetPersistentDataRequest &req)
{
	auto persistentDataPath = ResolvePersistentDataPath(req.realm.value());
	if (!persistentDataPath)
		return std::move(persistentDataPath).error();

	RpcResult<GetPersistentDataResponse> result(std::in_place);
	std::map<std::string, rfl::json::Raw> persistentData;
	if (Utils::Json::GetJsonFileContent(*persistentDataPath, persistentData)) {
		if (const auto it = persistentData.find(req.slotName.value()); it != persistentData.end())
			result->slotValue = std::move(it->second);
	}

	return result;
}

static RpcResult<EmptyPayload> Handle(Of<SetPersistentDataProc>, const SetPersistentDataRequest &req)
{
	auto persistentDataPath = ResolvePersistentDataPath(req.realm.value());
	if (!persistentDataPath)
		return std::move(persistentDataPath).error();

	std::map<std::string, rfl::json::Raw> persistentData;
	bool fileMissing = false;
	if (!Utils::Json::GetJsonFileContent(*persistentDataPath, persistentData, &fileMissing) && !fileMissing)
		return RpcError{RequestStatus::RequestProcessingFailed,
				"Unable to read existing persistent data file."};
	persistentData.insert_or_assign(req.slotName.value(), req.slotValue.value());
	if (!Utils::Json::SetJsonFileContent(*persistentDataPath, persistentData))
		return RpcError{RequestStatus::RequestProcessingFailed,
				"Unable to write persistent data. No permissions?"};

	return {};
}

static GetSceneCollectionListResponse Handle(Of<GetSceneCollectionListProc>)
{
	return GetSceneCollectionListResponse{
		.currentSceneCollectionName = Utils::Obs::StringHelper::GetCurrentSceneCollection(),
		.sceneCollections = Utils::Obs::ArrayHelper::GetSceneCollectionList(),
	};
}

static RpcResult<EmptyPayload> Handle(Of<SetCurrentSceneCollectionProc>, const SetCurrentSceneCollectionRequest &req)
{
	const std::string &sceneCollectionName = req.sceneCollectionName.value();

	auto sceneCollections = Utils::Obs::ArrayHelper::GetSceneCollectionList();
	if (std::find(sceneCollections.begin(), sceneCollections.end(), sceneCollectionName) == sceneCollections.end())
		return RpcError{RequestStatus::ResourceNotFound};

	std::string currentSceneCollectionName = Utils::Obs::StringHelper::GetCurrentSceneCollection();
	// Avoid queueing tasks if nothing will change
	if (currentSceneCollectionName != sceneCollectionName) {
		obs_queue_task(
			OBS_TASK_UI,
			[](void *param) { obs_frontend_set_current_scene_collection(static_cast<const char *>(param)); },
			(void *)sceneCollectionName.c_str(), true);
	}

	return {};
}

static RpcResult<EmptyPayload> Handle(Of<CreateSceneCollectionProc>, const CreateSceneCollectionRequest &req)
{
	const std::string &sceneCollectionName = req.sceneCollectionName.value();

	auto sceneCollections = Utils::Obs::ArrayHelper::GetSceneCollectionList();
	if (std::find(sceneCollections.begin(), sceneCollections.end(), sceneCollectionName) != sceneCollections.end())
		return RpcError{RequestStatus::ResourceAlreadyExists};

	bool success = obs_frontend_add_scene_collection(sceneCollectionName.c_str());
	if (!success)
		return RpcError{RequestStatus::ResourceCreationFailed, "Failed to create the scene collection."};

	return {};
}

static GetProfileListResponse Handle(Of<GetProfileListProc>)
{
	return GetProfileListResponse{
		.currentProfileName = Utils::Obs::StringHelper::GetCurrentProfile(),
		.profiles = Utils::Obs::ArrayHelper::GetProfileList(),
	};
}

static RpcResult<EmptyPayload> Handle(Of<SetCurrentProfileProc>, const SetCurrentProfileRequest &req)
{
	const std::string &profileName = req.profileName.value();

	auto profiles = Utils::Obs::ArrayHelper::GetProfileList();
	if (std::find(profiles.begin(), profiles.end(), profileName) == profiles.end())
		return RpcError{RequestStatus::ResourceNotFound};

	std::string currentProfileName = Utils::Obs::StringHelper::GetCurrentProfile();
	// Avoid queueing tasks if nothing will change
	if (currentProfileName != profileName) {
		obs_queue_task(
			OBS_TASK_UI, [](void *param) { obs_frontend_set_current_profile(static_cast<const char *>(param)); },
			(void *)profileName.c_str(), true);
	}

	return {};
}

static RpcResult<EmptyPayload> Handle(Of<CreateProfileProc>, const CreateProfileRequest &req)
{
	const std::string &profileName = req.profileName.value();

	auto profiles = Utils::Obs::ArrayHelper::GetProfileList();
	if (std::find(profiles.begin(), profiles.end(), profileName) != profiles.end())
		return RpcError{RequestStatus::ResourceAlreadyExists};

	obs_frontend_create_profile(profileName.c_str());

	return {};
}

static RpcResult<EmptyPayload> Handle(Of<RemoveProfileProc>, const RemoveProfileRequest &req)
{
	const std::string &profileName = req.profileName.value();

	auto profiles = Utils::Obs::ArrayHelper::GetProfileList();
	if (std::find(profiles.begin(), profiles.end(), profileName) == profiles.end())
		return RpcError{RequestStatus::ResourceNotFound};

	if (profiles.size() < 2)
		return RpcError{RequestStatus::NotEnoughResources};

	obs_frontend_delete_profile(profileName.c_str());

	return {};
}

static GetProfileParameterResponse Handle(Of<GetProfileParameterProc>, const GetProfileParameterRequest &req)
{
	const std::string &parameterCategory = req.parameterCategory.value();
	const std::string &parameterName = req.parameterName.value();

	config_t *profile = obs_frontend_get_profile_config();
	if (!profile)
		blog(LOG_ERROR, "[RequestHandler::GetProfileParameter] Profile is invalid.");

	GetProfileParameterResponse resp;
	if (config_has_default_value(profile, parameterCategory.c_str(), parameterName.c_str())) {
		const char *val = config_get_string(profile, parameterCategory.c_str(), parameterName.c_str());
		const char *defVal = config_get_default_string(profile, parameterCategory.c_str(), parameterName.c_str());
		resp.parameterValue = val ? std::optional<std::string>(val) : std::nullopt;
		resp.defaultParameterValue = defVal ? std::optional<std::string>(defVal) : std::nullopt;
	} else if (config_has_user_value(profile, parameterCategory.c_str(), parameterName.c_str())) {
		const char *val = config_get_string(profile, parameterCategory.c_str(), parameterName.c_str());
		resp.parameterValue = val ? std::optional<std::string>(val) : std::nullopt;
		resp.defaultParameterValue = std::nullopt;
	} else {
		resp.parameterValue = std::nullopt;
		resp.defaultParameterValue = std::nullopt;
	}

	return resp;
}

static RpcResult<EmptyPayload> Handle(Of<SetProfileParameterProc>, const SetProfileParameterRequest &req)
{
	const std::string &parameterCategory = req.parameterCategory.value();
	const std::string &parameterName = req.parameterName.value();

	config_t *profile = obs_frontend_get_profile_config();

	if (!req.parameterValue.has_value()) {
		if (!config_remove_value(profile, parameterCategory.c_str(), parameterName.c_str()))
			return RpcError{RequestStatus::ResourceNotFound,
					"There are no existing instances of that profile parameter."};
	} else {
		config_set_string(profile, parameterCategory.c_str(), parameterName.c_str(), req.parameterValue->c_str());
	}

	config_save(profile);

	return {};
}

static RpcResult<GetVideoSettingsResponse> Handle(Of<GetVideoSettingsProc>)
{
	OBSCanvasAutoRelease mainCanvas = obs_get_main_canvas();
	if (!mainCanvas)
		return RpcError{RequestStatus::RequestProcessingFailed, "Unable to get internal main OBS canvas."};

	return Utils::Obs::ObjectHelper::GetCanvasVideoSettings(mainCanvas);
}

static std::optional<RpcError> Handle(PrecheckOf<SetVideoSettingsProc>)
{
	if (obs_video_active())
		return RpcError{RequestStatus::OutputRunning,
				"Video settings cannot be changed while an output is active."};
	return std::nullopt;
}

static RpcResult<EmptyPayload> Handle(Of<SetVideoSettingsProc>, const SetVideoSettingsRequest &req)
{
	const bool changeFps = req.fpsNumerator.has_value() && req.fpsDenominator.has_value();
	const bool changeBaseRes = req.baseWidth.has_value() && req.baseHeight.has_value();
	const bool changeOutputRes = req.outputWidth.has_value() && req.outputHeight.has_value();

	config_t *config = obs_frontend_get_profile_config();

	if (changeFps) {
		config_set_uint(config, "Video", "FPSType", 2);
		config_set_uint(config, "Video", "FPSNum", req.fpsNumerator->value());
		config_set_uint(config, "Video", "FPSDen", req.fpsDenominator->value());
	}

	if (changeBaseRes) {
		config_set_uint(config, "Video", "BaseCX", req.baseWidth->value());
		config_set_uint(config, "Video", "BaseCY", req.baseHeight->value());
	}

	if (changeOutputRes) {
		config_set_uint(config, "Video", "OutputCX", req.outputWidth->value());
		config_set_uint(config, "Video", "OutputCY", req.outputHeight->value());
	}

	if (changeFps || changeBaseRes || changeOutputRes) {
		config_save_safe(config, "tmp", nullptr);
		obs_frontend_reset_video();
		return {};
	}

	return RpcError{RequestStatus::MissingRequestField, "You must specify at least one video-changing pair."};
}

static GetStreamServiceSettingsResponse Handle(Of<GetStreamServiceSettingsProc>)
{
	OBSService service = obs_frontend_get_streaming_service();
	OBSDataAutoRelease serviceSettings = obs_service_get_settings(service);

	return GetStreamServiceSettingsResponse{
		.streamServiceType = obs_service_get_type(service),
		.streamServiceSettings = Utils::Json::ObsDataToRawJson(serviceSettings, true),
	};
}

static std::optional<RpcError> Handle(PrecheckOf<SetStreamServiceSettingsProc>)
{
	if (obs_frontend_streaming_active())
		return RpcError{RequestStatus::OutputRunning,
				"You cannot change stream service settings while streaming."};
	return std::nullopt;
}

static RpcResult<EmptyPayload> Handle(Of<SetStreamServiceSettingsProc>, const SetStreamServiceSettingsRequest &req)
{
	OBSService currentStreamService = obs_frontend_get_streaming_service();

	std::string streamServiceType = obs_service_get_type(currentStreamService);
	const std::string &requestedStreamServiceType = req.streamServiceType.value();
	OBSDataAutoRelease requestedStreamServiceSettings = Utils::Json::RawJsonToObsData(req.streamServiceSettings);

	// Don't create a new service if the current service is the same type.
	if (streamServiceType == requestedStreamServiceType) {
		OBSDataAutoRelease currentStreamServiceSettings = obs_service_get_settings(currentStreamService);

		// TODO: Add `overlay` field
		OBSDataAutoRelease newStreamServiceSettings = obs_data_create();
		obs_data_apply(newStreamServiceSettings, currentStreamServiceSettings);
		obs_data_apply(newStreamServiceSettings, requestedStreamServiceSettings);

		obs_service_update(currentStreamService, newStreamServiceSettings);
	} else {
		OBSServiceAutoRelease newStreamService = obs_service_create(requestedStreamServiceType.c_str(),
									    "obs_websocket_custom_service",
									    requestedStreamServiceSettings, nullptr);
		// TODO: Check service type here, instead of relying on service creation to fail.
		if (!newStreamService)
			return RpcError{
				RequestStatus::ResourceCreationFailed,
				"Failed to create the stream service with the requested streamServiceType. It may be an invalid type."};

		obs_frontend_set_streaming_service(newStreamService);
	}

	obs_frontend_save_streaming_service();

	return {};
}

static GetRecordDirectoryResponse Handle(Of<GetRecordDirectoryProc>)
{
	return GetRecordDirectoryResponse{
		.recordDirectory = Utils::Obs::StringHelper::GetCurrentRecordOutputPath(),
	};
}

static std::optional<RpcError> Handle(PrecheckOf<SetRecordDirectoryProc>)
{
	if (obs_frontend_recording_active())
		return RpcError{RequestStatus::OutputRunning};
	return std::nullopt;
}

static EmptyPayload Handle(Of<SetRecordDirectoryProc>, const SetRecordDirectoryRequest &req)
{
	const std::string &recordDirectory = req.recordDirectory.value();

	config_t *config = obs_frontend_get_profile_config();
	config_set_string(config, "AdvOut", "RecFilePath", recordDirectory.c_str());
	config_set_string(config, "SimpleOutput", "FilePath", recordDirectory.c_str());
	config_save(config);

	return {};
}

OBS_BIND_CATEGORY(Config, ConfigRequestProcedures)
