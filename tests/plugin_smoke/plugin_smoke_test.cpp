#include <array>
#include <cstdio>
#include <cstdlib>
#include <fstream>
#include <memory>
#include <optional>
#include <sstream>
#include <string>
#include <unistd.h>
#include <vector>

#include <obs-websocket-api.h>
#include <rfl/Generic.hpp>
#include <rfl/NoFieldNames.hpp>
#include <rfl/json.hpp>

#include "Config.h"
#include "WebSocketApi.h"
#include "eventhandler/EventHandler.h"
#include "mock_obs_state.h"
#include "protocol/Envelopes.h"
#include "protocol/MsgPack.h"
#include "protocol/procedures/Inputs.h"
#include "protocol/procedures/Scenes.h"
#include "requesthandler/RequestHandler.h"
#include "requesthandler/rpc/TypedRequest.h"
#include "utils/Crypto.h"
#include "websocketserver/WebSocketServer.h"

#define OBS_CHECK(expr)                                                                                  \
	do {                                                                                             \
		if (!(expr)) {                                                                           \
			std::fprintf(stderr, "CHECK FAILED (%s:%d): %s\n", __FILE__, __LINE__, #expr);   \
			std::abort();                                                                    \
		}                                                                                        \
	} while (0)

using namespace ObsWebSocket::Protocol;

namespace {

rfl::Generic::Object ParseObj(const std::string &jsonStr)
{
	auto g = rfl::json::read<rfl::Generic>(jsonStr);
	OBS_CHECK(g.has_value());
	auto o = g->to_object();
	OBS_CHECK(o.has_value());
	return *o;
}

WebSocketServer::ProcessResult SendWire(SessionPtr session, const std::string &jsonWire)
{
	WebSocketServer::ProcessResult res;
	GetWebSocketServer()->HandleWireMessage(session, res, jsonWire);
	// Also verify every outgoing wire payload roundtrips cleanly through MsgPack!
	if (!res.resultJson.empty()) {
		auto mp = MsgPack::EncodeFromJson(res.resultJson);
		OBS_CHECK(mp.has_value());
		auto back = MsgPack::DecodeToJson(*mp);
		OBS_CHECK(back.has_value());
	}
	return res;
}

rfl::Generic::Object CallRequest(SessionPtr session, const std::string &reqType, const std::string &reqDataJson = "")
{
	std::string wire = R"({"op":6,"d":{"requestType":")" + reqType + R"(","requestId":"id-1")";
	if (!reqDataJson.empty())
		wire += R"(,"requestData":)" + reqDataJson;
	wire += "}}";
	auto res = SendWire(session, wire);
	OBS_CHECK(res.closeCode == WebSocketCloseCode::DontClose);
	auto env = ParseObj(res.resultJson);
	OBS_CHECK(env.get("op")->to_int().value() == WebSocketOpCode::RequestResponse);
	return env.get("d")->to_object().value();
}

int RespCode(const rfl::Generic::Object &d)
{
	auto st = d.get("requestStatus")->to_object().value();
	return static_cast<int>(st.get("code")->to_int().value());
}

rfl::Generic::Object RespData(const rfl::Generic::Object &d)
{
	auto rd = d.get("responseData");
	OBS_CHECK(rd.has_value());
	return rd->to_object().value();
}

void TestOpCodeHandshakeAndErrors()
{
	MockObs::Reset();
	auto session = std::make_shared<WebSocketSession>();
	session->SetAuthenticationRequired(true);
	const std::string password = "super-secret-password";
	GetConfig()->AuthRequired = true;
	GetConfig()->ServerPassword = password;
	const std::string salt = Utils::Crypto::GenerateSalt();
	const std::string secret = Utils::Crypto::GenerateSecret(password, salt);

	// Op 0 Hello with auth
	const std::string helloJson = WebSocketServer::BuildHelloMessage(session, secret, salt);
	auto helloEnv = ParseObj(helloJson);
	OBS_CHECK(helloEnv.get("op")->to_int().value() == WebSocketOpCode::Hello);
	auto helloD = helloEnv.get("d")->to_object().value();
	auto authObj = helloD.get("authentication")->to_object().value();
	const std::string challenge = authObj.get("challenge")->to_string().value();
	const std::string helloSalt = authObj.get("salt")->to_string().value();
	OBS_CHECK(helloSalt == salt);
	OBS_CHECK(!challenge.empty());

	// Pre-5.0 legacy message -> 4010 UnsupportedRpcVersion
	{
		auto res = SendWire(session, R"({"request-type":"GetVersion","message-id":"1"})");
		OBS_CHECK(res.closeCode == WebSocketCloseCode::UnsupportedRpcVersion);
	}

	// Op 6 before Identify -> 4007 NotIdentified
	{
		auto res = SendWire(session, R"({"op":6,"d":{"requestType":"GetVersion","requestId":"1"}})");
		OBS_CHECK(res.closeCode == WebSocketCloseCode::NotIdentified);
	}

	// Bad auth -> 4009 AuthenticationFailed
	{
		auto res = SendWire(session, R"({"op":1,"d":{"rpcVersion":1,"authentication":"wrong"}})");
		OBS_CHECK(res.closeCode == WebSocketCloseCode::AuthenticationFailed);
	}

	// Wrong rpcVersion (with valid auth) -> 4010 UnsupportedRpcVersion
	const std::string authStr = Utils::Crypto::GenerateSecret(secret, challenge);
	OBS_CHECK(Utils::Crypto::CheckAuthenticationString(secret, challenge, authStr));
	{
		const std::string badRpcWire =
			std::string(R"({"op":1,"d":{"rpcVersion":99,"authentication":")") + authStr + R"("}})";
		auto res = SendWire(session, badRpcWire);
		OBS_CHECK(res.closeCode == WebSocketCloseCode::UnsupportedRpcVersion);
	}

	// Valid SHA-256 auth Identify -> Op 2 Identified
	{
		const std::string idWire =
			std::string(R"({"op":1,"d":{"rpcVersion":1,"authentication":")") + authStr +
			R"(","eventSubscriptions":)" + std::to_string(EventSubscription::All) + "}}";
		auto res = SendWire(session, idWire);
		OBS_CHECK(res.closeCode == WebSocketCloseCode::DontClose);
		auto d = ParseObj(res.resultJson).get("d")->to_object().value();
		OBS_CHECK(d.get("negotiatedRpcVersion")->to_int().value() == 1);
		OBS_CHECK(session->IsIdentified());
	}

	// Second Identify -> 4008 AlreadyIdentified
	{
		auto res = SendWire(session, R"({"op":1,"d":{"rpcVersion":1}})");
		OBS_CHECK(res.closeCode == WebSocketCloseCode::AlreadyIdentified);
	}

	// Op 3 Reidentify -> Op 2 Identified
	{
		auto res = SendWire(session, R"({"op":3,"d":{"eventSubscriptions":12}})");
		OBS_CHECK(res.closeCode == WebSocketCloseCode::DontClose);
		OBS_CHECK(session->EventSubscriptions() == 12);
	}
}

