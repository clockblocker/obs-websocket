#include "protocol_test_support.h"
#include "protocol_test_verify.h"

#include <array>
#include <optional>
#include <string>
#include <vector>

#include <rfl/Generic.hpp>
#include <rfl/NoFieldNames.hpp>
#include <rfl/Present.hpp>
#include <rfl/UnqualifiedSchemaNames.hpp>
#include <rfl/json/read.hpp>
#include <rfl/json/to_schema.hpp>
#include <rfl/json/write.hpp>

#include "protocol/RawJsonHelpers.h"
#include "protocol/events/Outputs.h"
#include "protocol/procedures/Config.h"
#include "protocol/procedures/Filters.h"
#include "protocol/procedures/General.h"
#include "protocol/procedures/Inputs.h"
#include "protocol/procedures/SceneItems.h"
#include "protocol/procedures/Scenes.h"
#include "protocol/procedures/Sources.h"
#include "protocol/procedures/Stream.h"
#include "protocol/procedures/Transitions.h"
#include "protocol/procedures/Ui.h"
#include "protocol/types/Audio.h"
#include "protocol/types/Filters.h"
#include "protocol/types/SceneItems.h"

namespace ObsWebSocket::ProtocolTest {

using namespace ObsWebSocket::Protocol;

namespace {

struct PlainObj {
	int x = 0;
};

struct WrappedStringObj {
	using ReflectionType = std::string;
	std::string value;
	WrappedStringObj() = default;
	explicit WrappedStringObj(std::string v) : value(std::move(v)) {}
	const std::string &reflection() const { return value; }
};

void TestValidationStatusesAndFieldPaths()
{
	// 301 MissingRequestData (missing, non-object, truncated, and ambiguous shapes/processors)
	{
		constexpr std::string_view kNonObjComment = "Your request data is missing or invalid (non-object)";
		const auto rMissing = DecodeRequest<CreateSceneRequest>(false, "{}");
		OBS_CHECK(!rMissing.ok() && rMissing.statusCode == RequestStatus::MissingRequestData);
		OBS_CHECK(rMissing.comment == kNonObjComment);

		const auto rOptMissing = DecodeRequest<GetInputListRequest>(false, "{}");
		OBS_CHECK(rOptMissing.ok() && !rOptMissing.value().inputKind.has_value());

		for (const std::string_view badRaw :
		     {"null", "[]", "123", "\"str\"", "true", "", "   ", "{bad", "{} extra"}) {
			const auto rReq = DecodeRequest<CreateSceneRequest>(true, badRaw);
			OBS_CHECK(!rReq.ok() && rReq.statusCode == RequestStatus::MissingRequestData);
			OBS_CHECK(rReq.comment == kNonObjComment);

			const auto rOpt = DecodeRequest<GetInputListRequest>(true, badRaw);
			OBS_CHECK(!rOpt.ok() && rOpt.statusCode == RequestStatus::MissingRequestData);
			OBS_CHECK(rOpt.comment == kNonObjComment);
		}

		// Object-only contract across custom processors and non-struct/nullable/raw shapes
		auto checkReject = [&](auto res) {
			const auto *err = std::get_if<MappedRequestError>(&res);
			OBS_CHECK(err != nullptr);
			OBS_CHECK(err->statusCode == RequestStatus::MissingRequestData);
			OBS_CHECK(err->comment == kNonObjComment);
			OBS_CHECK(!err->issues.empty() && err->issues.front().message == "Request data must be a JSON object.");
		};
		// Positive control: whitespace-wrapped JSON object accepted
		{
			const auto ok = ParseRequestData<PlainObj>(true, " { \"x\": 42 } ");
			const auto *val = std::get_if<PlainObj>(&ok);
			OBS_CHECK(val != nullptr && val->x == 42);
		}
		// Negative control + 6 ambiguous shapes/processors must all reject with 301
		checkReject(ParseRequestData<PlainObj>(true, "[42]"));
		checkReject((ParseRequestData<PlainObj, rfl::NoFieldNames>(true, "[42]")));
		checkReject(ParseRequestData<std::array<int, 1>>(true, "[42]"));
		checkReject(ParseRequestData<std::vector<int>>(true, "[42]"));
		checkReject(ParseRequestData<std::string>(true, "\"hi\""));
		checkReject(ParseRequestData<rfl::json::Raw>(true, "null"));
		checkReject(ParseRequestData<std::optional<PlainObj>>(true, "null"));
		checkReject(ParseRequestData<WrappedStringObj>(true, "\"wrapped\""));
	}
	// 300 MissingRequestField
	{
		const auto r = DecodeRequest<CreateSceneRequest>(true, R"({})");
		OBS_CHECK(!r.ok() && r.statusCode == RequestStatus::MissingRequestField);
		OBS_CHECK(r.comment.find("sceneName") != std::string::npos);
	}
	// 403 RequestFieldEmpty on NonEmptyString
	{
		const auto r = DecodeRequest<CreateSceneRequest>(true, R"({"sceneName":""})");
		OBS_CHECK(!r.ok() && r.statusCode == RequestStatus::RequestFieldEmpty);
		OBS_CHECK(r.comment.find("sceneName") != std::string::npos);
	}
	// 401 InvalidRequestFieldType on wrong scalar type
	{
		const auto r = DecodeRequest<CreateSceneRequest>(true, R"({"sceneName":123})");
		OBS_CHECK(!r.ok() && r.statusCode == RequestStatus::InvalidRequestFieldType);
		OBS_CHECK(r.comment.find("sceneName") != std::string::npos);
	}
	// 403 RequestFieldEmpty on NonEmptyRawJsonObject
	{
		const auto r = DecodeRequest<BroadcastCustomEventRequest>(true, R"({"eventData":{}})");
		OBS_CHECK(!r.ok() && r.statusCode == RequestStatus::RequestFieldEmpty);
		OBS_CHECK(r.comment.find("eventData") != std::string::npos);
	}
	// 401 InvalidRequestFieldType on NonEmptyRawJsonObject given array
	{
		const auto r = DecodeRequest<BroadcastCustomEventRequest>(true, R"({"eventData":[1,2]})");
		OBS_CHECK(!r.ok() && r.statusCode == RequestStatus::InvalidRequestFieldType);
		OBS_CHECK(r.comment.find("eventData") != std::string::npos);
	}
	// Valid BroadcastCustomEvent
	{
		const auto r = DecodeRequest<BroadcastCustomEventRequest>(true, R"({"eventData":{"hello":"world","n":1}})");
		OBS_CHECK(r.ok() && r->eventData.value().str() == R"({"hello":"world","n":1})");
	}

	// 402 RequestFieldOutOfRange boundaries
	{
		OBS_CHECK(DecodeRequest<SleepRequest>(true, R"({"sleepMillis":-1})").statusCode ==
			  RequestStatus::RequestFieldOutOfRange);
		OBS_CHECK(DecodeRequest<SleepRequest>(true, R"({"sleepMillis":0})").ok());
		OBS_CHECK(DecodeRequest<SleepRequest>(true, R"({"sleepMillis":50000})").ok());
		OBS_CHECK(DecodeRequest<SleepRequest>(true, R"({"sleepMillis":50001})").statusCode ==
			  RequestStatus::RequestFieldOutOfRange);

		OBS_CHECK(DecodeRequest<SetVideoSettingsRequest>(true, R"({"baseWidth":7})").statusCode ==
			  RequestStatus::RequestFieldOutOfRange);
		OBS_CHECK(DecodeRequest<SetVideoSettingsRequest>(true, R"({"baseWidth":8})").ok());
		OBS_CHECK(DecodeRequest<SetVideoSettingsRequest>(true, R"({"baseWidth":4096})").ok());
		OBS_CHECK(DecodeRequest<SetVideoSettingsRequest>(true, R"({"baseWidth":4097})").statusCode ==
			  RequestStatus::RequestFieldOutOfRange);

		OBS_CHECK(DecodeRequest<GetSourceScreenshotRequest>(
				  true, R"({"sourceName":"S","imageFormat":"png","imageCompressionQuality":-2})")
				  .statusCode == RequestStatus::RequestFieldOutOfRange);
		OBS_CHECK(DecodeRequest<GetSourceScreenshotRequest>(
				  true, R"({"sourceName":"S","imageFormat":"png","imageCompressionQuality":-1})")
				  .ok());
		OBS_CHECK(DecodeRequest<GetSourceScreenshotRequest>(
				  true, R"({"sourceName":"S","imageFormat":"png","imageCompressionQuality":100})")
				  .ok());
		OBS_CHECK(DecodeRequest<GetSourceScreenshotRequest>(
				  true, R"({"sourceName":"S","imageFormat":"png","imageCompressionQuality":101})")
				  .statusCode == RequestStatus::RequestFieldOutOfRange);

		OBS_CHECK(DecodeRequest<SetInputVolumeRequest>(true, R"({"inputName":"Mic","inputVolumeMul":20.1})")
				  .statusCode == RequestStatus::RequestFieldOutOfRange);
		OBS_CHECK(DecodeRequest<SetInputVolumeRequest>(true, R"({"inputName":"Mic","inputVolumeDb":-100.5})")
				  .statusCode == RequestStatus::RequestFieldOutOfRange);
		OBS_CHECK(DecodeRequest<SetInputAudioBalanceRequest>(true, R"({"inputName":"Mic","inputAudioBalance":1.5})")
				  .statusCode == RequestStatus::RequestFieldOutOfRange);
		OBS_CHECK(DecodeRequest<SetInputAudioSyncOffsetRequest>(
				  true, R"({"inputName":"Mic","inputAudioSyncOffset":-951})")
				  .statusCode == RequestStatus::RequestFieldOutOfRange);
		OBS_CHECK(DecodeRequest<SetCurrentSceneTransitionDurationRequest>(true, R"({"transitionDuration":49})")
				  .statusCode == RequestStatus::RequestFieldOutOfRange);
		OBS_CHECK(DecodeRequest<SetCurrentSceneTransitionDurationRequest>(true, R"({"transitionDuration":20001})")
				  .statusCode == RequestStatus::RequestFieldOutOfRange);
		OBS_CHECK(DecodeRequest<SetTBarPositionRequest>(true, R"({"position":-0.01})").statusCode ==
			  RequestStatus::RequestFieldOutOfRange);
		OBS_CHECK(DecodeRequest<SetSourceFilterIndexRequest>(
				  true, R"({"sourceName":"S","filterName":"F","filterIndex":8193})")
				  .statusCode == RequestStatus::RequestFieldOutOfRange);
		OBS_CHECK(DecodeRequest<OpenVideoMixProjectorRequest>(
				  true, R"({"videoMixType":"OBS_WEBSOCKET_VIDEO_MIX_TYPE_PREVIEW","monitorIndex":10})")
				  .statusCode == RequestStatus::RequestFieldOutOfRange);
	}

	// Nested field paths in validation errors
	{
		const auto badPos = DecodeRequest<SetSceneItemTransformRequest>(
			true, R"({"sceneName":"S","sceneItemId":1,"sceneItemTransform":{"positionX":90002}})");
		OBS_CHECK(!badPos.ok() && badPos.statusCode == RequestStatus::RequestFieldOutOfRange);
		OBS_CHECK(badPos.comment.find("sceneItemTransform.positionX") != std::string::npos);

		const auto badBounds = DecodeRequest<SetSceneItemTransformRequest>(
			true, R"({"sceneName":"S","sceneItemId":1,"sceneItemTransform":{"boundsType":0}})");
		OBS_CHECK(!badBounds.ok() && badBounds.statusCode == RequestStatus::InvalidRequestFieldType);
		OBS_CHECK(badBounds.comment.find("sceneItemTransform.boundsType") != std::string::npos);

		const auto badKeyMod = DecodeRequest<TriggerHotkeyByKeySequenceRequest>(
			true, R"({"keyId":"OBS_KEY_A","keyModifiers":{"shift":"yes"}})");
		OBS_CHECK(!badKeyMod.ok() && badKeyMod.statusCode == RequestStatus::InvalidRequestFieldType);
		OBS_CHECK(badKeyMod.comment.find("keyModifiers.shift") != std::string::npos);
	}

	// EnumNamesOnly rejects integers on request enum fields
	{
		const auto badMon = DecodeRequest<SetInputAudioMonitorTypeRequest>(
			true, R"({"inputName":"Mic","monitorType":1})");
		OBS_CHECK(!badMon.ok() && badMon.statusCode == RequestStatus::InvalidRequestFieldType);

		const auto okMon = DecodeRequest<SetInputAudioMonitorTypeRequest>(
			true, R"({"inputName":"Mic","monitorType":"OBS_MONITORING_TYPE_MONITOR_ONLY"})");
		OBS_CHECK(okMon.ok() && okMon->monitorType == ObsMonitoringType::OBS_MONITORING_TYPE_MONITOR_ONLY);
	}

	// Tri-state SetSceneSceneTransitionOverride
	{
		// Omitted
		const auto omitted = DecodeRequest<SetSceneSceneTransitionOverrideRequest>(true, R"({"sceneName":"S"})");
		OBS_CHECK(omitted.ok());
		OBS_CHECK(!omitted->transitionName.has_value());
		OBS_CHECK(!omitted->transitionDuration.has_value());

		// Explicit null -> clear override
		const auto cleared = DecodeRequest<SetSceneSceneTransitionOverrideRequest>(
			true, R"({"sceneName":"S","transitionName":null,"transitionDuration":null})");
		OBS_CHECK(cleared.ok());
		OBS_CHECK(cleared->transitionName.has_value() && !cleared->transitionName->has_value());
		OBS_CHECK(cleared->transitionDuration.has_value() && !cleared->transitionDuration->has_value());

		// Valid values
		const auto valid = DecodeRequest<SetSceneSceneTransitionOverrideRequest>(
			true, R"({"sceneName":"S","transitionName":"Fade","transitionDuration":300})");
		OBS_CHECK(valid.ok());
		OBS_CHECK(valid->transitionName.has_value() && valid->transitionName->has_value() &&
			  valid->transitionName->value().value() == "Fade");
		OBS_CHECK(valid->transitionDuration.has_value() && valid->transitionDuration->has_value() &&
			  valid->transitionDuration->value().value() == 300);

		// Empty string rejected with 403
		const auto emptyName = DecodeRequest<SetSceneSceneTransitionOverrideRequest>(
			true, R"({"sceneName":"S","transitionName":""})");
		OBS_CHECK(!emptyName.ok() && emptyName.statusCode == RequestStatus::RequestFieldEmpty);

		// Out-of-range duration rejected with 402
		const auto badDur = DecodeRequest<SetSceneSceneTransitionOverrideRequest>(
			true, R"({"sceneName":"S","transitionDuration":25})");
		OBS_CHECK(!badDur.ok() && badDur.statusCode == RequestStatus::RequestFieldOutOfRange);
	}

	// Special upstream semantics
	{
		// SendStreamCaption allows empty captionText
		const auto cap = DecodeRequest<SendStreamCaptionRequest>(true, R"({"captionText":""})");
		OBS_CHECK(cap.ok() && cap->captionText.empty());

		// SetProfileParameter allows omitted or null parameterValue (deletes parameter)
		const auto delOmitted = DecodeRequest<SetProfileParameterRequest>(
			true, R"({"parameterCategory":"Cat","parameterName":"Key"})");
		OBS_CHECK(delOmitted.ok() && !delOmitted->parameterValue.has_value());
		const auto delNull = DecodeRequest<SetProfileParameterRequest>(
			true, R"({"parameterCategory":"Cat","parameterName":"Key","parameterValue":null})");
		OBS_CHECK(delNull.ok() && !delNull->parameterValue.has_value());

		// SetPersistentData rejects null (upstream Request::Contains semantics) and accepts any non-null JSON value
		{
			const auto rNull = DecodeRequest<SetPersistentDataRequest>(
				true, R"({"realm":"OBS_WEBSOCKET_DATA_REALM_GLOBAL","slotName":"s","slotValue":null})");
			OBS_CHECK(!rNull.ok() && rNull.statusCode == RequestStatus::MissingRequestField);
		}
		for (const char *val : {"true", "42", "3.14", "\"abc\"", "[1,2]", "{\"k\":\"v\"}"}) {
			const std::string body =
				std::string(R"({"realm":"OBS_WEBSOCKET_DATA_REALM_GLOBAL","slotName":"s","slotValue":)") +
				val + "}";
			const auto r = DecodeRequest<SetPersistentDataRequest>(true, body);
			OBS_CHECK(r.ok() && r->slotValue.value().str() == val);
		}
	}
}

void TestProjectionsAndPresentNullability()
{
	// rfl::Extend (GetStatsResponse)
	{
		ObsStats stats{
			.cpuUsage = 12.5,
			.memoryUsage = 256.0,
			.availableDiskSpace = 50000.0,
			.activeFps = 60.0,
			.averageFrameRenderTime = 1.2,
			.renderSkippedFrames = 0,
			.renderTotalFrames = 1000,
			.outputSkippedFrames = 1,
			.outputTotalFrames = 999,
		};
		GetStatsResponse resp = rfl::extend(stats, SessionMessageCounts{
								   .webSocketSessionIncomingMessages = 10,
								   .webSocketSessionOutgoingMessages = 20,
							   });
		const std::string json = rfl::json::write(resp);
		const auto obj = rfl::json::read<rfl::Generic::Object>(json);
		OBS_CHECK(obj.has_value() && obj->size() == 11);
		OBS_CHECK(obj->get("cpuUsage").has_value());
		OBS_CHECK(obj->get("webSocketSessionIncomingMessages").has_value());
		OBS_CHECK(obj->get("webSocketSessionOutgoingMessages").has_value());
		OBS_CHECK(rfl::schema_name<GetStatsResponse>() == "GetStatsResponse");
		CheckJsonMsgPackRoundtrip(json);
	}

	// rfl::Pick (SceneItemBasic)
	{
		SceneItemEntry fullItem;
		fullItem.sceneItemId = 7;
		fullItem.sceneItemIndex = 2;
		SceneItemBasic basic = rfl::pick<"sceneItemId", "sceneItemIndex">(fullItem);
		const std::string json = rfl::json::write(basic);
		const auto obj = rfl::json::read<rfl::Generic::Object>(json);
		OBS_CHECK(obj.has_value() && obj->size() == 2);
		OBS_CHECK(obj->get("sceneItemId")->to_int().value() == 7);
		OBS_CHECK(obj->get("sceneItemIndex")->to_int().value() == 2);
		OBS_CHECK(rfl::schema_name<SceneItemBasic>() == "SceneItemBasic");
	}

	// rfl::Omit (SourceFilterDetail / GetSourceFilterResponse)
	{
		SourceFilterEntry full{
			.filterEnabled = true,
			.filterIndex = 1,
			.filterKind = "gain_filter",
			.filterName = "Gain",
			.filterSettings = MakeRawJsonObjectFromTrusted(R"({"db":3.5})"),
		};
		GetSourceFilterResponse detail = rfl::omit<"filterName">(full);
		const std::string json = rfl::json::write(detail);
		OBS_CHECK(json.find("filterName") == std::string::npos);
		OBS_CHECK(json.find("\"filterEnabled\":true") != std::string::npos);
		OBS_CHECK(json.find("\"filterKind\":\"gain_filter\"") != std::string::npos);
		OBS_CHECK(json.find("\"db\":3.5") != std::string::npos);
		OBS_CHECK(rfl::schema_name<SourceFilterDetail>() == "SourceFilterDetail");
		CheckJsonMsgPackRoundtrip(json);
	}

	// rfl::WireMetadata wire renames ("1".."6") on InputAudioTracks & InputAudioTracksPatch
	{
		InputAudioTracks tracks{.track1 = true, .track2 = false, .track3 = true, .track4 = false, .track5 = false, .track6 = true};
		const std::string json = rfl::json::write(tracks);
		OBS_CHECK(json.find("\"1\":true") != std::string::npos);
		OBS_CHECK(json.find("\"6\":true") != std::string::npos);
		OBS_CHECK(json.find("track1") == std::string::npos);
		const auto patch = rfl::json::read<InputAudioTracksPatch>(R"({"1":false,"4":true})");
		OBS_CHECK(patch.has_value());
		OBS_CHECK(patch->track1.has_value() && *patch->track1 == false);
		OBS_CHECK(!patch->track2.has_value());
		OBS_CHECK(patch->track4.has_value() && *patch->track4 == true);
	}

	// rfl::Present<std::optional<T>> always emits explicit null key
	{
		RecordStateChangedEventData ev{
			.outputActive = false,
			.outputState = OBS_WEBSOCKET_OUTPUT_STARTING,
			.outputPath = rfl::Present<std::optional<std::string>>(std::nullopt),
		};
		const std::string json = rfl::json::write(ev);
		OBS_CHECK(json.find(R"("outputPath":null)") != std::string::npos);
		CheckJsonMsgPackRoundtrip(json);

		GetSceneListResponse sl;
		const std::string slJson = rfl::json::write(sl);
		OBS_CHECK(slJson.find(R"("currentProgramSceneName":null)") != std::string::npos);
		OBS_CHECK(slJson.find(R"("currentPreviewSceneUuid":null)") != std::string::npos);
		CheckJsonMsgPackRoundtrip(slJson);
	}
}

void TestDynamicObjectSchemas()
{
	auto parseSchema = [](const std::string &s) -> rfl::Generic::Object {
		auto g = rfl::json::read<rfl::Generic>(s);
		OBS_CHECK(g.has_value());
		return std::get<rfl::Generic::Object>(g->get());
	};

	// 1. RawJsonObject -> {"type":"object","additionalProperties":{}} with zero empty allOf
	{
		const std::string raw = rfl::json::to_schema<SetInputSettingsRequest, rfl::UnqualifiedSchemaNames>();
		OBS_CHECK(raw.find("\"allOf\":[]") == std::string::npos);
		const auto root = parseSchema(raw);
		const auto defs = std::get<rfl::Generic::Object>(root.get("$defs").value().get());
		const auto req = std::get<rfl::Generic::Object>(defs.get("SetInputSettingsRequest").value().get());
		const auto props = std::get<rfl::Generic::Object>(req.get("properties").value().get());
		const auto settings = std::get<rfl::Generic::Object>(props.get("inputSettings").value().get());
		OBS_CHECK(std::get<std::string>(settings.get("type").value().get()) == "object");
		OBS_CHECK(settings.get("additionalProperties").has_value());
		OBS_CHECK(!settings.get("minProperties").has_value());
	}

	// 2. NonEmptyRawJsonObject (BroadcastCustomEventRequest) -> adds minProperties: 1, zero empty allOf
	{
		const std::string raw = rfl::json::to_schema<BroadcastCustomEventRequest, rfl::UnqualifiedSchemaNames>();
		OBS_CHECK(raw.find("\"allOf\":[]") == std::string::npos);
		const auto root = parseSchema(raw);
		const auto defs = std::get<rfl::Generic::Object>(root.get("$defs").value().get());
		const auto req = std::get<rfl::Generic::Object>(defs.get("BroadcastCustomEventRequest").value().get());
		const auto props = std::get<rfl::Generic::Object>(req.get("properties").value().get());
		const auto evData = std::get<rfl::Generic::Object>(props.get("eventData").value().get());
		OBS_CHECK(std::get<std::string>(evData.get("type").value().get()) == "object");
		OBS_CHECK(evData.get("additionalProperties").has_value());
		OBS_CHECK(std::get<int64_t>(evData.get("minProperties").value().get()) == 1);
	}

	// 3. NonNullRawJson (SetPersistentDataRequest) -> 5-branch non-null anyOf (no "null"), zero empty allOf
	{
		const std::string raw = rfl::json::to_schema<SetPersistentDataRequest, rfl::UnqualifiedSchemaNames>();
		OBS_CHECK(raw.find("\"allOf\":[]") == std::string::npos);
		const auto root = parseSchema(raw);
		const auto defs = std::get<rfl::Generic::Object>(root.get("$defs").value().get());
		const auto req = std::get<rfl::Generic::Object>(defs.get("SetPersistentDataRequest").value().get());
		const auto props = std::get<rfl::Generic::Object>(req.get("properties").value().get());
		const auto slotVal = std::get<rfl::Generic::Object>(props.get("slotValue").value().get());
		const auto anyOf = std::get<rfl::Generic::Array>(slotVal.get("anyOf").value().get());
		OBS_CHECK(anyOf.size() == 5);
		for (const auto &branch : anyOf) {
			const auto bObj = std::get<rfl::Generic::Object>(branch.get());
			OBS_CHECK(std::get<std::string>(bObj.get("type").value().get()) != "null");
		}
	}

	// 4. Optional NonNullRawJson merges {"type":"null"} cleanly into anyOf
	{
		struct OptionalNonNullProbe {
			std::optional<NonNullRawJson> slotValue;
		};
		const std::string raw = rfl::json::to_schema<OptionalNonNullProbe>();
		OBS_CHECK(raw.find("\"allOf\":[]") == std::string::npos);
		OBS_CHECK(raw.find("\"type\":\"null\"") != std::string::npos);
	}
}

} // namespace

void RunValidationAndProjectionTests()
{
	TestValidationStatusesAndFieldPaths();
	TestProjectionsAndPresentNullability();
	TestDynamicObjectSchemas();
}

} // namespace ObsWebSocket::ProtocolTest
