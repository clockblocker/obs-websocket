#include <algorithm>
#include <array>
#include <chrono>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <string>
#include <vector>

#ifdef OBS_WS_HAVE_NLOHMANN_JSON
#include <nlohmann/json.hpp>
#endif

#include "protocol/Catalog.h"
#include "protocol/Envelopes.h"
#include "protocol/MsgPack.h"
#include "protocol/RequestCodec.h"

using namespace ObsWebSocket::Protocol;

namespace {

template <class T>
inline void DoNotOptimize(const T &val)
{
	asm volatile("" : : "r,m"(val) : "memory");
}

template <class Fn>
double BenchNsPerOp(int warmup, int iters, Fn &&fn)
{
	for (int i = 0; i < warmup; ++i)
		fn();
	const auto t0 = std::chrono::steady_clock::now();
	for (int i = 0; i < iters; ++i)
		fn();
	const auto t1 = std::chrono::steady_clock::now();
	const double ns = std::chrono::duration<double, std::nano>(t1 - t0).count();
	return ns / static_cast<double>(iters);
}

void PrintRow(const char *name, double rflNs, double nlohmannNs)
{
	if (nlohmannNs > 0.0) {
		const double ratio = nlohmannNs / rflNs;
		std::printf("%-42s | %10.1f ns | %10.1f ns | %6.2fx\n", name, rflNs, nlohmannNs, ratio);
	} else {
		std::printf("%-42s | %10.1f ns | %13s | %7s\n", name, rflNs, "N/A", "N/A");
	}
}

} // namespace