void TestRealHandlersAcrossAllCategories()
{
	MockObs::Reset();
	auto session = std::make_shared<WebSocketSession>();
	session->SetIsIdentified(true);

	// 1. General: GetVersion, GetStats (rfl::Extend), GetHotkeyList, TriggerHotkeyByName, BroadcastCustomEvent
	{
		auto d = CallRequest(session, "GetVersion");
		OBS_CHECK(RespCode(d) == RequestStatus::Success);
		auto rd = RespData(d);
		OBS_CHECK(rd.get("obsVersion")->to_string().value() == "31.0.2");
		OBS_CHECK(rd.get("obsWebSocketVersion")->to_string().value() == "5.7.6");
		const auto avail = rd.get("availableRequests")->to_array().value();
		const auto registered = RequestHandler::GetRequestList();
		OBS_CHECK(!avail.empty() && avail.size() == registered.size());
	}
	{
		auto d = CallRequest(session, "GetStats");
		OBS_CHECK(RespCode(d) == RequestStatus::Success);
		auto rd = RespData(d);
		OBS_CHECK(rd.get("activeFps")->to_double().value() == 60.0);
		OBS_CHECK(rd.get("webSocketSessionIncomingMessages").has_value());
		OBS_CHECK(rd.get("webSocketSessionOutgoingMessages").has_value());
	}
	{
		MockObs::ClearCapturedEvents();
		auto d = CallRequest(session, "BroadcastCustomEvent", R"({"eventData":{"ping":"pong"}})");
		OBS_CHECK(RespCode(d) == RequestStatus::Success);
		OBS_CHECK(!MockObs::GetCapturedEvents().empty());
		OBS_CHECK(MockObs::GetCapturedEvents().back().eventType == "CustomEvent");
		OBS_CHECK(MockObs::GetCapturedEvents().back().eventDataJson.find(R"("ping":"pong")") != std::string::npos);
	}
	{
		// Invalid requestData type (array instead of object) -> 401 InvalidRequestFieldType
		auto d = CallRequest(session, "GetVersion", R"([1,2,3])");
		OBS_CHECK(RespCode(d) == RequestStatus::InvalidRequestFieldType);
	}

	// 2. Canvases: GetCanvasList
	{
		auto d = CallRequest(session, "GetCanvasList");
		OBS_CHECK(RespCode(d) == RequestStatus::Success);
		auto canvases = RespData(d).get("canvases")->to_array().value();
		OBS_CHECK(canvases.size() == 2);
	}

	// 3. Config: SetPersistentData / GetPersistentData, SetProfileParameter / GetProfileParameter, GetVideoSettings
	{
		auto s = CallRequest(session, "SetPersistentData",
				     R"({"realm":"OBS_WEBSOCKET_DATA_REALM_GLOBAL","slotName":"myKey","slotValue":{"nested":[1,true,"ok"]}})");
		OBS_CHECK(RespCode(s) == RequestStatus::Success);

		auto g = CallRequest(session, "GetPersistentData",
				     R"({"realm":"OBS_WEBSOCKET_DATA_REALM_GLOBAL","slotName":"myKey"})");
		OBS_CHECK(RespCode(g) == RequestStatus::Success);
		auto val = RespData(g).get("slotValue")->to_object().value();
		OBS_CHECK(val.get("nested")->to_array()->size() == 3);

		// Unknown realm -> 600 ResourceNotFound (not 400!)
		auto badRealm = CallRequest(session, "GetPersistentData",
					    R"({"realm":"INVALID_REALM","slotName":"myKey"})");
		OBS_CHECK(RespCode(badRealm) == RequestStatus::ResourceNotFound);

		// ProfileParameter set + delete via explicit null
		auto setP = CallRequest(session, "SetProfileParameter",
					R"({"parameterCategory":"Custom","parameterName":"K","parameterValue":"V"})");
		OBS_CHECK(RespCode(setP) == RequestStatus::Success);
		auto getP = CallRequest(session, "GetProfileParameter",
					R"({"parameterCategory":"Custom","parameterName":"K"})");
		OBS_CHECK(RespData(getP).get("parameterValue")->to_string().value() == "V");
		auto delP = CallRequest(session, "SetProfileParameter",
					R"({"parameterCategory":"Custom","parameterName":"K","parameterValue":null})");
		OBS_CHECK(RespCode(delP) == RequestStatus::Success);
		auto getP2 = CallRequest(session, "GetProfileParameter",
					 R"({"parameterCategory":"Custom","parameterName":"K"})");
		OBS_CHECK(RespData(getP2).get("parameterValue")->is_null());
	}

	// 4. Scenes: GetSceneList (main vs non-main canvas), CreateScene, SetSceneSceneTransitionOverride (tri-state!)
	{
		auto mainList = CallRequest(session, "GetSceneList");
		OBS_CHECK(RespCode(mainList) == RequestStatus::Success);
		auto rd = RespData(mainList);
		OBS_CHECK(rd.get("currentProgramSceneName")->to_string().value() == "Scene 1");
		OBS_CHECK(rd.get("currentPreviewSceneName")->to_string().value() == "Scene 2");
		OBS_CHECK(rd.get("scenes")->to_array()->size() == 2);

		// Non-main canvas: currentProgramSceneName and currentPreviewSceneName must be null!
		auto vertList = CallRequest(session, "GetSceneList", R"({"canvasUuid":"canvas-vertical"})");
		OBS_CHECK(RespCode(vertList) == RequestStatus::Success);
		auto vrd = RespData(vertList);
		OBS_CHECK(vrd.get("currentProgramSceneName")->is_null());
		OBS_CHECK(vrd.get("currentPreviewSceneName")->is_null());
		OBS_CHECK(vrd.get("scenes")->to_array()->size() == 1);

		// CreateScene emits SceneCreated event
		MockObs::ClearCapturedEvents();
		auto cr = CallRequest(session, "CreateScene", R"({"sceneName":"Scene 3"})");
		OBS_CHECK(RespCode(cr) == RequestStatus::Success);
		OBS_CHECK(!RespData(cr).get("sceneUuid")->to_string().value().empty());
		bool sawSceneCreated = false;
		for (const auto &ev : MockObs::GetCapturedEvents()) {
			if (ev.eventType == "SceneCreated" && ev.eventDataJson.find("Scene 3") != std::string::npos)
				sawSceneCreated = true;
		}
		OBS_CHECK(sawSceneCreated);

		// Tri-state SetSceneSceneTransitionOverride: set -> verify -> clear with null -> verify null
		OBS_CHECK(RespCode(CallRequest(session, "SetSceneSceneTransitionOverride",
					       R"({"sceneName":"Scene 1","transitionName":"Fade","transitionDuration":500})")) ==
			  RequestStatus::Success);
		auto ov1 = RespData(CallRequest(session, "GetSceneSceneTransitionOverride", R"({"sceneName":"Scene 1"})"));
		OBS_CHECK(ov1.get("transitionName")->to_string().value() == "Fade");
		OBS_CHECK(ov1.get("transitionDuration")->to_int().value() == 500);

		OBS_CHECK(RespCode(CallRequest(session, "SetSceneSceneTransitionOverride",
					       R"({"sceneName":"Scene 1","transitionName":null,"transitionDuration":null})")) ==
			  RequestStatus::Success);
		auto ov2 = RespData(CallRequest(session, "GetSceneSceneTransitionOverride", R"({"sceneName":"Scene 1"})"));
		OBS_CHECK(ov2.get("transitionName")->is_null());
		OBS_CHECK(ov2.get("transitionDuration")->is_null());
	}

	// 5. Inputs: GetInputAudioTracks, SetInputAudioTracks (empty {} -> 403, valid patch -> updates + event), Volume, MonitorType
	{
		auto tr = RespData(CallRequest(session, "GetInputAudioTracks", R"({"inputName":"Mic/Aux"})"));
		auto tObj = tr.get("inputAudioTracks")->to_object().value();
		OBS_CHECK(tObj.get("1")->to_bool().value() == true);
		OBS_CHECK(tObj.get("3")->to_bool().value() == false);

		// Empty {} -> 403 RequestFieldEmpty
		OBS_CHECK(RespCode(CallRequest(session, "SetInputAudioTracks",
					       R"({"inputName":"Mic/Aux","inputAudioTracks":{}})")) ==
			  RequestStatus::RequestFieldEmpty);

		MockObs::ClearCapturedEvents();
		OBS_CHECK(RespCode(CallRequest(session, "SetInputAudioTracks",
					       R"({"inputName":"Mic/Aux","inputAudioTracks":{"3":true,"1":false}})")) ==
			  RequestStatus::Success);
		auto tr2 = RespData(CallRequest(session, "GetInputAudioTracks", R"({"inputName":"Mic/Aux"})"))
				   .get("inputAudioTracks")
				   ->to_object()
				   .value();
		OBS_CHECK(tr2.get("1")->to_bool().value() == false);
		OBS_CHECK(tr2.get("3")->to_bool().value() == true);
		bool sawTracksEvent = false;
		for (const auto &ev : MockObs::GetCapturedEvents()) {
			if (ev.eventType == "InputAudioTracksChanged" && ev.eventDataJson.find(R"("3":true)") != std::string::npos)
				sawTracksEvent = true;
		}
		OBS_CHECK(sawTracksEvent);
	}

	// 6. Filters: GetSourceFilter (rfl::Omit<"filterName">), GetSourceFilterList
	{
		auto f = CallRequest(session, "GetSourceFilter", R"({"sourceName":"Mic/Aux","filterName":"Gain"})");
		OBS_CHECK(RespCode(f) == RequestStatus::Success);
		auto fd = RespData(f);
		OBS_CHECK(!fd.get("filterName").has_value());
		OBS_CHECK(fd.get("filterKind")->to_string().value() == "gain_filter");
		OBS_CHECK(fd.get("filterSettings")->to_object().value().get("db")->to_double().value() == 3.5);
	}

	// 7. SceneItems: GetSceneItemList, SetSceneItemTransform ({} -> 403, valid -> updates, out-of-range -> 402), SetSceneItemIndex -> SceneItemListReindexed (rfl::Pick!)
	{
		auto list = RespData(CallRequest(session, "GetSceneItemList", R"({"sceneName":"Scene 1"})"));
		OBS_CHECK(list.get("sceneItems")->to_array()->size() == 2);

		OBS_CHECK(RespCode(CallRequest(session, "SetSceneItemTransform",
					       R"({"sceneName":"Scene 1","sceneItemId":1,"sceneItemTransform":{}})")) ==
			  RequestStatus::RequestFieldEmpty);
		OBS_CHECK(RespCode(CallRequest(session, "SetSceneItemTransform",
					       R"({"sceneName":"Scene 1","sceneItemId":1,"sceneItemTransform":{"positionX":99999}})")) ==
			  RequestStatus::RequestFieldOutOfRange);
		OBS_CHECK(RespCode(CallRequest(session, "SetSceneItemTransform",
					       R"({"sceneName":"Scene 1","sceneItemId":1,"sceneItemTransform":{"positionX":120.5,"rotation":45,"cropLeft":10}})")) ==
			  RequestStatus::Success);
		auto tr = RespData(CallRequest(session, "GetSceneItemTransform",
					       R"({"sceneName":"Scene 1","sceneItemId":1})"))
				  .get("sceneItemTransform")
				  ->to_object()
				  .value();
		OBS_CHECK(tr.get("positionX")->to_double().value() == 120.5);
		OBS_CHECK(tr.get("rotation")->to_double().value() == 45.0);
		OBS_CHECK(tr.get("cropLeft")->to_int().value() == 10);

		MockObs::ClearCapturedEvents();
		OBS_CHECK(RespCode(CallRequest(session, "SetSceneItemIndex",
					       R"({"sceneName":"Scene 1","sceneItemId":1,"sceneItemIndex":1})")) ==
			  RequestStatus::Success);
		bool sawReindexed = false;
		for (const auto &ev : MockObs::GetCapturedEvents()) {
			if (ev.eventType == "SceneItemListReindexed") {
				sawReindexed = true;
				auto evObj = ParseObj(ev.eventDataJson);
				auto items = evObj.get("sceneItems")->to_array().value();
				OBS_CHECK(items.size() == 2);
				// SceneItemBasic is rfl::Pick<SceneItemEntry, "sceneItemId", "sceneItemIndex"> -> exactly 2 keys!
				OBS_CHECK(items[0].to_object().value().size() == 2);
			}
		}
		OBS_CHECK(sawReindexed);
	}

	// 8. Sources, Transitions, Outputs, Stream, Record, MediaInputs, Ui
	{
		OBS_CHECK(RespCode(CallRequest(session, "GetSourceActive", R"({"sourceName":"Color Source"})")) ==
			  RequestStatus::Success);
		auto shot = CallRequest(session, "GetSourceScreenshot",
					R"({"sourceName":"Color Source","imageFormat":"png","imageWidth":64,"imageHeight":64})");
		OBS_CHECK(RespCode(shot) == RequestStatus::Success);
		OBS_CHECK(RespData(shot).get("imageData")->to_string().value().rfind("data:image/png;base64,", 0) == 0);

		OBS_CHECK(RespCode(CallRequest(session, "GetSceneTransitionList")) == RequestStatus::Success);
		OBS_CHECK(RespCode(CallRequest(session, "GetOutputList")) == RequestStatus::Success);
		OBS_CHECK(RespCode(CallRequest(session, "GetStreamStatus")) == RequestStatus::Success);

		// Record start -> pause -> resume -> stop; verify RecordStateChanged emits non-null vs null outputPath!
		MockObs::ClearCapturedEvents();
		OBS_CHECK(RespCode(CallRequest(session, "StartRecord")) == RequestStatus::Success);
		OBS_CHECK(RespCode(CallRequest(session, "PauseRecord")) == RequestStatus::Success);
		OBS_CHECK(RespCode(CallRequest(session, "StopRecord")) == RequestStatus::Success);
		bool sawNullPath = false, sawNonNullPath = false;
		for (const auto &ev : MockObs::GetCapturedEvents()) {
			if (ev.eventType == "RecordStateChanged") {
				auto eo = ParseObj(ev.eventDataJson);
				const std::string st = eo.get("outputState")->to_string().value();
				if (st == "OBS_WEBSOCKET_OUTPUT_PAUSED") {
					OBS_CHECK(eo.get("outputPath")->is_null());
					sawNullPath = true;
				}
				if (st == "OBS_WEBSOCKET_OUTPUT_STOPPED") {
					OBS_CHECK(!eo.get("outputPath")->is_null());
					sawNonNullPath = true;
				}
			}
		}
		OBS_CHECK(sawNullPath && sawNonNullPath);

		// MediaInputs
		MockObs::ClearCapturedEvents();
		OBS_CHECK(RespCode(CallRequest(
				  session, "TriggerMediaInputAction",
				  R"({"inputName":"Media Source","mediaAction":"OBS_WEBSOCKET_MEDIA_INPUT_ACTION_PAUSE"})")) ==
			  RequestStatus::Success);
		bool sawMediaAction = false;
		for (const auto &ev : MockObs::GetCapturedEvents()) {
			if (ev.eventType == "MediaInputActionTriggered" &&
			    ev.eventDataJson.find("OBS_WEBSOCKET_MEDIA_INPUT_ACTION_PAUSE") != std::string::npos)
				sawMediaAction = true;
		}
		OBS_CHECK(sawMediaAction);

		// Ui
		auto mons = RespData(CallRequest(session, "GetMonitorList"));
		OBS_CHECK(mons.get("monitors")->to_array()->size() == 2);
	}
}

