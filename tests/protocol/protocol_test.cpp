#include <algorithm>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <fstream>
#include <limits>
#include <optional>
#include <sstream>
#include <string>
#include <string_view>
#include <variant>
#include <vector>

#ifdef OBS_WS_HAVE_NLOHMANN_JSON
#include <nlohmann/json.hpp>
#endif

#include <rfl/introspect.hpp>
#include <rfl/json/to_schema.hpp>

#include "protocol/Catalog.h"
#include "protocol/CatalogExporter.h"
#include "protocol/Envelopes.h"
#include "protocol/Enums.h"
#include "protocol/MsgPack.h"
#include "protocol/RequestCodec.h"

#define OBS_CHECK(expr)                                                                                  \
	do {                                                                                             \
		if (!(expr)) {                                                                           \
			std::fprintf(stderr, "CHECK FAILED (%s:%d): %s\n", __FILE__, __LINE__, #expr);   \
			std::abort();                                                                    \
		}                                                                                        \
	} while (0)

using namespace ObsWebSocket::Protocol;

namespace {

template <class T>
struct DecodeOutcome {
	std::optional<T> val;
	RequestStatus::RequestStatus statusCode = RequestStatus::Success;
	std::string comment;
	std::vector<rfl::rpc::Issue> issues;

	bool ok() const noexcept { return val.has_value(); }
	const T &value() const { return *val; }
	const T *operator->() const { return &(*val); }
};

template <class T>
DecodeOutcome<T> DecodeRequest(bool hasRequestData, std::string_view raw)
{
	auto res = ParseRequestData<T>(hasRequestData, raw);
	if (auto *v = std::get_if<T>(&res)) {
		return DecodeOutcome<T>{.val = std::move(*v), .statusCode = RequestStatus::Success, .comment = {}, .issues = {}};
	}
	auto &err = std::get<MappedRequestError>(res);
	return DecodeOutcome<T>{
		.val = std::nullopt,
		.statusCode = err.statusCode,
		.comment = std::move(err.comment),
		.issues = std::move(err.issues),
	};
}

std::string ReadWholeFile(const std::string &path)
{
	std::ifstream ifs(path, std::ios::binary);
	OBS_CHECK(ifs.is_open());
	std::ostringstream oss;
	oss << ifs.rdbuf();
	return oss.str();
}

void CheckJsonMsgPackRoundtrip(const std::string &jsonWire)
{
	const auto mp = MsgPack::EncodeFromJson(jsonWire);
	OBS_CHECK(mp.has_value());
	const auto back = MsgPack::DecodeToJson(*mp);
	OBS_CHECK(back.has_value());

	const auto origG = rfl::json::read<rfl::Generic>(jsonWire);
	const auto backG = rfl::json::read<rfl::Generic>(*back);
	OBS_CHECK(origG.has_value());
	OBS_CHECK(backG.has_value());
	OBS_CHECK(rfl::json::write(*origG) == rfl::json::write(*backG));

#ifdef OBS_WS_HAVE_NLOHMANN_JSON
	const auto origNj = nlohmann::json::parse(jsonWire);
	const auto mpToNj = nlohmann::json::from_msgpack(*mp);
	OBS_CHECK(origNj == mpToNj);

	const auto njMp = nlohmann::json::to_msgpack(origNj);
	const std::string njMpStr(reinterpret_cast<const char *>(njMp.data()), njMp.size());
	const auto njMpDecoded = MsgPack::DecodeToJson(njMpStr);
	OBS_CHECK(njMpDecoded.has_value());
	OBS_CHECK(nlohmann::json::parse(*njMpDecoded) == origNj);
#endif
}

void TestProtocolJsonByteParity()
{
	const std::string exported = CatalogExport::export_catalog_json("1");
#ifdef OBS_WS_PROTOCOL_JSON_PATH
	const std::string committed = ReadWholeFile(OBS_WS_PROTOCOL_JSON_PATH);
	if (exported != committed) {
		std::fprintf(stderr, "protocol.json mismatch! exported=%zu bytes, committed=%zu bytes\n",
			     exported.size(), committed.size());
		size_t firstDiff = 0;
		const size_t n = std::min(exported.size(), committed.size());
		while (firstDiff < n && exported[firstDiff] == committed[firstDiff])
			++firstDiff;
		std::fprintf(stderr, "First differing byte at offset %zu\n", firstDiff);
		std::abort();
	}
#endif
	// Verify catalog structural counts
	const auto parsed = rfl::json::read<rfl::Generic::Object>(exported);
	OBS_CHECK(parsed.has_value());
	const auto enumsRes = parsed->get("enums");
	const auto reqsRes = parsed->get("requests");
	const auto eventsRes = parsed->get("events");
	OBS_CHECK(enumsRes.has_value() && reqsRes.has_value() && eventsRes.has_value());
	OBS_CHECK(enumsRes->to_array()->size() == 7);
	OBS_CHECK(reqsRes->to_array()->size() == 149);
	OBS_CHECK(eventsRes->to_array()->size() == 60);

	size_t totalEnumIds = 0;
	const auto enumsArr = enumsRes->to_array();
	OBS_CHECK(enumsArr.has_value());
	for (const auto &e : *enumsArr) {
		const auto eObj = e.to_object();
		OBS_CHECK(eObj.has_value());
		const auto ids = eObj->get("enumIdentifiers");
		OBS_CHECK(ids.has_value());
		const auto idsArr = ids->to_array();
		OBS_CHECK(idsArr.has_value());
		totalEnumIds += idsArr->size();
	}
	OBS_CHECK(totalEnumIds == 94);
}

void TestAllOpCodesRoundtrip()
{
	// Op 0: Hello (with and without auth)
	{
		HelloData withAuth{
			.obsStudioVersion = "31.0.2",
			.obsWebSocketVersion = "5.7.6",
			.rpcVersion = 1,
			.authentication = HelloAuthentication{.challenge = "ch==", .salt = "sa=="},
		};
		const std::string wire = EncodeEnvelope(WebSocketOpCode::Hello, withAuth);
		CheckJsonMsgPackRoundtrip(wire);
		const auto env = rfl::json::read<IncomingWireEnvelope>(wire);
		OBS_CHECK(env.has_value() && env->op->str() == "0");
		const auto inner = rfl::json::read<HelloData>(env->d->str());
		OBS_CHECK(inner.has_value() && inner->authentication.has_value());
		OBS_CHECK(inner->authentication->challenge == "ch==" && inner->authentication->salt == "sa==");

		HelloData noAuth{
			.obsStudioVersion = "31.0.2",
			.obsWebSocketVersion = "5.7.6",
			.rpcVersion = 1,
			.authentication = {},
		};
		const std::string noAuthWire = EncodeEnvelope(WebSocketOpCode::Hello, noAuth);
		OBS_CHECK(noAuthWire.find("authentication") == std::string::npos);
		CheckJsonMsgPackRoundtrip(noAuthWire);
	}

	// Op 1: Identify
	{
		IdentifyData id{
			.rpcVersion = 1,
			.authentication = std::string("authToken=="),
			.eventSubscriptions = static_cast<uint64_t>(EventSubscription::All),
		};
		const std::string wire = EncodeEnvelope(WebSocketOpCode::Identify, id);
		CheckJsonMsgPackRoundtrip(wire);
		const auto env = rfl::json::read<IncomingWireEnvelope>(wire);
		OBS_CHECK(env.has_value() && env->op->str() == "1");
		const auto parsed = rfl::json::read<IdentifyData>(env->d->str());
		OBS_CHECK(parsed.has_value() && parsed->rpcVersion == 1 && parsed->authentication == "authToken==");

		// Omittable rejects explicit null
		OBS_CHECK(!rfl::json::read<IdentifyData>(R"({"rpcVersion":1,"authentication":null})").has_value());
		OBS_CHECK(!rfl::json::read<IdentifyData>(R"({"rpcVersion":1,"eventSubscriptions":null})").has_value());
	}

	// Op 2: Identified
	{
		const std::string wire = EncodeEnvelope(WebSocketOpCode::Identified, IdentifiedData{.negotiatedRpcVersion = 1});
		CheckJsonMsgPackRoundtrip(wire);
		const auto env = rfl::json::read<IncomingWireEnvelope>(wire);
		OBS_CHECK(env.has_value() && env->op->str() == "2");
		const auto inner = rfl::json::read<IdentifiedData>(env->d->str());
		OBS_CHECK(inner.has_value() && inner->negotiatedRpcVersion == 1);
	}

	// Op 3: Reidentify
	{
		const std::string wire =
			EncodeEnvelope(WebSocketOpCode::Reidentify,
				       ReidentifyData{.eventSubscriptions = static_cast<uint64_t>(EventSubscription::Scenes)});
		CheckJsonMsgPackRoundtrip(wire);
		OBS_CHECK(!rfl::json::read<ReidentifyData>(R"({"eventSubscriptions":null})").has_value());
	}

	// Op 5: Event (with and without eventData)
	{
		EventData ev{
			.eventType = NonEmptyWireString("SceneCreated"),
			.eventIntent = static_cast<uint64_t>(EventSubscription::Scenes),
			.eventData = rfl::json::Raw::from_trusted_string(R"({"sceneName":"A","sceneUuid":"u","isGroup":false})"),
		};
		const std::string wire = EncodeEnvelope(WebSocketOpCode::Event, ev);
		CheckJsonMsgPackRoundtrip(wire);

		EventData emptyEv{
			.eventType = NonEmptyWireString("ExitStarted"),
			.eventIntent = static_cast<uint64_t>(EventSubscription::General),
			.eventData = {},
		};
		const std::string emptyWire = EncodeEnvelope(WebSocketOpCode::Event, emptyEv);
		OBS_CHECK(emptyWire.find("eventData") == std::string::npos);
		CheckJsonMsgPackRoundtrip(emptyWire);
	}

	// Op 6: Request
	{
		RequestEnvelopeData req{
			.requestType = "GetSceneList",
			.requestId = rfl::json::Raw::from_trusted_string(R"("req-1")"),
			.requestData = rfl::json::Raw::from_trusted_string(R"({"canvasUuid":"main"})"),
		};
		const std::string wire = EncodeEnvelope(WebSocketOpCode::Request, req);
		CheckJsonMsgPackRoundtrip(wire);
	}

	// Op 7: RequestResponse (with and without comment/responseData)
	{
		RequestResponseData ok{
			.requestType = "GetVersion",
			.requestId = rfl::json::Raw::from_trusted_string(R"("req-1")"),
			.requestStatus = RequestStatusPayload{.result = true, .code = 100, .comment = {}},
			.responseData = rfl::json::Raw::from_trusted_string(R"({"rpcVersion":1})"),
		};
		const std::string okWire = EncodeEnvelope(WebSocketOpCode::RequestResponse, ok);
		OBS_CHECK(okWire.find("comment") == std::string::npos);
		CheckJsonMsgPackRoundtrip(okWire);

		RequestResponseData err{
			.requestType = "CreateScene",
			.requestId = rfl::json::Raw::from_trusted_string("42"),
			.requestStatus = RequestStatusPayload{.result = false, .code = 403, .comment = std::string("empty")},
			.responseData = {},
		};
		const std::string errWire = EncodeEnvelope(WebSocketOpCode::RequestResponse, err);
		OBS_CHECK(errWire.find("responseData") == std::string::npos);
		CheckJsonMsgPackRoundtrip(errWire);
	}

	// Op 8: RequestBatch
	{
		const std::string batchWire =
			R"({"op":8,"d":{"requestId":"b-1","haltOnFailure":true,"executionType":0,"requests":[{"requestType":"GetVersion","requestId":"r-1"},{"requestType":"Sleep","requestData":{"sleepMillis":10}}]}})";
		CheckJsonMsgPackRoundtrip(batchWire);
	}

	// Op 9: RequestBatchResponse
	{
		RequestBatchResponseData batchResp{
			.requestId = rfl::json::Raw::from_trusted_string(R"("b-1")"),
			.results = {
				RequestResponseData{
					.requestType = "GetVersion",
					.requestId = rfl::json::Raw::from_trusted_string(R"("r-1")"),
					.requestStatus = RequestStatusPayload{.result = true, .code = 100, .comment = {}},
					.responseData = rfl::json::Raw::from_trusted_string(R"({"rpcVersion":1})"),
				},
			},
		};
		const std::string wire = EncodeEnvelope(WebSocketOpCode::RequestBatchResponse, batchResp);
		CheckJsonMsgPackRoundtrip(wire);
	}
}

template <class Enum>
void CheckStringEnumRoundtripAndNamesOnly()
{
	const auto wireNames = rfl::get_enum_wire_names<Enum>();
	OBS_CHECK(!wireNames.empty());
	for (const auto &[name, val] : wireNames) {
		const std::string written = rfl::json::write(val);
		OBS_CHECK(written == std::string("\"") + name + "\"");
		const auto back = rfl::json::read<Enum, rfl::EnumNamesOnly>(written);
		OBS_CHECK(back.has_value());
		OBS_CHECK(*back == val);
	}
	// rfl::EnumNamesOnly MUST reject numeric encodings for string enums
	const auto numericRejected = rfl::json::read<Enum, rfl::EnumNamesOnly>("0");
	OBS_CHECK(!numericRejected.has_value());
}

void TestAllEnums()
{
	// Published integer/bitmask enums
	OBS_CHECK(rfl::get_enum_wire_names<WebSocketOpCode::WebSocketOpCode>().size() == 9);
	OBS_CHECK(rfl::get_enum_wire_names<WebSocketCloseCode::WebSocketCloseCode>().size() == 13);
	OBS_CHECK(rfl::get_enum_wire_names<RequestStatus::RequestStatus>().size() == 34);
	OBS_CHECK(rfl::get_enum_wire_names<RequestBatchExecutionType::RequestBatchExecutionType>().size() == 4);
	OBS_CHECK(rfl::get_enum_wire_names<EventSubscription::EventSubscription>().size() == 18);

	// Published string enums
	OBS_CHECK(rfl::get_enum_wire_names<ObsMediaInputAction>().size() == 7);
	OBS_CHECK(rfl::get_enum_wire_names<ObsOutputState>().size() == 9);
	CheckStringEnumRoundtripAndNamesOnly<ObsMediaInputAction>();
	CheckStringEnumRoundtripAndNamesOnly<ObsOutputState>();

	// Internal libobs-mirror string enums
	CheckStringEnumRoundtripAndNamesOnly<ObsSourceType>();
	CheckStringEnumRoundtripAndNamesOnly<ObsMonitoringType>();
	CheckStringEnumRoundtripAndNamesOnly<ObsMediaState>();
	CheckStringEnumRoundtripAndNamesOnly<ObsBoundsType>();
	CheckStringEnumRoundtripAndNamesOnly<ObsBlendingType>();
	CheckStringEnumRoundtripAndNamesOnly<ObsBlendingMethod>();
	CheckStringEnumRoundtripAndNamesOnly<ObsDeinterlaceMode>();
	CheckStringEnumRoundtripAndNamesOnly<ObsDeinterlaceFieldOrder>();
}

void TestAll153RequestsAnd60EventsTraversal()
{
	size_t pubReqCount = 0;
	rfl::rpc::for_each_procedure<ObsApi::Procedures>([&](auto tag) {
		using Proc = typename decltype(tag)::type;
		using Traits = rfl::rpc::ProcedureTraits<Proc>;
		using Req = typename Traits::Payload;
		using Resp = typename Traits::Success;
		constexpr auto &meta = RequestContract<Proc>::meta;

		++pubReqCount;
		OBS_CHECK(!Traits::name().empty());
		OBS_CHECK(!meta.description.empty());
		OBS_CHECK(!meta.category.empty());
		OBS_CHECK(!meta.initialVersion.empty());
		OBS_CHECK(meta.complexity >= 1 && meta.complexity <= 5);

		// Response DTO serializes and roundtrips JSON <-> MsgPack (projected NamedTuple responses tested explicitly)
		if constexpr (std::is_default_constructible_v<Resp>) {
			const Resp defaultResp{};
			const std::string respJson = rfl::json::write(defaultResp);
			CheckJsonMsgPackRoundtrip(respJson);
		}

		// If request has required fields, omitted requestData must yield MissingRequestData (301)
		if constexpr (!std::is_same_v<Req, EmptyPayload>) {
			OBS_CHECK(!rfl::schema_name<Req>().empty());
			bool hasRequiredField = false;
			rfl::for_each_field<Req>([&](const auto &fd) {
				if (fd.presence == rfl::FieldPresence::Required)
					hasRequiredField = true;
			});
			if (hasRequiredField) {
				const auto decoded = DecodeRequest<Req>(false, "{}");
				OBS_CHECK(!decoded.ok());
				OBS_CHECK(decoded.statusCode == RequestStatus::MissingRequestData);
			} else {
				// All-optional request succeeds even when requestData is omitted
				const auto decoded = DecodeRequest<Req>(false, "{}");
				OBS_CHECK(decoded.ok());
				const std::string reqJson = rfl::json::write(decoded.value());
				CheckJsonMsgPackRoundtrip(reqJson);
			}
		}
	});
	OBS_CHECK(pubReqCount == 149);

	size_t privReqCount = 0;
	rfl::rpc::for_each_procedure<ObsApi::PrivateProcedures>([&](auto tag) {
		using Proc = typename decltype(tag)::type;
		using Resp = typename rfl::rpc::ProcedureTraits<Proc>::Success;
		++privReqCount;
		const Resp defaultResp{};
		CheckJsonMsgPackRoundtrip(rfl::json::write(defaultResp));
	});
	OBS_CHECK(privReqCount == 4);

	size_t eventCount = 0;
	rfl::rpc::for_each_procedure<ObsApi::Events>([&](auto tag) {
		using Ev = typename decltype(tag)::type;
		using Data = typename Ev::Data;
		constexpr auto &meta = EventContract<Ev>::meta;

		++eventCount;
		OBS_CHECK(!meta.eventType.empty());
		OBS_CHECK(!meta.description.empty());
		OBS_CHECK(!meta.eventSubscriptionName.empty());
		OBS_CHECK(!meta.category.empty());
		OBS_CHECK(meta.subscription != EventSubscription::None);

		const Data defaultData{};
		const std::string evJson = rfl::json::write(defaultData);
		CheckJsonMsgPackRoundtrip(evJson);
	});
	OBS_CHECK(eventCount == 60);
}

void TestValidationStatusesAndFieldPaths()
{
	// 301 MissingRequestData
	{
		const auto r = DecodeRequest<CreateSceneRequest>(false, "{}");
		OBS_CHECK(!r.ok() && r.statusCode == RequestStatus::MissingRequestData);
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
		CheckJsonMsgPackRoundtrip(json);
	}

	// rfl::Metadata wire renames ("1".."6") on InputAudioTracks & InputAudioTracksPatch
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

void TestMsgPackEdgeCasesAndErrors()
{
	// All numeric ranges, strings (including str8/str16/str32), arrays (array16), maps (map16), UTF-8 & escapes
	const std::string longStr(300, 'a');
	const std::string veryLongStr(70000, 'b');
	const std::string complexJson =
		std::string(R"({"nil":null,"t":true,"f":false,)") +
		R"("posFix":127,"u8":200,"u16":65000,"u32":4000000000,"u64":18446744073709551615,)" +
		R"("negFix":-32,"i8":-100,"i16":-32000,"i32":-2000000000,"i64":-9000000000000000000,)" +
		R"("dbl":3.141592653589793,"negDbl":-0.000125,"zero":0,)" +
		R"("esc":"line1\nline2\t\"quoted\"\\slash\u0001",)" +
		R"("utf8":"日本語🚀é",)" +
		R"("str8":")" + longStr + R"(",)" +
		R"("str32":")" + veryLongStr + R"(",)" +
		R"("emptyArr":[],"emptyObj":{},)" +
		R"("arr16":[0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19],)" +
		R"("map16":{"k0":0,"k1":1,"k2":2,"k3":3,"k4":4,"k5":5,"k6":6,"k7":7,"k8":8,"k9":9,"k10":10,"k11":11,"k12":12,"k13":13,"k14":14,"k15":15,"k16":16}})";
	CheckJsonMsgPackRoundtrip(complexJson);

	// Float32 MsgPack decoding (0xca + IEEE-754 big-endian 1.5f = 0x3fc00000)
	{
		const std::string f32Mp("\xca\x3f\xc0\x00\x00", 5);
		const auto decoded = MsgPack::DecodeToJson(f32Mp);
		OBS_CHECK(decoded.has_value());
		const auto val = rfl::json::read<double>(*decoded);
		OBS_CHECK(val.has_value() && std::abs(*val - 1.5) < 1e-6);
	}

	// Error cases
	OBS_CHECK(!MsgPack::DecodeToJson("").has_value());                             // empty
	OBS_CHECK(!MsgPack::DecodeToJson(std::string("\xa5" "abc", 4)).has_value());   // truncated fixstr
	OBS_CHECK(!MsgPack::DecodeToJson(std::string("\x81\x01\x02", 3)).has_value()); // non-string map key
	OBS_CHECK(!MsgPack::DecodeToJson(std::string("\xc0\xc0", 2)).has_value());     // trailing bytes
	OBS_CHECK(!MsgPack::DecodeToJson(std::string("\xc4\x01\x00", 3)).has_value()); // unsupported bin8
	OBS_CHECK(!MsgPack::DecodeToJson(std::string("\xd4\x01\x00", 3)).has_value()); // unsupported fixext1
	OBS_CHECK(!MsgPack::DecodeToJson(std::string("\xc1", 1)).has_value());         // never-used 0xc1
	OBS_CHECK(!MsgPack::EncodeFromJson("{bad json").has_value());
	OBS_CHECK(!MsgPack::EncodeFromJson("123 trailing").has_value());

	// Excessive nesting depth rejected safely without stack overflow
	std::string deepArr(300, '\x91'); // 300 nested 1-element fixarrays
	deepArr.push_back('\x00');
	OBS_CHECK(!MsgPack::DecodeToJson(deepArr).has_value());
}

template <class StructT>
void VerifyStructProseMatchesWireFields()
{
	using U = rfl::unwrap_readonly_t<std::remove_cvref_t<StructT>>;
	if constexpr (std::is_same_v<U, rfl::Nothing> || std::is_empty_v<U>)
		return;

	std::set<std::string_view> wireNames;
	std::set<std::string_view> rawNames;
	rfl::for_each_field<U>([&](const auto &fd) {
		wireNames.insert(fd.name);
		rawNames.insert(fd.raw_name);
		// Ensure default runtime introspection carries zero human prose on OBS DTOs
		OBS_CHECK(fd.description.empty());
	});

	// Verify rfl::Documentation<U, ObsCatalog> entries match real fields (by wire or C++ member name)
	constexpr auto docs = rfl::constexpr_field_docs<U, ObsDocs>();
	constexpr auto wireMeta = rfl::wire_metadata<U>();
	for (const auto &entry : docs) {
		OBS_CHECK(!entry.description.empty());
		const bool matchesWire = wireNames.count(entry.name) == 1;
		const bool matchesRaw = rawNames.count(entry.name) == 1;
		OBS_CHECK(matchesWire || matchesRaw);
		bool resolved = false;
		for (const auto wn : wireNames) {
			if (const auto d = rfl::find_field_doc(docs, wn, {}, wireMeta);
			    d.has_value() && d->description == entry.description) {
				resolved = true;
				break;
			}
		}
		OBS_CHECK(resolved);
	}

	// Verify rfl::for_each_field<U, ObsDocs> exposes every documented description
	rfl::for_each_field<U, ObsDocs>([&](const auto &fd) {
		if (const auto d = rfl::find_field_doc(docs, fd.name, fd.raw_name, wireMeta); d.has_value()) {
			OBS_CHECK(fd.description == d->description);
		}
	});
}

void TestWireVsCatalogProseSeparation()
{
	// 1. Verify the 4 wire-rename DTOs use rfl::WireMetadata (zero prose on runtime path)
	//    and resolve C++ member names in rfl::Documentation<T, ObsCatalog> through WireMetadata.
	static_assert(rfl::has_wire_metadata_v<InputAudioTracks>);
	static_assert(rfl::has_wire_metadata_v<InputAudioTracksPatch>);
	static_assert(rfl::has_wire_metadata_v<OutputFlags>);
	static_assert(rfl::has_wire_metadata_v<IncomingWireEnvelope>);
	VerifyStructProseMatchesWireFields<InputAudioTracks>();
	VerifyStructProseMatchesWireFields<InputAudioTracksPatch>();
	VerifyStructProseMatchesWireFields<OutputFlags>();
	VerifyStructProseMatchesWireFields<IncomingWireEnvelope>();

	constexpr auto trackDocs = rfl::constexpr_field_docs<InputAudioTracks, ObsDocs>();
	constexpr auto trackWire = rfl::wire_metadata<InputAudioTracks>();
	const auto t1 = rfl::find_field_doc(trackDocs, "1", "track1", trackWire);
	OBS_CHECK(t1.has_value() && t1->description == "Audio track 1 enabled");
	const auto t6 = rfl::find_field_doc(rfl::constexpr_field_docs<InputAudioTracksPatch, ObsDocs>(), "6", "track6",
					    rfl::wire_metadata<InputAudioTracksPatch>());
	OBS_CHECK(t6.has_value() && t6->description == "Audio track 6 enabled");
	const auto legacy = rfl::find_field_doc(rfl::constexpr_field_docs<IncomingWireEnvelope, ObsDocs>(), "request-type",
						"requestTypeLegacy", rfl::wire_metadata<IncomingWireEnvelope>());
	OBS_CHECK(legacy.has_value() && legacy->description == "Legacy 4.x sentinel");
	static_assert(rfl::constexpr_struct_description<KeyModifiers, ObsDocs>() ==
		      "Object containing key modifiers to apply");
	static_assert(rfl::constexpr_struct_description<CanvasVideoSettings, ObsDocs>() ==
		      "Video settings of an OBS canvas");

	// 1b. Verify reflect-cpp to_schema interop with rfl::CatalogDocs<ObsCatalog> vs runtime default
	const std::string helloSchemaDefault = rfl::json::to_schema<HelloData>();
	const std::string helloSchemaCatalog = rfl::json::to_schema<HelloData, ObsDocs>();
	OBS_CHECK(helloSchemaDefault.find("Current OBS Studio version") == std::string::npos);
	OBS_CHECK(helloSchemaCatalog.find("Current OBS Studio version") != std::string::npos);
	const std::string tracksSchemaCatalog = rfl::json::to_schema<InputAudioTracks, ObsDocs>();
	OBS_CHECK(tracksSchemaCatalog.find("\"1\"") != std::string::npos);
	OBS_CHECK(tracksSchemaCatalog.find("Audio track 1 enabled") != std::string::npos);

	// 2. Verify all 9 OpCode envelopes match wire fields and carry zero prose on runtime path
	rfl::rpc::for_each_procedure<ObsApi::OpCodeEnvelopes>([](auto tag) {
		using Env = typename decltype(tag)::type;
		VerifyStructProseMatchesWireFields<Env>();
	});

	// 3. Verify all 149 published request/response DTOs match wire fields with zero stale prose names
	rfl::rpc::for_each_procedure<ObsApi::Procedures>([](auto tag) {
		using Proc = typename decltype(tag)::type;
		using Traits = rfl::rpc::ProcedureTraits<Proc>;
		VerifyStructProseMatchesWireFields<typename Traits::Payload>();
		VerifyStructProseMatchesWireFields<typename Traits::Success>();
	});

	// 4. Verify all 60 events have identical eventType/subscription across EventRuntimeInfo and EventContract
	rfl::rpc::for_each_procedure<ObsApi::Events>([](auto tag) {
		using Ev = typename decltype(tag)::type;
		constexpr auto &rt = EventRuntimeInfo<Ev>::meta;
		constexpr auto &cat = EventContract<Ev>::meta;
		OBS_CHECK(rt.eventType == cat.eventType);
		OBS_CHECK(rt.subscription == cat.subscription);
		VerifyStructProseMatchesWireFields<typename Ev::Data>();
	});
}

void TestInputVolumeMetersGoldenWireShape()
{
	// Golden nested JSON + MsgPack wire-shape assertion for InputVolumeMeters
	// (independent of CatalogExporter and DTO deserialization roundtrip so any
	// added, removed, or renamed field inside InputVolumeMeter is caught).
	const InputVolumeMetersEventData payload{
		.inputs = {
			InputVolumeMeter{
				.inputName = "Mic/Aux",
				.inputUuid = "11111111-2222-3333-4444-555555555555",
				.inputLevelsMul = {{0.125f, 0.25f, 0.5f}, {0.0f, 0.5f, 1.0f}},
			},
			InputVolumeMeter{
				.inputName = "Desktop Audio",
				.inputUuid = "aaaaaaaa-bbbb-cccc-dddd-eeeeeeeeeeee",
				.inputLevelsMul = {},
			},
		},
	};

	const std::string expectedDataJson =
		R"({"inputs":[{"inputName":"Mic/Aux","inputUuid":"11111111-2222-3333-4444-555555555555","inputLevelsMul":[[0.125,0.25,0.5],[0.0,0.5,1.0]]},{"inputName":"Desktop Audio","inputUuid":"aaaaaaaa-bbbb-cccc-dddd-eeeeeeeeeeee","inputLevelsMul":[]}]})";

	const std::string actualDataJson = rfl::json::write(payload);
	OBS_CHECK(actualDataJson == expectedDataJson);

	// Full OpCode 5 Event envelope JSON golden check
	constexpr auto &rtMeta = EventRuntimeInfo<InputVolumeMetersEvent>::meta;
	const EventData evEnvelope{
		.eventType = NonEmptyWireString(std::string(rtMeta.eventType)),
		.eventIntent = static_cast<uint64_t>(rtMeta.subscription),
		.eventData = rfl::json::Raw::from_trusted_string(actualDataJson),
	};
	const std::string expectedEnvelopeJson =
		std::string(R"({"op":5,"d":{"eventType":"InputVolumeMeters","eventIntent":65536,"eventData":)") +
		expectedDataJson + "}}";
	const std::string actualEnvelopeJson = EncodeEnvelope(WebSocketOpCode::Event, evEnvelope);
	OBS_CHECK(actualEnvelopeJson == expectedEnvelopeJson);

	// Independent MsgPack roundtrip + structural shape check (exact keys, exact triples)
	const auto mpBytes = MsgPack::EncodeFromJson(actualEnvelopeJson);
	OBS_CHECK(mpBytes.has_value());
	const auto decodedJson = MsgPack::DecodeToJson(*mpBytes);
	OBS_CHECK(decodedJson.has_value());

	const auto parsed = rfl::json::read<rfl::Generic>(*decodedJson);
	OBS_CHECK(parsed.has_value());
	const auto rootObj = std::get<rfl::Generic::Object>(parsed->get());
	OBS_CHECK(rootObj.size() == 2);
	OBS_CHECK(std::get<int64_t>(rootObj.get("op").value().get()) == 5);

	const auto dObj = std::get<rfl::Generic::Object>(rootObj.get("d").value().get());
	OBS_CHECK(dObj.size() == 3);
	OBS_CHECK(std::get<std::string>(dObj.get("eventType").value().get()) == "InputVolumeMeters");
	OBS_CHECK(std::get<int64_t>(dObj.get("eventIntent").value().get()) == 65536);

	const auto evDataObj = std::get<rfl::Generic::Object>(dObj.get("eventData").value().get());
	OBS_CHECK(evDataObj.size() == 1);
	const auto inputsArr = std::get<rfl::Generic::Array>(evDataObj.get("inputs").value().get());
	OBS_CHECK(inputsArr.size() == 2);

	const auto getNum = [](const rfl::Generic &g) -> double {
		if (const auto *d = std::get_if<double>(&g.get()))
			return *d;
		return static_cast<double>(std::get<int64_t>(g.get()));
	};

	const auto m0 = std::get<rfl::Generic::Object>(inputsArr[0].get());
	OBS_CHECK(m0.size() == 3);
	OBS_CHECK(std::get<std::string>(m0.get("inputName").value().get()) == "Mic/Aux");
	OBS_CHECK(std::get<std::string>(m0.get("inputUuid").value().get()) == "11111111-2222-3333-4444-555555555555");
	const auto levels0 = std::get<rfl::Generic::Array>(m0.get("inputLevelsMul").value().get());
	OBS_CHECK(levels0.size() == 2);
	const auto &ch0 = std::get<rfl::Generic::Array>(levels0[0].get());
	const auto &ch1 = std::get<rfl::Generic::Array>(levels0[1].get());
	OBS_CHECK(ch0.size() == 3 && ch1.size() == 3);
	OBS_CHECK(getNum(ch0[0]) == 0.125 && getNum(ch0[1]) == 0.25 && getNum(ch0[2]) == 0.5);
	OBS_CHECK(getNum(ch1[0]) == 0.0 && getNum(ch1[1]) == 0.5 && getNum(ch1[2]) == 1.0);

	const auto m1 = std::get<rfl::Generic::Object>(inputsArr[1].get());
	OBS_CHECK(m1.size() == 3);
	OBS_CHECK(std::get<std::string>(m1.get("inputName").value().get()) == "Desktop Audio");
	OBS_CHECK(std::get<std::string>(m1.get("inputUuid").value().get()) == "aaaaaaaa-bbbb-cccc-dddd-eeeeeeeeeeee");
	const auto levels1 = std::get<rfl::Generic::Array>(m1.get("inputLevelsMul").value().get());
	OBS_CHECK(levels1.empty());
}

} // namespace

int main()
{
	TestProtocolJsonByteParity();
	TestAllOpCodesRoundtrip();
	TestAllEnums();
	TestAll153RequestsAnd60EventsTraversal();
	TestValidationStatusesAndFieldPaths();
	TestProjectionsAndPresentNullability();
	TestMsgPackEdgeCasesAndErrors();
	TestWireVsCatalogProseSeparation();
	TestInputVolumeMetersGoldenWireShape();
	std::printf("ALL protocol_test checks passed (149 published + 4 private requests, 60 events, 7 enums, 9 opcodes, MsgPack, WireMetadata/Documentation, golden VolumeMeter)!\n");
	return 0;
}