int main()
{
	std::printf("%-42s | %13s | %13s | %7s\n", "Workload", "reflect-cpp", "nlohmann", "Speedup");
	std::printf("-------------------------------------------+---------------+---------------+--------\n");

	// 1. Op 0 Hello encode (JSON + MsgPack)
	{
		HelloData hello{
			.obsStudioVersion = "31.0.2",
			.obsWebSocketVersion = "5.7.6",
			.rpcVersion = 1,
			.authentication = HelloAuthentication{
				.challenge = "4x7k9m2p5q8r1s4t7u0v3w6x9y2z5a8b1c4d7e0f3g4=",
				.salt = "9z8y7x6w5v4u3t2s1r0q9p8o7n6m5l4k3j2i1h0g9f8=",
			},
		};
		const double rflJson = BenchNsPerOp(2000, 100000, [&] {
			std::string s = EncodeEnvelope(WebSocketOpCode::Hello, hello);
			DoNotOptimize(s);
		});
		const double rflMp = BenchNsPerOp(2000, 50000, [&] {
			std::string s = EncodeEnvelope(WebSocketOpCode::Hello, hello);
			auto mp = MsgPack::EncodeFromJson(s);
			DoNotOptimize(mp);
		});
		double njJson = 0.0, njMp = 0.0;
#ifdef OBS_WS_HAVE_NLOHMANN_JSON
		njJson = BenchNsPerOp(2000, 100000, [&] {
			nlohmann::json j;
			j["op"] = 0;
			j["d"]["obsStudioVersion"] = hello.obsStudioVersion;
			j["d"]["obsWebSocketVersion"] = hello.obsWebSocketVersion;
			j["d"]["rpcVersion"] = hello.rpcVersion;
			j["d"]["authentication"]["challenge"] = hello.authentication->challenge;
			j["d"]["authentication"]["salt"] = hello.authentication->salt;
			std::string s = j.dump();
			DoNotOptimize(s);
		});
		njMp = BenchNsPerOp(2000, 50000, [&] {
			nlohmann::json j;
			j["op"] = 0;
			j["d"]["obsStudioVersion"] = hello.obsStudioVersion;
			j["d"]["obsWebSocketVersion"] = hello.obsWebSocketVersion;
			j["d"]["rpcVersion"] = hello.rpcVersion;
			j["d"]["authentication"]["challenge"] = hello.authentication->challenge;
			j["d"]["authentication"]["salt"] = hello.authentication->salt;
			auto mp = nlohmann::json::to_msgpack(j);
			DoNotOptimize(mp);
		});
#endif
		PrintRow("Hello (Op 0) encode JSON", rflJson, njJson);
		PrintRow("Hello (Op 0) encode MsgPack", rflMp, njMp);
	}

	// 2. Op 1 Identify decode + validate (JSON + MsgPack)
	{
		const std::string wire =
			R"({"op":1,"d":{"rpcVersion":1,"authentication":"4x7k9m2p5q8r1s4t7u0v3w6x9y2z5a8b1c4d7e0f3g4=","eventSubscriptions":4095}})";
		const std::string wireMp = MsgPack::EncodeFromJson(wire).value();

		const double rflJson = BenchNsPerOp(2000, 100000, [&] {
			auto env = rfl::json::read<IncomingWireEnvelope>(wire);
			auto id = rfl::json::read<IdentifyData>(env->d->str());
			DoNotOptimize(id);
		});
		const double rflMp = BenchNsPerOp(2000, 50000, [&] {
			auto decoded = MsgPack::DecodeToJson(wireMp);
			auto env = rfl::json::read<IncomingWireEnvelope>(*decoded);
			auto id = rfl::json::read<IdentifyData>(env->d->str());
			DoNotOptimize(id);
		});
		double njJson = 0.0, njMp = 0.0;
#ifdef OBS_WS_HAVE_NLOHMANN_JSON
		njJson = BenchNsPerOp(2000, 100000, [&] {
			auto j = nlohmann::json::parse(wire);
			uint8_t rpc = j["d"]["rpcVersion"].get<uint8_t>();
			std::string auth = j["d"]["authentication"].get<std::string>();
			uint64_t subs = j["d"]["eventSubscriptions"].get<uint64_t>();
			DoNotOptimize(rpc);
			DoNotOptimize(auth);
			DoNotOptimize(subs);
		});
		njMp = BenchNsPerOp(2000, 50000, [&] {
			auto j = nlohmann::json::from_msgpack(wireMp);
			uint8_t rpc = j["d"]["rpcVersion"].get<uint8_t>();
			std::string auth = j["d"]["authentication"].get<std::string>();
			uint64_t subs = j["d"]["eventSubscriptions"].get<uint64_t>();
			DoNotOptimize(rpc);
			DoNotOptimize(auth);
			DoNotOptimize(subs);
		});
#endif
		PrintRow("Identify (Op 1) decode JSON", rflJson, njJson);
		PrintRow("Identify (Op 1) decode MsgPack", rflMp, njMp);
	}

	// 3. GetStats (Op 7, rfl::extend) encode
	{
		ObsStats stats{14.25, 256.5, 48000.0, 60.0, 1.23, 2, 12000, 1, 11999};
		SessionMessageCounts counts{rfl::Present<std::optional<uint64_t>>(420),
					    rfl::Present<std::optional<uint64_t>>(512)};
		const double rflJson = BenchNsPerOp(2000, 100000, [&] {
			auto resp = rfl::extend(stats, counts);
			std::string body = rfl::json::write(resp);
			RequestResponseData env{
				.requestType = "GetStats",
				.requestId = rfl::json::Raw::from_trusted_string(R"("req-99")"),
				.requestStatus = RequestStatusPayload{.result = true, .code = 100, .comment = {}},
				.responseData = rfl::json::Raw::from_trusted_string(std::move(body)),
			};
			std::string wire = EncodeEnvelope(WebSocketOpCode::RequestResponse, env);
			DoNotOptimize(wire);
		});
		double njJson = 0.0;
#ifdef OBS_WS_HAVE_NLOHMANN_JSON
		njJson = BenchNsPerOp(2000, 100000, [&] {
			nlohmann::json rd;
			rd["cpuUsage"] = stats.cpuUsage;
			rd["memoryUsage"] = stats.memoryUsage;
			rd["availableDiskSpace"] = stats.availableDiskSpace;
			rd["activeFps"] = stats.activeFps;
			rd["averageFrameRenderTime"] = stats.averageFrameRenderTime;
			rd["renderSkippedFrames"] = stats.renderSkippedFrames;
			rd["renderTotalFrames"] = stats.renderTotalFrames;
			rd["outputSkippedFrames"] = stats.outputSkippedFrames;
			rd["outputTotalFrames"] = stats.outputTotalFrames;
			rd["webSocketSessionIncomingMessages"] = 420;
			rd["webSocketSessionOutgoingMessages"] = 512;
			nlohmann::json j;
			j["op"] = 7;
			j["d"]["requestType"] = "GetStats";
			j["d"]["requestId"] = "req-99";
			j["d"]["requestStatus"] = {{"result", true}, {"code", 100}};
			j["d"]["responseData"] = std::move(rd);
			std::string wire = j.dump();
			DoNotOptimize(wire);
		});
#endif
		PrintRow("GetStats (Op 7) encode JSON", rflJson, njJson);
	}

	// 4. SetSceneItemTransform decode + validate (nested validator patch)
	{
		const std::string reqWire =
			R"({"sceneName":"Scene 1","sceneItemId":42,"sceneItemTransform":{"positionX":120.5,"positionY":340.25,"rotation":45.0,"scaleX":1.25,"scaleY":1.25,"boundsType":"OBS_BOUNDS_SCALE_INNER","boundsWidth":1280.0,"boundsHeight":720.0,"cropLeft":10,"cropRight":10,"cropTop":5,"cropBottom":5,"cropToBounds":true}})";
		const double rflJson = BenchNsPerOp(2000, 100000, [&] {
			auto parsed = ParseRequestData<SetSceneItemTransformRequest>(true, reqWire);
			DoNotOptimize(parsed);
		});
		double njJson = 0.0;
#ifdef OBS_WS_HAVE_NLOHMANN_JSON
		njJson = BenchNsPerOp(2000, 100000, [&] {
			auto j = nlohmann::json::parse(reqWire);
			bool ok = j.is_object() && j["sceneName"].is_string() && !j["sceneName"].get_ref<const std::string &>().empty() &&
				  j["sceneItemId"].is_number_integer() && j["sceneItemTransform"].is_object();
			const auto &t = j["sceneItemTransform"];
			double px = t["positionX"].get<double>();
			double py = t["positionY"].get<double>();
			double rot = t["rotation"].get<double>();
			double sx = t["scaleX"].get<double>();
			double sy = t["scaleY"].get<double>();
			std::string bt = t["boundsType"].get<std::string>();
			double bw = t["boundsWidth"].get<double>();
			double bh = t["boundsHeight"].get<double>();
			int cl = t["cropLeft"].get<int>();
			int cr = t["cropRight"].get<int>();
			int ct = t["cropTop"].get<int>();
			int cb = t["cropBottom"].get<int>();
			bool ctb = t["cropToBounds"].get<bool>();
			ok = ok && px >= -90001 && px <= 90001 && py >= -90001 && py <= 90001 &&
			     rot >= -360 && rot <= 360 && sy >= -90001 && sy <= 90001 &&
			     bw >= 1 && bw <= 90001 && bh >= 1 && bh <= 90001 &&
			     cl >= 0 && cr >= 0 && ct >= 0 && cb >= 0;
			DoNotOptimize(ok);
			DoNotOptimize(sx);
			DoNotOptimize(bt);
			DoNotOptimize(ctb);
		});
#endif
		PrintRow("SetSceneItemTransform decode+val JSON", rflJson, njJson);
	}

	// 5. GetSceneItemList (20 items) encode JSON & MsgPack
	{
		GetSceneItemListResponse resp;
		resp.sceneItems.reserve(20);
		for (int i = 0; i < 20; ++i) {
			SceneItemEntry e;
			e.sceneItemId = i + 1;
			e.sceneItemIndex = static_cast<size_t>(i);
			e.sceneItemEnabled = (i % 2 == 0);
			e.sceneItemLocked = false;
			e.sceneItemTransform.sourceWidth = 1920.0f;
			e.sceneItemTransform.sourceHeight = 1080.0f;
			e.sceneItemTransform.positionX = static_cast<float>(i * 10);
			e.sceneItemTransform.positionY = static_cast<float>(i * 5);
			e.sceneItemTransform.scaleX = 1.0f;
			e.sceneItemTransform.scaleY = 1.0f;
			e.sceneItemTransform.width = 1920.0f;
			e.sceneItemTransform.height = 1080.0f;
			e.sceneItemTransform.alignment = 5;
			e.sourceName = "Source " + std::to_string(i);
			e.sourceUuid = "00000000-0000-0000-0000-0000000000" + std::to_string(10 + i);
			e.sourceType = ObsSourceType::OBS_SOURCE_TYPE_INPUT;
			e.inputKind = rfl::Present<std::optional<std::string>>(std::string("color_source_v3"));
			e.isGroup = rfl::Present<std::optional<bool>>(std::nullopt);
			resp.sceneItems.push_back(std::move(e));
		}

		const double rflJson = BenchNsPerOp(500, 10000, [&] {
			std::string s = rfl::json::write(resp);
			DoNotOptimize(s);
		});
		const double rflMp = BenchNsPerOp(200, 5000, [&] {
			std::string s = rfl::json::write(resp);
			auto mp = MsgPack::EncodeFromJson(s);
			DoNotOptimize(mp);
		});
		double njJson = 0.0, njMp = 0.0;
#ifdef OBS_WS_HAVE_NLOHMANN_JSON
		auto buildNj = [&]() {
			nlohmann::json j;
			auto arr = nlohmann::json::array();
			for (const auto &e : resp.sceneItems) {
				nlohmann::json t;
				t["sourceWidth"] = e.sceneItemTransform.sourceWidth;
				t["sourceHeight"] = e.sceneItemTransform.sourceHeight;
				t["positionX"] = e.sceneItemTransform.positionX;
				t["positionY"] = e.sceneItemTransform.positionY;
				t["rotation"] = e.sceneItemTransform.rotation;
				t["scaleX"] = e.sceneItemTransform.scaleX;
				t["scaleY"] = e.sceneItemTransform.scaleY;
				t["width"] = e.sceneItemTransform.width;
				t["height"] = e.sceneItemTransform.height;
				t["alignment"] = e.sceneItemTransform.alignment;
				t["boundsType"] = "OBS_BOUNDS_NONE";
				t["boundsAlignment"] = e.sceneItemTransform.boundsAlignment;
				t["boundsWidth"] = e.sceneItemTransform.boundsWidth;
				t["boundsHeight"] = e.sceneItemTransform.boundsHeight;
				t["cropLeft"] = e.sceneItemTransform.cropLeft;
				t["cropRight"] = e.sceneItemTransform.cropRight;
				t["cropTop"] = e.sceneItemTransform.cropTop;
				t["cropBottom"] = e.sceneItemTransform.cropBottom;
				t["cropToBounds"] = e.sceneItemTransform.cropToBounds;
				nlohmann::json item;
				item["sceneItemId"] = e.sceneItemId;
				item["sceneItemIndex"] = e.sceneItemIndex;
				item["sceneItemEnabled"] = e.sceneItemEnabled;
				item["sceneItemLocked"] = e.sceneItemLocked;
				item["sceneItemTransform"] = std::move(t);
				item["sceneItemBlendMode"] = "OBS_BLEND_NORMAL";
				item["sceneItemBlendMethod"] = "OBS_BLEND_METHOD_DEFAULT";
				item["sourceName"] = e.sourceName;
				item["sourceUuid"] = e.sourceUuid;
				item["sourceType"] = "OBS_SOURCE_TYPE_INPUT";
				item["inputKind"] = "color_source_v3";
				item["isGroup"] = nullptr;
				arr.push_back(std::move(item));
			}
			j["sceneItems"] = std::move(arr);
			return j;
		};
		njJson = BenchNsPerOp(500, 10000, [&] {
			std::string s = buildNj().dump();
			DoNotOptimize(s);
		});
		njMp = BenchNsPerOp(200, 5000, [&] {
			auto mp = nlohmann::json::to_msgpack(buildNj());
			DoNotOptimize(mp);
		});
#endif
		PrintRow("GetSceneItemList (20 items) encode JSON", rflJson, njJson);
		PrintRow("GetSceneItemList (20 items) encode MsgPack", rflMp, njMp);
	}

	// 6. InputVolumeMeters high-volume event (8 stereo inputs, fired at 20 Hz)
	{
		InputVolumeMetersEventData ev;
		for (int i = 0; i < 8; ++i) {
			ev.inputs.push_back(InputVolumeMeter{
				.inputName = "Audio Input " + std::to_string(i + 1),
				.inputUuid = "11111111-2222-3333-4444-55555555550" + std::to_string(i),
				.inputLevelsMul = {{0.12f, 0.25f, 0.25f}, {0.11f, 0.22f, 0.22f}},
			});
		}
		const double rflJson = BenchNsPerOp(1000, 25000, [&] {
			std::string body = rfl::json::write(ev);
			EventData env{
				.eventType = NonEmptyWireString("InputVolumeMeters"),
				.eventIntent = static_cast<uint64_t>(EventSubscription::InputVolumeMeters),
				.eventData = rfl::json::Raw::from_trusted_string(std::move(body)),
			};
			std::string wire = EncodeEnvelope(WebSocketOpCode::Event, env);
			DoNotOptimize(wire);
		});
		const double rflMp = BenchNsPerOp(500, 15000, [&] {
			std::string body = rfl::json::write(ev);
			EventData env{
				.eventType = NonEmptyWireString("InputVolumeMeters"),
				.eventIntent = static_cast<uint64_t>(EventSubscription::InputVolumeMeters),
				.eventData = rfl::json::Raw::from_trusted_string(std::move(body)),
			};
			std::string wire = EncodeEnvelope(WebSocketOpCode::Event, env);
			auto mp = MsgPack::EncodeFromJson(wire);
			DoNotOptimize(mp);
		});
		double njJson = 0.0, njMp = 0.0;
#ifdef OBS_WS_HAVE_NLOHMANN_JSON
		auto buildNj = [&]() {
			nlohmann::json arr = nlohmann::json::array();
			for (const auto &in : ev.inputs) {
				nlohmann::json item;
				item["inputName"] = in.inputName;
				item["inputUuid"] = in.inputUuid;
				nlohmann::json lvls = nlohmann::json::array();
				for (const auto &ch : in.inputLevelsMul)
					lvls.push_back({ch[0], ch[1], ch[2]});
				item["inputLevelsMul"] = std::move(lvls);
				arr.push_back(std::move(item));
			}
			nlohmann::json j;
			j["op"] = 5;
			j["d"]["eventType"] = "InputVolumeMeters";
			j["d"]["eventIntent"] = static_cast<uint64_t>(EventSubscription::InputVolumeMeters);
			j["d"]["eventData"]["inputs"] = std::move(arr);
			return j;
		};
		njJson = BenchNsPerOp(1000, 25000, [&] {
			std::string s = buildNj().dump();
			DoNotOptimize(s);
		});
		njMp = BenchNsPerOp(500, 15000, [&] {
			auto mp = nlohmann::json::to_msgpack(buildNj());
			DoNotOptimize(mp);
		});
#endif
		PrintRow("InputVolumeMeters (8 ch) event JSON", rflJson, njJson);
		PrintRow("InputVolumeMeters (8 ch) event MsgPack", rflMp, njMp);
	}

	return 0;
}