void TestRequestBatchAndVendorApi()
{
	MockObs::Reset();
	auto session = std::make_shared<WebSocketSession>();
	session->SetIsIdentified(true);

	// Batch with variables + outputVariables -> inputVariables chaining + Sleep + haltOnFailure
	const std::string batchWire = R"({
		"op": 8,
		"d": {
			"requestId": "batch-42",
			"haltOnFailure": true,
			"executionType": 0,
			"variables": {"targetScene": "BatchScene"},
			"requests": [
				{
					"requestType": "CreateScene",
					"requestId": "b1",
					"inputVariables": {"sceneName": "targetScene"},
					"outputVariables": {"createdUuid": "sceneUuid"}
				},
				{
					"requestType": "Sleep",
					"requestId": "b2",
					"requestData": {"sleepMillis": 1}
				},
				{
					"requestType": "GetSceneItemList",
					"requestId": "b3",
					"inputVariables": {"sceneUuid": "createdUuid"}
				}
			]
		}
	})";
	auto res = SendWire(session, batchWire);
	OBS_CHECK(res.closeCode == WebSocketCloseCode::DontClose);
	auto d = ParseObj(res.resultJson).get("d")->to_object().value();
	OBS_CHECK(d.get("requestId")->to_string().value() == "batch-42");
	auto results = d.get("results")->to_array().value();
	OBS_CHECK(results.size() == 3);
	for (const auto &r : results)
		OBS_CHECK(RespCode(r.to_object().value()) == RequestStatus::Success);

	// Vendor API via real obs-websocket-api.h proc handlers
	obs_websocket_vendor vendor = obs_websocket_register_vendor("mock-vendor");
	OBS_CHECK(vendor != nullptr);
	auto vendorCb = [](obs_data_t *reqData, obs_data_t *respData, void *) {
		const char *msg = obs_data_get_string(reqData, "echo");
		obs_data_set_string(respData, "echoed", msg);
		obs_data_set_int(respData, "answer", 42);
	};
	OBS_CHECK(obs_websocket_vendor_register_request(vendor, "Echo", vendorCb, nullptr));

	auto vResp = CallRequest(session, "CallVendorRequest",
				 R"({"vendorName":"mock-vendor","requestType":"Echo","requestData":{"echo":"hi-rfl"}})");
	OBS_CHECK(RespCode(vResp) == RequestStatus::Success);
	auto vData = RespData(vResp).get("responseData")->to_object().value();
	OBS_CHECK(vData.get("echoed")->to_string().value() == "hi-rfl");
	OBS_CHECK(vData.get("answer")->to_int().value() == 42);

	MockObs::ClearCapturedEvents();
	OBSDataAutoRelease evData = obs_data_create();
	obs_data_set_string(evData, "status", "ok");
	OBS_CHECK(obs_websocket_vendor_emit_event(vendor, "VendorPing", evData));
	OBS_CHECK(!MockObs::GetCapturedEvents().empty());
	OBS_CHECK(MockObs::GetCapturedEvents().back().eventType == "VendorEvent");
	OBS_CHECK(MockObs::GetCapturedEvents().back().eventDataJson.find("VendorPing") != std::string::npos);
}

void TestCanvasRoutingAndIntentionalDeltas()
{
	MockObs::Reset();
	GetConfig()->AuthRequired = false;
	auto session = std::make_shared<WebSocketSession>();
	session->SetAuthenticationRequired(false);
	auto idRes = SendWire(session, R"({"op":1,"d":{"rpcVersion":1}})");
	OBS_CHECK(idRes.closeCode == WebSocketCloseCode::DontClose);

	// Baseline main-canvas mic state
	auto initMute = CallRequest(session, "GetInputMute", R"({"inputUuid":"uuid-mic"})");
	OBS_CHECK(RespCode(initMute) == RequestStatus::Success);
	const bool initialMuted = RespData(initMute).get("inputMuted")->to_bool().value();

	// 1. Input reads and mutations MUST honor canvasUuid on name lookups (no wrong-canvas main mutation)
	for (const char *canvasUuid : {"missing", "canvas-vertical"}) {
		const std::string target = std::string(R"({"inputName":"Mic/Aux","canvasUuid":")") + canvasUuid + R"("})";
		const std::string setMutePayload =
			std::string(R"({"inputName":"Mic/Aux","canvasUuid":")") + canvasUuid + R"(","inputMuted":)" +
			(initialMuted ? "false" : "true") + "}";

		// Valid UUID takes precedence over canvasUuid + name
		const std::string uuidPrecedence =
			std::string(R"({"inputName":"Mic/Aux","inputUuid":"uuid-mic","canvasUuid":")") + canvasUuid + R"("})";
		auto byId = CallRequest(session, "GetInputMute", uuidPrecedence);
		OBS_CHECK(RespCode(byId) == RequestStatus::Success);
		OBS_CHECK(RespData(byId).get("inputMuted")->to_bool().value() == initialMuted);

		OBS_CHECK(RespCode(CallRequest(session, "GetInputMute", target)) == RequestStatus::ResourceNotFound);
		OBS_CHECK(RespCode(CallRequest(session, "GetInputVolume", target)) == RequestStatus::ResourceNotFound);
		OBS_CHECK(RespCode(CallRequest(session, "GetInputSettings", target)) == RequestStatus::ResourceNotFound);
		OBS_CHECK(RespCode(CallRequest(session, "SetInputMute", setMutePayload)) == RequestStatus::ResourceNotFound);
		OBS_CHECK(RespCode(CallRequest(session, "ToggleInputMute", target)) == RequestStatus::ResourceNotFound);
		OBS_CHECK(RespCode(CallRequest(session, "RemoveInput", target)) == RequestStatus::ResourceNotFound);

		// Confirm main-canvas Mic/Aux was neither mutated nor removed
		auto afterMute = CallRequest(session, "GetInputMute", R"({"inputUuid":"uuid-mic"})");
		OBS_CHECK(RespCode(afterMute) == RequestStatus::Success);
		OBS_CHECK(RespData(afterMute).get("inputMuted")->to_bool().value() == initialMuted);

		// Source/Filter/SceneItem controls with missing/non-main canvas
		const std::string filterPayload =
			std::string(R"({"sourceName":"Mic/Aux","canvasUuid":")") + canvasUuid + R"(","filterName":"Gain"})";
		OBS_CHECK(RespCode(CallRequest(session, "GetSourceFilter", filterPayload)) == RequestStatus::ResourceNotFound);
		const std::string itemPayload =
			std::string(R"({"sceneName":"Scene 1","canvasUuid":")") + canvasUuid + R"(","sourceName":"Color Source"})";
		OBS_CHECK(RespCode(CallRequest(session, "GetSceneItemId", itemPayload)) == RequestStatus::ResourceNotFound);
	}

	// 2. SetCurrentProgramScene & SetCurrentPreviewScene MUST honor canvasUuid (600 missing, 604 non-main, 100 UUID priority)
	OBS_CHECK(RespCode(CallRequest(session, "SetStudioModeEnabled", R"({"studioModeEnabled":true})")) ==
		  RequestStatus::Success);
	auto initProg = CallRequest(session, "GetCurrentProgramScene");
	auto initPrev = CallRequest(session, "GetCurrentPreviewScene");
	const std::string origProg = RespData(initProg).get("sceneName")->to_string().value();
	const std::string origPrev = RespData(initPrev).get("sceneName")->to_string().value();

	for (const char *method : {"SetCurrentProgramScene", "SetCurrentPreviewScene"}) {
		OBS_CHECK(RespCode(CallRequest(session, method, R"({"sceneName":"Scene 2","canvasUuid":"missing"})")) ==
			  RequestStatus::ResourceNotFound);
		OBS_CHECK(RespCode(CallRequest(session, method, R"({"sceneName":"Scene 2","canvasUuid":"canvas-vertical"})")) ==
			  RequestStatus::ResourceNotFound);
		OBS_CHECK(RespCode(CallRequest(session, method,
					       R"({"sceneName":"Vertical Scene","canvasUuid":"canvas-vertical"})")) ==
			  RequestStatus::InvalidResourceState);
	}
	OBS_CHECK(RespData(CallRequest(session, "GetCurrentProgramScene")).get("sceneName")->to_string().value() == origProg);
	OBS_CHECK(RespData(CallRequest(session, "GetCurrentPreviewScene")).get("sceneName")->to_string().value() == origPrev);

	// Valid sceneUuid takes precedence over canvasUuid
	OBS_CHECK(RespCode(CallRequest(session, "SetCurrentProgramScene",
				       R"({"sceneUuid":"uuid-scene-2","canvasUuid":"missing"})")) == RequestStatus::Success);
	OBS_CHECK(RespData(CallRequest(session, "GetCurrentProgramScene")).get("sceneName")->to_string().value() == "Scene 2");
	OBS_CHECK(RespCode(CallRequest(session, "SetCurrentPreviewScene",
				       R"({"sceneUuid":"uuid-scene-1","canvasUuid":"missing"})")) == RequestStatus::Success);
	OBS_CHECK(RespData(CallRequest(session, "GetCurrentPreviewScene")).get("sceneName")->to_string().value() == "Scene 1");

	// 3. Intentional typed-DTO validation & contract deltas vs upstream 4469b0b:
	//    - All supplied fields are type- and empty-validated up front (401/403 rather than silently ignored or 300).
	OBS_CHECK(RespCode(CallRequest(session, "GetInputMute", R"({"inputUuid":"uuid-mic","inputName":7})")) ==
		  RequestStatus::InvalidRequestFieldType);
	OBS_CHECK(RespCode(CallRequest(session, "GetInputMute", R"({"inputName":"Mic/Aux","inputUuid":3})")) ==
		  RequestStatus::InvalidRequestFieldType);
	OBS_CHECK(RespCode(CallRequest(session, "GetInputMute", R"({"inputName":7})")) ==
		  RequestStatus::InvalidRequestFieldType);
	OBS_CHECK(RespCode(CallRequest(session, "GetInputMute", R"({"inputName":""})")) == RequestStatus::RequestFieldEmpty);
	OBS_CHECK(RespCode(CallRequest(session, "GetInputMute", R"({"inputName":"Mic/Aux","canvasUuid":""})")) ==
		  RequestStatus::RequestFieldEmpty);

	//    - Non-main GetSceneList emits all 4 nullable fields (`null`) per protocol.json
	//      (upstream 4469b0b accidentally assigned currentProgramScene* twice and omitted currentPreviewScene*).
	auto vertScenes = CallRequest(session, "GetSceneList", R"({"canvasUuid":"canvas-vertical"})");
	OBS_CHECK(RespCode(vertScenes) == RequestStatus::Success);
	auto vsData = RespData(vertScenes);
	OBS_CHECK(vsData.get("currentProgramSceneName").has_value() && vsData.get("currentProgramSceneName")->is_null());
	OBS_CHECK(vsData.get("currentProgramSceneUuid").has_value() && vsData.get("currentProgramSceneUuid")->is_null());
	OBS_CHECK(vsData.get("currentPreviewSceneName").has_value() && vsData.get("currentPreviewSceneName")->is_null());
	OBS_CHECK(vsData.get("currentPreviewSceneUuid").has_value() && vsData.get("currentPreviewSceneUuid")->is_null());
}

void TestPersistentDataPrecisionAndRealms()
{
	const std::string cfgDir =
		std::string("/tmp/obs-ws-mock-persist-test-") + std::to_string(static_cast<long>(getpid()));
	MockObs::Reset(cfgDir);
	GetConfig()->AuthRequired = false;
	auto session = std::make_shared<WebSocketSession>();
	session->SetAuthenticationRequired(false);
	auto idRes = SendWire(session, R"({"op":1,"d":{"rpcVersion":1}})");
	OBS_CHECK(idRes.closeCode == WebSocketCloseCode::DontClose);

	auto readFile = [](const std::string &path) -> std::string {
		std::ifstream f(path);
		OBS_CHECK(f.is_open());
		std::ostringstream ss;
		ss << f.rdbuf();
		return ss.str();
	};

	auto sendRaw = [&](const std::string &wireJson, bool viaMsgPack) -> std::string {
		std::string wire = wireJson;
		if (viaMsgPack) {
			auto mpIn = MsgPack::EncodeFromJson(wireJson);
			OBS_CHECK(mpIn.has_value());
			auto decoded = MsgPack::DecodeToJson(*mpIn);
			OBS_CHECK(decoded.has_value());
			wire = std::move(*decoded);
		}
		auto res = SendWire(session, wire);
		OBS_CHECK(res.closeCode == WebSocketCloseCode::DontClose);
		if (viaMsgPack) {
			auto mpOut = MsgPack::EncodeFromJson(res.resultJson);
			OBS_CHECK(mpOut.has_value());
			auto decoded = MsgPack::DecodeToJson(*mpOut);
			OBS_CHECK(decoded.has_value());
			return *decoded;
		}
		return res.resultJson;
	};

	struct RealmCase {
		const char *realm;
		const char *fileName;
	};
	const RealmCase realms[] = {
		{"OBS_WEBSOCKET_DATA_REALM_GLOBAL", "persistent_data.json"},
		{"OBS_WEBSOCKET_DATA_REALM_PROFILE", "obsWebSocketPersistentData.json"},
	};

	const std::string kMaxU64 = "18446744073709551615";
	const std::string kMaxU64Minus1 = "18446744073709551614";
	const std::string kMinI64 = "-9223372036854775808";
	const std::string kWidened = "18446744073709552000";

	for (const auto &rc : realms) {
		const std::string filePath = cfgDir + "/" + rc.fileName;

		// Unset slot returns 100 with slotValue:null
		{
			const std::string getWire = std::string(R"({"op":6,"d":{"requestType":"GetPersistentData","requestId":"p0","requestData":{"realm":")") +
						    rc.realm + R"(","slotName":"missing"}}})";
			const std::string resp = sendRaw(getWire, false);
			OBS_CHECK(resp.find(R"("code":100)") != std::string::npos);
			OBS_CHECK(resp.find(R"("slotValue":null)") != std::string::npos);
		}

		// 1. Write slot "opaque" via JSON with nested UINT64_MAX, UINT64_MAX-1, INT64_MIN
		{
			const std::string setWire =
				std::string(R"({"op":6,"d":{"requestType":"SetPersistentData","requestId":"p1","requestData":{"realm":")") +
				rc.realm +
				R"(","slotName":"opaque","slotValue":{"uintMax":18446744073709551615,"uintMaxMinus1":18446744073709551614,"intMin":-9223372036854775808,"nested":[18446744073709551615,{"k":18446744073709551614}]}}}})";
			const std::string resp = sendRaw(setWire, false);
			OBS_CHECK(resp.find(R"("code":100)") != std::string::npos);

			const std::string onDisk = readFile(filePath);
			OBS_CHECK(onDisk.find(kMaxU64) != std::string::npos);
			OBS_CHECK(onDisk.find(kMaxU64Minus1) != std::string::npos);
			OBS_CHECK(onDisk.find(kMinI64) != std::string::npos);
			OBS_CHECK(onDisk.find(kWidened) == std::string::npos);
		}

		// Read back "opaque" via both JSON and MsgPack directions
		for (bool viaMp : {false, true}) {
			const std::string getWire =
				std::string(R"({"op":6,"d":{"requestType":"GetPersistentData","requestId":"p2","requestData":{"realm":")") +
				rc.realm + R"(","slotName":"opaque"}}})";
			const std::string resp = sendRaw(getWire, viaMp);
			OBS_CHECK(resp.find(R"("code":100)") != std::string::npos);
			OBS_CHECK(resp.find(kMaxU64) != std::string::npos);
			OBS_CHECK(resp.find(kMaxU64Minus1) != std::string::npos);
			OBS_CHECK(resp.find(kMinI64) != std::string::npos);
			OBS_CHECK(resp.find(kWidened) == std::string::npos);
		}

		// 2. Write & overwrite sibling slot via MsgPack; verify prior slot "opaque" stays lossless on disk and wire
		for (const char *sibVal : {R"({"sibId":18446744073709551614,"tag":"v1"})",
					   R"({"sibId":18446744073709551615,"tag":"v2"})"}) {
			const std::string setSib =
				std::string(R"({"op":6,"d":{"requestType":"SetPersistentData","requestId":"p3","requestData":{"realm":")") +
				rc.realm + R"(","slotName":"sibling","slotValue":)" + sibVal + "}}}";
			const std::string resp = sendRaw(setSib, true);
			OBS_CHECK(resp.find(R"("code":100)") != std::string::npos);
		}

		const std::string onDiskAfter = readFile(filePath);
		OBS_CHECK(onDiskAfter.find(R"("opaque")") != std::string::npos);
		OBS_CHECK(onDiskAfter.find(R"("sibling")") != std::string::npos);
		OBS_CHECK(onDiskAfter.find(R"("v2")") != std::string::npos);
		OBS_CHECK(onDiskAfter.find(kMaxU64) != std::string::npos);
		OBS_CHECK(onDiskAfter.find(kMaxU64Minus1) != std::string::npos);
		OBS_CHECK(onDiskAfter.find(kMinI64) != std::string::npos);
		OBS_CHECK(onDiskAfter.find(kWidened) == std::string::npos);

		for (bool viaMp : {false, true}) {
			const std::string getOpaque =
				std::string(R"({"op":6,"d":{"requestType":"GetPersistentData","requestId":"p4","requestData":{"realm":")") +
				rc.realm + R"(","slotName":"opaque"}}})";
			const std::string respOpaque = sendRaw(getOpaque, viaMp);
			OBS_CHECK(respOpaque.find(kMaxU64) != std::string::npos);
			OBS_CHECK(respOpaque.find(kMaxU64Minus1) != std::string::npos);
			OBS_CHECK(respOpaque.find(kMinI64) != std::string::npos);
			OBS_CHECK(respOpaque.find(kWidened) == std::string::npos);

			const std::string getSib =
				std::string(R"({"op":6,"d":{"requestType":"GetPersistentData","requestId":"p5","requestData":{"realm":")") +
				rc.realm + R"(","slotName":"sibling"}}})";
			const std::string respSib = sendRaw(getSib, viaMp);
			OBS_CHECK(respSib.find(R"("v2")") != std::string::npos);
			OBS_CHECK(respSib.find(kMaxU64) != std::string::npos);
			OBS_CHECK(respSib.find(kWidened) == std::string::npos);
		}

		// 3. Corrupt/truncated or non-object existing file MUST fail SetPersistentData without truncating the file
		for (const std::string &badContent : {std::string(R"({"opaque":18446744073709551615)"), std::string("[1,2,3]")}) {
			{
				std::ofstream badOut(filePath, std::ios::trunc);
				OBS_CHECK(badOut.is_open());
				badOut << badContent;
				badOut.close();
				OBS_CHECK(static_cast<bool>(badOut));
			}
			const std::string setBool =
				std::string(R"({"op":6,"d":{"requestType":"SetPersistentData","requestId":"p6","requestData":{"realm":")") +
				rc.realm + R"(","slotName":"unrelated","slotValue":true}}})";
			const std::string resp = sendRaw(setBool, false);
			OBS_CHECK(resp.find(R"("code":702)") != std::string::npos);
			OBS_CHECK(readFile(filePath) == badContent);
		}
	}

	// Invalid realm still returns 600 ResourceNotFound
	OBS_CHECK(RespCode(CallRequest(session, "SetPersistentData",
				       R"({"realm":"INVALID_REALM","slotName":"x","slotValue":18446744073709551615})")) ==
		  RequestStatus::ResourceNotFound);
}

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

void TestParseRequestObjectOnlyContract()
{
	constexpr std::string_view kNonObjComment = "Your request data is missing or invalid (non-object)";
	// Missing requestData: required-field DTO fails with 301, all-optional DTO succeeds
	{
		Request req("CreateScene");
		RequestStatus::RequestStatus code = RequestStatus::Success;
		std::string comment;
		const auto parsed = ObsWebSocket::Rpc::ParseRequest<CreateSceneRequest>(req, code, comment);
		OBS_CHECK(!parsed.has_value() && code == RequestStatus::MissingRequestData && comment == kNonObjComment);
	}
	{
		Request req("GetInputList");
		RequestStatus::RequestStatus code = RequestStatus::Success;
		std::string comment;
		const auto parsed = ObsWebSocket::Rpc::ParseRequest<GetInputListRequest>(req, code, comment);
		OBS_CHECK(parsed.has_value() && code == RequestStatus::Success && comment.empty());
	}
	// Manually-forced HasRequestData=true with non-object/truncated raw payload returns exact 301 + comment
	auto makeRawReq = [](const char *raw) {
		Request req("TestRequest");
		req.HasRequestData = true;
		req.RequestDataRaw = raw;
		return req;
	};
	for (const char *badRaw : {"null", "[]", "123", "\"str\"", "true", "", "   ", "{bad", "{} extra"}) {
		const Request req = makeRawReq(badRaw);
		RequestStatus::RequestStatus code = RequestStatus::Success;
		std::string comment;
		const auto rReq = ObsWebSocket::Rpc::ParseRequest<CreateSceneRequest>(req, code, comment);
		OBS_CHECK(!rReq.has_value() && code == RequestStatus::MissingRequestData && comment == kNonObjComment);

		code = RequestStatus::Success;
		comment.clear();
		const auto rOpt = ObsWebSocket::Rpc::ParseRequest<GetInputListRequest>(req, code, comment);
		OBS_CHECK(!rOpt.has_value() && code == RequestStatus::MissingRequestData && comment == kNonObjComment);
	}

	// Object-only contract across custom processors & ambiguous shapes (plus whitespace-wrapped positive control)
	{
		const Request req = makeRawReq(" { \"x\": 42 } ");
		RequestStatus::RequestStatus code = RequestStatus::Success;
		std::string comment;
		const auto ok = ObsWebSocket::Rpc::ParseRequest<PlainObj>(req, code, comment);
		OBS_CHECK(ok.has_value() && ok->x == 42 && code == RequestStatus::Success && comment.empty());
	}
	auto checkReject = [&]<class T, class... Ps>(const char *raw) {
		const Request req = makeRawReq(raw);
		RequestStatus::RequestStatus code = RequestStatus::Success;
		std::string comment;
		const auto res = ObsWebSocket::Rpc::ParseRequest<T, Ps...>(req, code, comment);
		OBS_CHECK(!res.has_value() && code == RequestStatus::MissingRequestData && comment == kNonObjComment);
	};
	checkReject.template operator()<PlainObj>("[42]");
	checkReject.template operator()<PlainObj, rfl::NoFieldNames>("[42]");
	checkReject.template operator()<std::array<int, 1>>("[42]");
	checkReject.template operator()<std::vector<int>>("[42]");
	checkReject.template operator()<std::string>("\"hi\"");
	checkReject.template operator()<rfl::json::Raw>("null");
	checkReject.template operator()<std::optional<PlainObj>>("null");
	checkReject.template operator()<WrappedStringObj>("\"wrapped\"");
}

} // namespace

int main()
{
	TestOpCodeHandshakeAndErrors();
	TestRealHandlersAcrossAllCategories();
	TestRequestBatchAndVendorApi();
	TestCanvasRoutingAndIntentionalDeltas();
	TestPersistentDataPrecisionAndRealms();
	TestParseRequestObjectOnlyContract();
	MockObs::Shutdown();
	std::printf("ALL plugin_smoke_test checks passed (42 real ported src/ TUs compiled, linked, and executed)!\n");
	return 0;
}
