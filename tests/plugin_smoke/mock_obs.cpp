#include "mock_obs_state.h"

#include <algorithm>
#include <atomic>
#include <cmath>
#include <cstring>
#include <filesystem>
#include <map>
#include <memory>
#include <mutex>
#include <string>
#include <unistd.h>
#include <unordered_map>
#include <variant>
#include <vector>

#include <rfl/Generic.hpp>
#include <rfl/json.hpp>

#include "Config.h"
#include "WebSocketApi.h"
#include "eventhandler/EventHandler.h"
#include "protocol/events/General.h"
#include "utils/Crypto.h"
#include "utils/Json.h"
#include "utils/Platform.h"
#include "websocketserver/WebSocketServer.h"

// ============================================================================
// Mock libobs internal structs
// ============================================================================

struct CalldataImpl {
	std::unordered_map<std::string, long long> ints;
	std::unordered_map<std::string, double> floats;
	std::unordered_map<std::string, bool> bools;
	std::unordered_map<std::string, void *> ptrs;
	std::unordered_map<std::string, std::string> strings;
};

static CalldataImpl *EnsureCalldata(calldata_t *cd)
{
	if (!cd->impl)
		cd->impl = new CalldataImpl();
	return static_cast<CalldataImpl *>(cd->impl);
}

struct signal_handler {
	struct Entry {
		std::string signal;
		signal_callback_t cb;
		void *data;
	};
	std::mutex mtx;
	std::vector<Entry> entries;
};

struct proc_handler {
	struct Entry {
		proc_handler_proc_t proc;
		void *data;
	};
	std::mutex mtx;
	std::unordered_map<std::string, Entry> procs;
};

struct obs_data_item {
	obs_data_t *parent = nullptr;
	std::string name;
	enum obs_data_type type = OBS_DATA_NULL;
	enum obs_data_number_type numType = OBS_DATA_NUM_INT;
	bool hasUserValue = true;
	std::string strVal;
	long long intVal = 0;
	double dblVal = 0.0;
	bool boolVal = false;
	obs_data_t *objVal = nullptr;
	obs_data_array_t *arrVal = nullptr;
	size_t index = 0;
	bool ownedByIterator = false;
};

struct obs_data {
	std::atomic<int> refs{1};
	std::vector<obs_data_item> items;
	mutable std::string jsonCache;
};

struct obs_data_array {
	std::atomic<int> refs{1};
	std::vector<obs_data_t *> items;
};

struct config_data {
	std::map<std::pair<std::string, std::string>, std::string> values;
	std::map<std::pair<std::string, std::string>, std::string> defaults;
};

struct obs_property {
	std::string name;
	enum obs_property_type type = OBS_PROPERTY_LIST;
	bool enabled = true;
	enum obs_combo_format format = OBS_COMBO_FORMAT_STRING;
	struct ListItem {
		std::string name;
		bool disabled = false;
		long long iVal = 0;
		double fVal = 0.0;
		std::string sVal;
	};
	std::vector<ListItem> listItems;
	int buttonClicks = 0;
};

struct obs_properties {
	std::vector<obs_property> props;
};

struct obs_canvas {
	std::atomic<int> refs{1};
	std::string name;
	std::string uuid;
	uint32_t flags = 0;
	struct obs_video_info videoInfo{60, 1, 1920, 1080, 1920, 1080};
	bool removed = false;
	signal_handler sh;
	std::vector<obs_source_t *> scenes; // non-owning; owned by MockObsState::sources
};

struct obs_weak_source {
	std::atomic<int> refs{1};
	obs_source_t *source = nullptr;
};

struct obs_scene_item {
	std::atomic<int> refs{1};
	int64_t id = 0;
	obs_scene_t *scene = nullptr;
	obs_source_t *source = nullptr;
	bool visible = true;
	bool locked = false;
	struct obs_transform_info transform{};
	struct obs_sceneitem_crop crop{};
	enum obs_blending_type blendMode = OBS_BLEND_NORMAL;
	enum obs_blending_method blendMethod = OBS_BLEND_METHOD_DEFAULT;
	obs_data_t *privateSettings = nullptr;
};

struct obs_scene {
	std::atomic<int> refs{1};
	obs_source_t *source = nullptr;
	std::vector<obs_sceneitem_t *> items; // owning ref
	int64_t nextItemId = 1;
};

struct obs_source {
	std::atomic<int> refs{1};
	std::string name;
	std::string uuid;
	std::string id;
	std::string unversionedId;
	enum obs_source_type type = OBS_SOURCE_TYPE_INPUT;
	uint32_t outputFlags = 0;
	obs_canvas_t *canvas = nullptr; // non-owning
	bool isGroup = false;
	bool active = true;
	bool showing = true;
	bool removed = false;
	bool enabled = true;
	bool configurable = true;
	bool transitionFixed = false;
	float transitionTime = 0.0f;
	uint32_t width = 1920;
	uint32_t height = 1080;
	bool muted = false;
	float volume = 1.0f;
	float balance = 0.5f;
	int64_t syncOffsetNs = 0;
	uint32_t audioMixers = 0x3;
	enum obs_monitoring_type monitoringType = OBS_MONITORING_TYPE_NONE;
	enum obs_deinterlace_mode deinterlaceMode = OBS_DEINTERLACE_MODE_DISABLE;
	enum obs_deinterlace_field_order deinterlaceFieldOrder = OBS_DEINTERLACE_FIELD_ORDER_TOP;
	enum obs_media_state mediaState = OBS_MEDIA_STATE_STOPPED;
	int64_t mediaDurationMs = 0;
	int64_t mediaCursorMs = 0;
	obs_data_t *settings = nullptr;
	obs_data_t *privateSettings = nullptr;
	obs_source_t *parentFilterSource = nullptr;
	std::vector<obs_source_t *> filters; // owning ref
	obs_scene_t *scene = nullptr;        // owning ref if scene/group
	obs_weak_source_t *weak = nullptr;
	signal_handler sh;
};

struct video_output {
	uint64_t frameTimeNs = 16666667ULL;
	uint32_t skippedFrames = 2;
	uint32_t totalFrames = 1200;
};

struct obs_encoder {
	std::atomic<int> refs{1};
	std::string name;
	uint32_t frameRateDivisor = 1;
};
struct obs_weak_encoder {
	std::atomic<int> refs{1};
	obs_encoder_t *encoder = nullptr;
};

struct obs_output {
	std::atomic<int> refs{1};
	std::string name;
	std::string id;
	uint32_t width = 1920;
	uint32_t height = 1080;
	uint32_t flags = OBS_OUTPUT_VIDEO | OBS_OUTPUT_AUDIO | OBS_OUTPUT_ENCODED;
	bool active = false;
	bool paused = false;
	bool reconnecting = false;
	float congestion = 0.0f;
	uint64_t totalBytes = 102400;
	int framesDropped = 0;
	int totalFrames = 600;
	obs_data_t *settings = nullptr;
	signal_handler sh;
};
struct obs_weak_output {
	std::atomic<int> refs{1};
	obs_output_t *output = nullptr;
};

struct obs_service {
	std::atomic<int> refs{1};
	std::string name = "default_service";
	std::string type = "rtmp_common";
	obs_data_t *settings = nullptr;
};
struct obs_weak_service {
	std::atomic<int> refs{1};
	obs_service_t *service = nullptr;
};

struct obs_hotkey {
	obs_hotkey_id id = 1;
	std::string name;
	enum obs_hotkey_registerer_type regType = OBS_HOTKEY_REGISTERER_FRONTEND;
	void *registerer = nullptr;
	int triggerCount = 0;
};

struct gs_texture_render {
	uint32_t cx = 0;
	uint32_t cy = 0;
};
struct gs_stage_surface {
	uint32_t width = 0;
	uint32_t height = 0;
	std::vector<uint8_t> pixels;
};
struct gs_texture {
	int dummy = 0;
};

// ============================================================================
// Global Mock OBS State + Plugin Singletons
// ============================================================================

namespace {

struct MockObsState {
	signal_handler coreSignals;
	proc_handler coreProcs;
	std::vector<std::pair<obs_frontend_event_cb, void *>> frontendCallbacks;

	config_data appConfig;
	config_data profileConfig;
	video_output video;
	obs_video_info videoInfo{60, 1, 1920, 1080, 1920, 1080};

	std::vector<obs_canvas_t *> canvases;
	std::vector<obs_source_t *> sources;
	std::vector<obs_source_t *> transitions;
	std::vector<obs_output_t *> outputs;
	std::vector<obs_hotkey> hotkeys;
	obs_service_t *service = nullptr;

	obs_source_t *currentProgramScene = nullptr;
	obs_source_t *currentPreviewScene = nullptr;
	obs_source_t *currentTransition = nullptr;
	int transitionDurationMs = 300;
	bool studioMode = true;
	bool streamActive = false;
	bool recordActive = false;
	bool recordPaused = false;
	bool replayActive = false;
	bool virtualCamActive = false;

	std::vector<std::string> sceneCollections{"Main Collection", "Backup"};
	std::string currentSceneCollection = "Main Collection";
	std::vector<std::string> profiles{"Default", "Streaming"};
	std::string currentProfile = "Default";
	std::string configDir;
	std::string recordDir = "/tmp/obs-ws-recordings";
	std::string lastReplayFile = "/tmp/obs-ws-recordings/replay.mkv";
	std::string lastScreenshotFile = "/tmp/obs-ws-recordings/shot.png";

	int nextUuidSeq = 100;
	os_cpu_usage_info_t cpuUsageInfo{14.25};

	ConfigPtr config;
	EventHandlerPtr eventHandler;
	WebSocketApiPtr webSocketApi;
	WebSocketServerPtr webSocketServer;

	std::mutex capturedMtx;
	std::vector<MockObs::CapturedEvent> capturedEvents;
	std::function<void(const MockObs::CapturedEvent &)> broadcastSink;
	std::shared_ptr<int> dummyConnOwner;
};

MockObsState &State()
{
	static MockObsState s;
	return s;
}

std::string NextUuid(const char *prefix)
{
	return std::string(prefix) + "-" + std::to_string(++State().nextUuidSeq);
}

void ClearObsDataItems(obs_data_t *d)
{
	for (auto &it : d->items) {
		if (it.objVal)
			obs_data_release(it.objVal);
		if (it.arrVal)
			obs_data_array_release(it.arrVal);
	}
	d->items.clear();
}

obs_data_item *FindOrAddDataItem(obs_data_t *d, const char *name)
{
	for (auto &it : d->items) {
		if (it.name == name)
			return &it;
	}
	d->items.push_back(obs_data_item{});
	auto &it = d->items.back();
	it.parent = d;
	it.name = name ? name : "";
	it.hasUserValue = true;
	return &it;
}

obs_source_t *CreateSourceInternal(const char *id, const char *name, enum obs_source_type type, obs_canvas_t *canvas,
				   bool isGroup, uint32_t flags, obs_data_t *settings, const char *uuidOverride = nullptr)
{
	auto *src = new obs_source();
	src->name = name ? name : "";
	src->uuid = uuidOverride ? uuidOverride : NextUuid("uuid-src");
	src->id = id ? id : "";
	src->unversionedId = src->id;
	if (auto pos = src->unversionedId.rfind("_v"); pos != std::string::npos)
		src->unversionedId.resize(pos);
	src->type = type;
	src->outputFlags = flags;
	src->canvas = canvas;
	src->isGroup = isGroup;
	src->settings = obs_data_create();
	if (settings)
		obs_data_apply(src->settings, settings);
	src->privateSettings = obs_data_create();
	src->weak = new obs_weak_source();
	src->weak->source = src;
	if (type == OBS_SOURCE_TYPE_SCENE) {
		src->scene = new obs_scene();
		src->scene->source = src;
	}
	return src;
}

void DestroyStateObjects()
{
	auto &st = State();
	st.eventHandler.reset();
	st.webSocketApi.reset();
	st.webSocketServer.reset();
	st.config.reset();

	st.currentProgramScene = nullptr;
	st.currentPreviewScene = nullptr;
	st.currentTransition = nullptr;
	st.frontendCallbacks.clear();

	for (auto *t : st.transitions)
		obs_source_release(t);
	st.transitions.clear();

	for (auto *s : st.sources)
		obs_source_release(s);
	st.sources.clear();

	for (auto *c : st.canvases) {
		c->scenes.clear();
		obs_canvas_release(c);
	}
	st.canvases.clear();

	for (auto *o : st.outputs)
		obs_output_release(o);
	st.outputs.clear();

	if (st.service) {
		obs_service_release(st.service);
		st.service = nullptr;
	}

	st.coreSignals.entries.clear();
	st.coreProcs.procs.clear();
	st.hotkeys.clear();
	st.appConfig.values.clear();
	st.appConfig.defaults.clear();
	st.profileConfig.values.clear();
	st.profileConfig.defaults.clear();
}

} // namespace

// ============================================================================
// MockObs public harness control
// ============================================================================

namespace MockObs {

void Reset(const std::string &configDir)
{
	DestroyStateObjects();
	auto &st = State();
	st.nextUuidSeq = 100;
	st.studioMode = true;
	st.streamActive = false;
	st.recordActive = false;
	st.recordPaused = false;
	st.replayActive = false;
	st.virtualCamActive = false;
	st.transitionDurationMs = 300;
	st.sceneCollections = {"Main Collection", "Backup"};
	st.currentSceneCollection = "Main Collection";
	st.profiles = {"Default", "Streaming"};
	st.currentProfile = "Default";
	st.configDir = configDir.empty()
			       ? (std::string("/tmp/obs-ws-mock-cfg-") + std::to_string(static_cast<long>(getpid())))
			       : configDir;
	std::error_code ec;
	std::filesystem::remove_all(st.configDir, ec);
	std::filesystem::create_directories(st.configDir, ec);

	st.profileConfig.defaults[{"Video", "BaseCX"}] = "1920";
	st.profileConfig.defaults[{"Video", "BaseCY"}] = "1080";
	st.profileConfig.values[{"SimpleOutput", "FilePath"}] = st.recordDir;

	// Canvases
	auto *mainCanvas = new obs_canvas();
	mainCanvas->name = "Main";
	mainCanvas->uuid = "canvas-main";
	mainCanvas->flags = MAIN | ACTIVATE | MIX_AUDIO | SCENE_REF;
	mainCanvas->videoInfo = {60, 1, 1920, 1080, 1920, 1080};
	st.canvases.push_back(mainCanvas);

	auto *vertCanvas = new obs_canvas();
	vertCanvas->name = "Vertical";
	vertCanvas->uuid = "canvas-vertical";
	vertCanvas->flags = ACTIVATE;
	vertCanvas->videoInfo = {60, 1, 1080, 1920, 1080, 1920};
	st.canvases.push_back(vertCanvas);

	// Scenes
	auto *scene1 = CreateSourceInternal("scene", "Scene 1", OBS_SOURCE_TYPE_SCENE, mainCanvas, false, 0, nullptr,
					    "uuid-scene-1");
	auto *scene2 = CreateSourceInternal("scene", "Scene 2", OBS_SOURCE_TYPE_SCENE, mainCanvas, false, 0, nullptr,
					    "uuid-scene-2");
	auto *group1 = CreateSourceInternal("group", "Group 1", OBS_SOURCE_TYPE_SCENE, mainCanvas, true, 0, nullptr,
					    "uuid-group-1");
	auto *vscene1 = CreateSourceInternal("scene", "Vertical Scene", OBS_SOURCE_TYPE_SCENE, vertCanvas, false, 0,
					     nullptr, "uuid-vscene-1");
	st.sources.push_back(scene1);
	st.sources.push_back(scene2);
	st.sources.push_back(group1);
	st.sources.push_back(vscene1);
	mainCanvas->scenes = {scene1, scene2, group1};
	vertCanvas->scenes = {vscene1};
	st.currentProgramScene = scene1;
	st.currentPreviewScene = scene2;

	// Inputs
	auto *colorSettings = obs_data_create();
	obs_data_set_int(colorSettings, "color", 0xFF00FF00LL);
	obs_data_set_int(colorSettings, "width", 1920);
	obs_data_set_int(colorSettings, "height", 1080);
	auto *colorSrc = CreateSourceInternal("color_source_v3", "Color Source", OBS_SOURCE_TYPE_INPUT, mainCanvas,
					      false, 0, colorSettings, "uuid-color");
	obs_data_release(colorSettings);

	auto *micSrc = CreateSourceInternal("pulse_input_capture", "Mic/Aux", OBS_SOURCE_TYPE_INPUT, mainCanvas, false,
					    OBS_SOURCE_AUDIO, nullptr, "uuid-mic");
	micSrc->audioMixers = 0x03; // tracks 1 and 2
	micSrc->volume = 1.0f;

	auto *gainSettings = obs_data_create();
	obs_data_set_double(gainSettings, "db", 3.5);
	auto *gainFilter = CreateSourceInternal("gain_filter", "Gain", OBS_SOURCE_TYPE_FILTER, nullptr, false, 0,
						gainSettings, "uuid-filter-gain");
	obs_data_release(gainSettings);
	gainFilter->parentFilterSource = micSrc;
	micSrc->filters.push_back(gainFilter);

	auto *mediaSrc = CreateSourceInternal("ffmpeg_source", "Media Source", OBS_SOURCE_TYPE_INPUT, mainCanvas, false,
					      OBS_SOURCE_AUDIO | OBS_SOURCE_ASYNC, nullptr, "uuid-media");
	mediaSrc->mediaState = OBS_MEDIA_STATE_PLAYING;
	mediaSrc->mediaDurationMs = 120000;
	mediaSrc->mediaCursorMs = 15000;

	st.sources.push_back(colorSrc);
	st.sources.push_back(micSrc);
	st.sources.push_back(mediaSrc);

	// Scene items on Scene 1
	(void)obs_scene_add(scene1->scene, colorSrc);
	(void)obs_scene_add(scene1->scene, micSrc);

	// Transitions
	auto *fade = CreateSourceInternal("fade_transition", "Fade", OBS_SOURCE_TYPE_TRANSITION, nullptr, false, 0,
					  nullptr, "uuid-trans-fade");
	fade->configurable = false;
	fade->transitionFixed = false;
	auto *cut = CreateSourceInternal("cut_transition", "Cut", OBS_SOURCE_TYPE_TRANSITION, nullptr, false, 0,
					 nullptr, "uuid-trans-cut");
	cut->configurable = false;
	cut->transitionFixed = true;
	st.transitions = {fade, cut};
	st.currentTransition = fade;

	// Outputs
	auto makeOut = [&](const char *name, const char *id, uint32_t flags) {
		auto *o = new obs_output();
		o->name = name;
		o->id = id;
		o->flags = flags;
		o->settings = obs_data_create();
		st.outputs.push_back(o);
		return o;
	};
	makeOut("adv_stream", "rtmp_output", OBS_OUTPUT_VIDEO | OBS_OUTPUT_AUDIO | OBS_OUTPUT_ENCODED | OBS_OUTPUT_SERVICE);
	auto *rec = makeOut("adv_file_output", "ffmpeg_muxer", OBS_OUTPUT_VIDEO | OBS_OUTPUT_AUDIO | OBS_OUTPUT_ENCODED);
	obs_data_set_string(rec->settings, "path", "/tmp/obs-ws-recordings/2026-12-17.mkv");
	makeOut("replay_buffer", "replay_buffer", OBS_OUTPUT_VIDEO | OBS_OUTPUT_AUDIO | OBS_OUTPUT_ENCODED);
	makeOut("virtualcam_output", "virtualcam_output", OBS_OUTPUT_VIDEO);

	// Service & hotkeys
	st.service = new obs_service();
	st.service->settings = obs_data_create();
	obs_data_set_string(st.service->settings, "server", "rtmp://live.example.invalid/app");
	obs_data_set_string(st.service->settings, "key", "secret_key");

	st.hotkeys.push_back(obs_hotkey{1, "OBSBasic.StartRecording", OBS_HOTKEY_REGISTERER_FRONTEND, nullptr, 0});

	// Wire real plugin singletons (Config, WebSocketServer, WebSocketApi, EventHandler)
	st.config = std::make_shared<Config>();
	st.config->AuthRequired = false;
	st.config->ServerPassword = "";
	st.config->DebugEnabled = false;

	st.webSocketServer = std::make_shared<WebSocketServer>();
	st.webSocketServer->SetObsReady(true);

	st.webSocketApi = std::make_shared<WebSocketApi>();
	st.webSocketApi->SetObsReady(true);
	st.webSocketApi->SetVendorEventCallback([](std::string vendorName, std::string eventType, obs_data_t *eventData) {
		constexpr auto &meta = ObsWebSocket::Protocol::EventRuntimeInfo<ObsWebSocket::Protocol::VendorEventEvent>::meta;
		ObsWebSocket::Protocol::VendorEventEventData payload{
			.vendorName = std::move(vendorName),
			.eventType = std::move(eventType),
			.eventData = Utils::Json::ObsDataToRawJson(eventData),
		};
		const std::string payloadJson = rfl::json::write(payload);
		State().webSocketServer->BroadcastEvent(meta.subscription, std::string(meta.eventType), payloadJson);
		State().webSocketApi->BroadcastEvent(meta.subscription, std::string(meta.eventType), payloadJson);
	});

	st.eventHandler = std::make_shared<EventHandler>();
	st.eventHandler->SetEventCallback([](uint64_t intent, std::string eventType, std::string eventDataJson, uint8_t rpcVersion) {
		State().webSocketServer->BroadcastEvent(intent, eventType, eventDataJson, rpcVersion);
		State().webSocketApi->BroadcastEvent(intent, eventType, eventDataJson, rpcVersion);
	});
	st.eventHandler->SetObsReadyCallback([](bool ready) {
		State().webSocketServer->SetObsReady(ready);
		State().webSocketApi->SetObsReady(ready);
	});

	// Connect signals on seeded sources & mark OBS finished loading
	EmitFrontendEvent(OBS_FRONTEND_EVENT_FINISHED_LOADING);
	for (auto *src : st.sources) {
		calldata_t cd = {nullptr, 0, 0, false};
		calldata_set_ptr(&cd, "source", src);
		// Trigger connect without polluting captured events (cleared right after)
		signal_handler_signal(&st.coreSignals, "source_create", &cd);
		calldata_free(&cd);
	}
	ClearCapturedEvents();
}

void Shutdown()
{
	DestroyStateObjects();
	std::lock_guard<std::mutex> lock(State().capturedMtx);
	State().capturedEvents.clear();
	State().broadcastSink = nullptr;
}

void SetBroadcastEventSink(std::function<void(const CapturedEvent &)> sink)
{
	std::lock_guard<std::mutex> lock(State().capturedMtx);
	State().broadcastSink = std::move(sink);
}

const std::vector<CapturedEvent> &GetCapturedEvents()
{
	if (State().webSocketServer)
		State().webSocketServer->GetThreadPool()->waitForDone();
	return State().capturedEvents;
}

void ClearCapturedEvents()
{
	if (State().webSocketServer)
		State().webSocketServer->GetThreadPool()->waitForDone();
	std::lock_guard<std::mutex> lock(State().capturedMtx);
	State().capturedEvents.clear();
}

void EmitFrontendEvent(enum obs_frontend_event ev)
{
	auto cbs = State().frontendCallbacks;
	for (auto &[cb, priv] : cbs)
		cb(ev, priv);
}

obs_source_t *FindSourceByNameRaw(const std::string &name)
{
	for (auto *s : State().sources) {
		if (!s->removed && s->name == name)
			return s;
	}
	return nullptr;
}

obs_scene_t *FindSceneByNameRaw(const std::string &name)
{
	auto *s = FindSourceByNameRaw(name);
	return (s && s->type == OBS_SOURCE_TYPE_SCENE) ? s->scene : nullptr;
}

obs_canvas_t *FindCanvasByUuidRaw(const std::string &uuid)
{
	for (auto *c : State().canvases) {
		if (c->uuid == uuid)
			return c;
	}
	return nullptr;
}

} // namespace MockObs

// ============================================================================
// Plugin globals + WebSocketServer transport stub + Utils::Platform stub
// ============================================================================

os_cpu_usage_info_t *GetCpuUsageInfo() { return &State().cpuUsageInfo; }
ConfigPtr GetConfig() { return State().config; }
EventHandlerPtr GetEventHandler() { return State().eventHandler; }
WebSocketApiPtr GetWebSocketApi() { return State().webSocketApi; }
WebSocketServerPtr GetWebSocketServer() { return State().webSocketServer; }
bool IsDebugEnabled() { return State().config ? State().config->DebugEnabled.load() : false; }
bool IsServerOffBySafeMode() { return false; }
void ClearServerOffBySafeMode() {}

WebSocketServer::WebSocketServer()
{
	_server.listening = true;
	State().dummyConnOwner = std::make_shared<int>(1);
	auto captureSession = std::make_shared<WebSocketSession>();
	captureSession->SetIsIdentified(true);
	captureSession->SetEncoding(WebSocketEncoding::Json);
	captureSession->SetEventSubscriptions(
		EventSubscription::All | EventSubscription::InputVolumeMeters |
		EventSubscription::InputActiveStateChanged | EventSubscription::InputShowStateChanged |
		EventSubscription::SceneItemTransformChanged);
	_sessions[websocketpp::connection_hdl(State().dummyConnOwner)] = captureSession;

	_server.on_send = [](const std::string &wireJson, websocketpp::frame::opcode::value) {
		auto env = rfl::json::read<ObsWebSocket::Protocol::IncomingWireEnvelope>(wireJson);
		if (!env || !env->d.has_value())
			return;
		auto d = rfl::json::read<ObsWebSocket::Protocol::EventData>(env->d->str());
		if (!d)
			return;
		MockObs::CapturedEvent ev{
			d->eventIntent,
			d->eventType.value(),
			d->eventData.has_value() ? d->eventData->str() : std::string{},
			0,
		};
		std::function<void(const MockObs::CapturedEvent &)> sink;
		{
			std::lock_guard<std::mutex> lock(State().capturedMtx);
			State().capturedEvents.push_back(ev);
			sink = State().broadcastSink;
		}
		if (sink)
			sink(ev);
	};
}
WebSocketServer::~WebSocketServer() { _threadPool.waitForDone(); }
void WebSocketServer::Start() {}
void WebSocketServer::Stop() {}
void WebSocketServer::InvalidateSession(websocketpp::connection_hdl) {}
std::vector<WebSocketServer::WebSocketSessionState> WebSocketServer::GetWebSocketSessions() { return {}; }

std::string Utils::Platform::GetLocalAddress() { return "127.0.0.1"; }
QString Utils::Platform::GetCommandLineArgument(QString) { return QString(); }
bool Utils::Platform::GetCommandLineFlagSet(QString) { return false; }
void Utils::Platform::SendTrayNotification(QSystemTrayIcon::MessageIcon, QString, QString) {}

// ============================================================================
// C API implementations
// ============================================================================

extern "C" {

// calldata
void calldata_init(calldata_t *data)
{
	data->impl = nullptr;
	data->reserved1 = 0;
	data->reserved2 = 0;
	data->reserved3 = false;
}
void calldata_free(calldata_t *data)
{
	if (data && data->impl) {
		delete static_cast<CalldataImpl *>(data->impl);
		data->impl = nullptr;
	}
}
void calldata_set_int(calldata_t *data, const char *name, long long val) { EnsureCalldata(data)->ints[name] = val; }
void calldata_set_float(calldata_t *data, const char *name, double val) { EnsureCalldata(data)->floats[name] = val; }
void calldata_set_bool(calldata_t *data, const char *name, bool val) { EnsureCalldata(data)->bools[name] = val; }
void calldata_set_ptr(calldata_t *data, const char *name, void *ptr) { EnsureCalldata(data)->ptrs[name] = ptr; }
void calldata_set_string(calldata_t *data, const char *name, const char *str)
{
	EnsureCalldata(data)->strings[name] = str ? str : "";
}
bool calldata_get_ptr(const calldata_t *data, const char *name, void **ptr)
{
	if (!data || !data->impl)
		return false;
	auto &m = static_cast<CalldataImpl *>(data->impl)->ptrs;
	auto it = m.find(name);
	if (it == m.end())
		return false;
	*ptr = it->second;
	return true;
}
bool calldata_get_string(const calldata_t *data, const char *name, const char **str)
{
	if (!data || !data->impl)
		return false;
	auto &m = static_cast<CalldataImpl *>(data->impl)->strings;
	auto it = m.find(name);
	if (it == m.end())
		return false;
	*str = it->second.c_str();
	return true;
}
long long calldata_int(const calldata_t *data, const char *name)
{
	if (!data || !data->impl)
		return 0;
	auto &m = static_cast<CalldataImpl *>(data->impl)->ints;
	auto it = m.find(name);
	return it != m.end() ? it->second : 0;
}
double calldata_float(const calldata_t *data, const char *name)
{
	if (!data || !data->impl)
		return 0.0;
	auto &m = static_cast<CalldataImpl *>(data->impl)->floats;
	auto it = m.find(name);
	return it != m.end() ? it->second : 0.0;
}
bool calldata_bool(const calldata_t *data, const char *name)
{
	if (!data || !data->impl)
		return false;
	auto &m = static_cast<CalldataImpl *>(data->impl)->bools;
	auto it = m.find(name);
	return it != m.end() ? it->second : false;
}
void *calldata_ptr(const calldata_t *data, const char *name)
{
	void *p = nullptr;
	calldata_get_ptr(data, name, &p);
	return p;
}
const char *calldata_string(const calldata_t *data, const char *name)
{
	const char *s = nullptr;
	if (!calldata_get_string(data, name, &s))
		return "";
	return s;
}

// signal_handler & proc_handler
signal_handler_t *signal_handler_create(void) { return new signal_handler(); }
void signal_handler_destroy(signal_handler_t *sh) { delete sh; }
void signal_handler_connect(signal_handler_t *sh, const char *signal, signal_callback_t cb, void *data)
{
	if (!sh || !signal || !cb)
		return;
	std::lock_guard<std::mutex> lock(sh->mtx);
	sh->entries.push_back({signal, cb, data});
}
void signal_handler_disconnect(signal_handler_t *sh, const char *signal, signal_callback_t cb, void *data)
{
	if (!sh || !signal)
		return;
	std::lock_guard<std::mutex> lock(sh->mtx);
	sh->entries.erase(std::remove_if(sh->entries.begin(), sh->entries.end(),
					 [&](const signal_handler::Entry &e) {
						 return e.signal == signal && e.cb == cb && e.data == data;
					 }),
			  sh->entries.end());
}
void signal_handler_signal(signal_handler_t *sh, const char *signal, calldata_t *cd)
{
	if (!sh || !signal)
		return;
	std::vector<signal_handler::Entry> snapshot;
	{
		std::lock_guard<std::mutex> lock(sh->mtx);
		for (const auto &e : sh->entries) {
			if (e.signal == signal)
				snapshot.push_back(e);
		}
	}
	for (const auto &e : snapshot)
		e.cb(e.data, cd);
}

static std::string ExtractProcName(const char *decl)
{
	if (!decl)
		return {};
	std::string s(decl);
	auto paren = s.find('(');
	if (paren != std::string::npos)
		s.resize(paren);
	auto sp = s.rfind(' ');
	if (sp != std::string::npos)
		s = s.substr(sp + 1);
	return s;
}

proc_handler_t *proc_handler_create(void) { return new proc_handler(); }
void proc_handler_destroy(proc_handler_t *ph) { delete ph; }
void proc_handler_add(proc_handler_t *ph, const char *decl, proc_handler_proc_t proc, void *data)
{
	if (!ph || !decl || !proc)
		return;
	std::lock_guard<std::mutex> lock(ph->mtx);
	ph->procs[ExtractProcName(decl)] = {proc, data};
}
bool proc_handler_call(proc_handler_t *ph, const char *name, calldata_t *params)
{
	if (!ph || !name)
		return false;
	proc_handler::Entry entry{nullptr, nullptr};
	{
		std::lock_guard<std::mutex> lock(ph->mtx);
		auto it = ph->procs.find(name);
		if (it == ph->procs.end())
			return false;
		entry = it->second;
	}
	entry.proc(entry.data, params);
	return true;
}

// obs_data
obs_data_t *obs_data_create(void) { return new obs_data(); }
void obs_data_addref(obs_data_t *data)
{
	if (data)
		++data->refs;
}
void obs_data_release(obs_data_t *data)
{
	if (data && --data->refs == 0) {
		ClearObsDataItems(data);
		delete data;
	}
}
void obs_data_apply(obs_data_t *target, obs_data_t *apply_data)
{
	if (!target || !apply_data)
		return;
	for (const auto &it : apply_data->items) {
		switch (it.type) {
		case OBS_DATA_STRING:
			obs_data_set_string(target, it.name.c_str(), it.strVal.c_str());
			break;
		case OBS_DATA_NUMBER:
			if (it.numType == OBS_DATA_NUM_INT)
				obs_data_set_int(target, it.name.c_str(), it.intVal);
			else
				obs_data_set_double(target, it.name.c_str(), it.dblVal);
			break;
		case OBS_DATA_BOOLEAN:
			obs_data_set_bool(target, it.name.c_str(), it.boolVal);
			break;
		case OBS_DATA_OBJECT:
			obs_data_set_obj(target, it.name.c_str(), it.objVal);
			break;
		case OBS_DATA_ARRAY:
			obs_data_set_array(target, it.name.c_str(), it.arrVal);
			break;
		default:
			break;
		}
	}
}
void obs_data_erase(obs_data_t *data, const char *name)
{
	if (!data || !name)
		return;
	for (auto it = data->items.begin(); it != data->items.end(); ++it) {
		if (it->name == name) {
			if (it->objVal)
				obs_data_release(it->objVal);
			if (it->arrVal)
				obs_data_array_release(it->arrVal);
			data->items.erase(it);
			return;
		}
	}
}
bool obs_data_has_user_value(obs_data_t *data, const char *name)
{
	if (!data || !name)
		return false;
	for (const auto &it : data->items) {
		if (it.name == name && it.hasUserValue)
			return true;
	}
	return false;
}
const char *obs_data_get_string(obs_data_t *data, const char *name)
{
	if (!data || !name)
		return "";
	for (const auto &it : data->items) {
		if (it.name == name && it.type == OBS_DATA_STRING)
			return it.strVal.c_str();
	}
	return "";
}
long long obs_data_get_int(obs_data_t *data, const char *name)
{
	if (!data || !name)
		return 0;
	for (const auto &it : data->items) {
		if (it.name == name && it.type == OBS_DATA_NUMBER)
			return it.numType == OBS_DATA_NUM_INT ? it.intVal : static_cast<long long>(it.dblVal);
	}
	return 0;
}
double obs_data_get_double(obs_data_t *data, const char *name)
{
	if (!data || !name)
		return 0.0;
	for (const auto &it : data->items) {
		if (it.name == name && it.type == OBS_DATA_NUMBER)
			return it.numType == OBS_DATA_NUM_DOUBLE ? it.dblVal : static_cast<double>(it.intVal);
	}
	return 0.0;
}
bool obs_data_get_bool(obs_data_t *data, const char *name)
{
	if (!data || !name)
		return false;
	for (const auto &it : data->items) {
		if (it.name == name && it.type == OBS_DATA_BOOLEAN)
			return it.boolVal;
	}
	return false;
}
obs_data_t *obs_data_get_obj(obs_data_t *data, const char *name)
{
	if (!data || !name)
		return nullptr;
	for (const auto &it : data->items) {
		if (it.name == name && it.type == OBS_DATA_OBJECT && it.objVal) {
			obs_data_addref(it.objVal);
			return it.objVal;
		}
	}
	return nullptr;
}
obs_data_array_t *obs_data_get_array(obs_data_t *data, const char *name)
{
	if (!data || !name)
		return nullptr;
	for (const auto &it : data->items) {
		if (it.name == name && it.type == OBS_DATA_ARRAY && it.arrVal) {
			obs_data_array_addref(it.arrVal);
			return it.arrVal;
		}
	}
	return nullptr;
}
void obs_data_set_string(obs_data_t *data, const char *name, const char *val)
{
	if (!data || !name)
		return;
	auto *it = FindOrAddDataItem(data, name);
	it->type = OBS_DATA_STRING;
	it->strVal = val ? val : "";
	it->hasUserValue = true;
}
void obs_data_set_int(obs_data_t *data, const char *name, long long val)
{
	if (!data || !name)
		return;
	auto *it = FindOrAddDataItem(data, name);
	it->type = OBS_DATA_NUMBER;
	it->numType = OBS_DATA_NUM_INT;
	it->intVal = val;
	it->hasUserValue = true;
}
void obs_data_set_double(obs_data_t *data, const char *name, double val)
{
	if (!data || !name)
		return;
	auto *it = FindOrAddDataItem(data, name);
	it->type = OBS_DATA_NUMBER;
	it->numType = OBS_DATA_NUM_DOUBLE;
	it->dblVal = val;
	it->hasUserValue = true;
}
void obs_data_set_bool(obs_data_t *data, const char *name, bool val)
{
	if (!data || !name)
		return;
	auto *it = FindOrAddDataItem(data, name);
	it->type = OBS_DATA_BOOLEAN;
	it->boolVal = val;
	it->hasUserValue = true;
}
void obs_data_set_obj(obs_data_t *data, const char *name, obs_data_t *obj)
{
	if (!data || !name)
		return;
	auto *it = FindOrAddDataItem(data, name);
	if (it->objVal)
		obs_data_release(it->objVal);
	it->type = obj ? OBS_DATA_OBJECT : OBS_DATA_NULL;
	it->objVal = obj;
	if (obj)
		obs_data_addref(obj);
	it->hasUserValue = true;
}
void obs_data_set_array(obs_data_t *data, const char *name, obs_data_array_t *array)
{
	if (!data || !name)
		return;
	auto *it = FindOrAddDataItem(data, name);
	if (it->arrVal)
		obs_data_array_release(it->arrVal);
	it->type = OBS_DATA_ARRAY;
	it->arrVal = array;
	if (array)
		obs_data_array_addref(array);
	it->hasUserValue = true;
}
const char *obs_data_get_json(obs_data_t *data)
{
	if (!data)
		return "{}";
	data->jsonCache = rfl::json::write(rfl::Generic(Utils::Json::ObsDataToGenericObject(data)));
	return data->jsonCache.c_str();
}

obs_data_array_t *obs_data_array_create(void) { return new obs_data_array(); }
void obs_data_array_addref(obs_data_array_t *array)
{
	if (array)
		++array->refs;
}
void obs_data_array_release(obs_data_array_t *array)
{
	if (array && --array->refs == 0) {
		for (auto *item : array->items)
			obs_data_release(item);
		delete array;
	}
}
size_t obs_data_array_count(obs_data_array_t *array) { return array ? array->items.size() : 0; }
obs_data_t *obs_data_array_item(obs_data_array_t *array, size_t idx)
{
	if (!array || idx >= array->items.size())
		return nullptr;
	obs_data_addref(array->items[idx]);
	return array->items[idx];
}
void obs_data_array_push_back(obs_data_array_t *array, obs_data_t *obj)
{
	if (!array || !obj)
		return;
	obs_data_addref(obj);
	array->items.push_back(obj);
}

obs_data_item_t *obs_data_first(obs_data_t *data)
{
	if (!data || data->items.empty())
		return nullptr;
	auto *handle = new obs_data_item(data->items[0]);
	handle->parent = data;
	handle->index = 0;
	handle->ownedByIterator = true;
	return handle;
}
obs_data_item_t *obs_data_item_byname(obs_data_t *data, const char *name)
{
	if (!data || !name)
		return nullptr;
	for (size_t i = 0; i < data->items.size(); ++i) {
		if (data->items[i].name == name) {
			auto *handle = new obs_data_item(data->items[i]);
			handle->parent = data;
			handle->index = i;
			handle->ownedByIterator = true;
			return handle;
		}
	}
	return nullptr;
}
bool obs_data_item_next(obs_data_item_t **item)
{
	if (!item || !*item)
		return false;
	obs_data_item_t *cur = *item;
	size_t nextIdx = cur->index + 1;
	obs_data_t *parent = cur->parent;
	delete cur;
	if (!parent || nextIdx >= parent->items.size()) {
		*item = nullptr;
		return false;
	}
	auto *next = new obs_data_item(parent->items[nextIdx]);
	next->parent = parent;
	next->index = nextIdx;
	next->ownedByIterator = true;
	*item = next;
	return true;
}
void obs_data_item_release(obs_data_item_t **item)
{
	if (item && *item) {
		delete *item;
		*item = nullptr;
	}
}
const char *obs_data_item_get_name(obs_data_item_t *item) { return item ? item->name.c_str() : ""; }
enum obs_data_type obs_data_item_gettype(obs_data_item_t *item) { return item ? item->type : OBS_DATA_NULL; }
enum obs_data_number_type obs_data_item_numtype(obs_data_item_t *item)
{
	return item ? item->numType : OBS_DATA_NUM_INVALID;
}
bool obs_data_item_has_user_value(obs_data_item_t *item) { return item && item->hasUserValue; }
const char *obs_data_item_get_string(obs_data_item_t *item) { return item ? item->strVal.c_str() : ""; }
long long obs_data_item_get_int(obs_data_item_t *item) { return item ? item->intVal : 0; }
double obs_data_item_get_double(obs_data_item_t *item) { return item ? item->dblVal : 0.0; }
bool obs_data_item_get_bool(obs_data_item_t *item) { return item && item->boolVal; }
obs_data_t *obs_data_item_get_obj(obs_data_item_t *item)
{
	if (!item || !item->objVal)
		return nullptr;
	obs_data_addref(item->objVal);
	return item->objVal;
}
obs_data_array_t *obs_data_item_get_array(obs_data_item_t *item)
{
	if (!item || !item->arrVal)
		return nullptr;
	obs_data_array_addref(item->arrVal);
	return item->arrVal;
}

// config_t
bool config_has_user_value(config_t *config, const char *section, const char *name)
{
	return config && config->values.count({section ? section : "", name ? name : ""}) > 0;
}
bool config_has_default_value(config_t *config, const char *section, const char *name)
{
	return config && config->defaults.count({section ? section : "", name ? name : ""}) > 0;
}
const char *config_get_string(config_t *config, const char *section, const char *name)
{
	if (!config)
		return nullptr;
	auto key = std::make_pair(std::string(section ? section : ""), std::string(name ? name : ""));
	if (auto it = config->values.find(key); it != config->values.end())
		return it->second.c_str();
	if (auto it = config->defaults.find(key); it != config->defaults.end())
		return it->second.c_str();
	return nullptr;
}
const char *config_get_default_string(config_t *config, const char *section, const char *name)
{
	if (!config)
		return nullptr;
	auto key = std::make_pair(std::string(section ? section : ""), std::string(name ? name : ""));
	if (auto it = config->defaults.find(key); it != config->defaults.end())
		return it->second.c_str();
	return nullptr;
}
bool config_get_bool(config_t *config, const char *section, const char *name)
{
	const char *s = config_get_string(config, section, name);
	return s && (std::strcmp(s, "true") == 0 || std::strcmp(s, "1") == 0);
}
uint64_t config_get_uint(config_t *config, const char *section, const char *name)
{
	const char *s = config_get_string(config, section, name);
	return s ? std::strtoull(s, nullptr, 10) : 0ULL;
}
int64_t config_get_int(config_t *config, const char *section, const char *name)
{
	const char *s = config_get_string(config, section, name);
	return s ? std::strtoll(s, nullptr, 10) : 0LL;
}
void config_set_string(config_t *config, const char *section, const char *name, const char *value)
{
	if (!config)
		return;
	config->values[{section ? section : "", name ? name : ""}] = value ? value : "";
}
void config_set_bool(config_t *config, const char *section, const char *name, bool value)
{
	config_set_string(config, section, name, value ? "true" : "false");
}
void config_set_uint(config_t *config, const char *section, const char *name, uint64_t value)
{
	config_set_string(config, section, name, std::to_string(value).c_str());
}
bool config_remove_value(config_t *config, const char *section, const char *name)
{
	if (!config)
		return false;
	return config->values.erase({section ? section : "", name ? name : ""}) > 0;
}
int config_save(config_t *) { return 0; }
int config_save_safe(config_t *, const char *, const char *) { return 0; }

// Core OBS global queries
uint32_t obs_get_version(void) { return (31u << 24) | (0u << 16) | 2u; }
const char *obs_get_version_string(void) { return "31.0.2"; }
double obs_get_active_fps(void) { return 60.0; }
uint64_t obs_get_average_frame_time_ns(void) { return 1200000ULL; }
uint32_t obs_get_lagged_frames(void) { return 1; }
uint32_t obs_get_total_frames(void) { return 1200; }
video_t *obs_get_video(void) { return &State().video; }
bool obs_get_video_info(struct obs_video_info *ovi)
{
	if (!ovi)
		return false;
	*ovi = State().videoInfo;
	return true;
}
bool obs_video_active(void) { return false; }
uint64_t video_output_get_frame_time(const video_t *video) { return video ? video->frameTimeNs : 16666667ULL; }
uint32_t video_output_get_skipped_frames(const video_t *video) { return video ? video->skippedFrames : 0; }
uint32_t video_output_get_total_frames(const video_t *video) { return video ? video->totalFrames : 0; }
bool obs_audio_monitoring_available(void) { return true; }
signal_handler_t *obs_get_signal_handler(void) { return &State().coreSignals; }
proc_handler_t *obs_get_proc_handler(void) { return &State().coreProcs; }
obs_source_t *obs_get_output_source(uint32_t channel)
{
	if (channel == 3)
		return obs_source_get_ref(MockObs::FindSourceByNameRaw("Mic/Aux"));
	return nullptr;
}
void obs_queue_task(enum obs_task_type, void (*task)(void *), void *param, bool)
{
	if (task)
		task(param);
}
void obs_add_tick_callback(void (*tick)(void *, float), void *param)
{
	if (tick)
		tick(param, 1.0f / 60.0f);
}
void obs_remove_tick_callback(void (*)(void *, float), void *) {}
void obs_enter_graphics(void) {}
void obs_leave_graphics(void) {}

char *obs_module_config_path(const char *file)
{
	std::string p = State().configDir;
	if (file && *file)
		p += "/" + std::string(file);
	return bstrdup(p.c_str());
}
const char *obs_module_text(const char *lookup) { return lookup ? lookup : ""; }

// Canvas API
obs_canvas_t *obs_get_main_canvas(void)
{
	for (auto *c : State().canvases) {
		if (c->flags & MAIN)
			return obs_canvas_get_ref(c);
	}
	return nullptr;
}
obs_canvas_t *obs_get_canvas_by_uuid(const char *uuid)
{
	if (!uuid)
		return nullptr;
	for (auto *c : State().canvases) {
		if (c->uuid == uuid)
			return obs_canvas_get_ref(c);
	}
	return nullptr;
}
obs_canvas_t *obs_canvas_get_ref(obs_canvas_t *canvas)
{
	if (canvas)
		++canvas->refs;
	return canvas;
}
void obs_canvas_release(obs_canvas_t *canvas)
{
	if (canvas && --canvas->refs == 0)
		delete canvas;
}
const char *obs_canvas_get_name(obs_canvas_t *canvas) { return canvas ? canvas->name.c_str() : ""; }
const char *obs_canvas_get_uuid(obs_canvas_t *canvas) { return canvas ? canvas->uuid.c_str() : ""; }
uint32_t obs_canvas_get_flags(obs_canvas_t *canvas) { return canvas ? canvas->flags : 0; }
bool obs_canvas_get_video_info(obs_canvas_t *canvas, struct obs_video_info *ovi)
{
	if (!canvas || !ovi)
		return false;
	*ovi = canvas->videoInfo;
	return true;
}
bool obs_canvas_removed(obs_canvas_t *canvas) { return !canvas || canvas->removed; }
signal_handler_t *obs_canvas_get_signal_handler(obs_canvas_t *canvas) { return canvas ? &canvas->sh : nullptr; }
obs_source_t *obs_canvas_get_source_by_name(obs_canvas_t *canvas, const char *name)
{
	if (!canvas || !name)
		return nullptr;
	for (auto *s : canvas->scenes) {
		if (!s->removed && s->name == name)
			return obs_source_get_ref(s);
	}
	return nullptr;
}
obs_scene_t *obs_canvas_scene_create(obs_canvas_t *canvas, const char *name)
{
	if (!canvas || !name)
		return nullptr;
	auto *src = CreateSourceInternal("scene", name, OBS_SOURCE_TYPE_SCENE, canvas, false, 0, nullptr);
	State().sources.push_back(src);
	canvas->scenes.push_back(src);

	calldata_t cd = {nullptr, 0, 0, false};
	calldata_set_ptr(&cd, "source", src);
	signal_handler_signal(&State().coreSignals, "source_create", &cd);
	calldata_free(&cd);

	return obs_scene_get_ref(src->scene);
}
void obs_canvas_enum_scenes(obs_canvas_t *canvas, bool (*cb)(void *, obs_source_t *), void *param)
{
	if (!canvas || !cb)
		return;
	for (auto *s : canvas->scenes) {
		if (!s->removed && !cb(param, s))
			break;
	}
}
void obs_enum_canvases(bool (*cb)(void *, obs_canvas_t *), void *param)
{
	if (!cb)
		return;
	for (auto *c : State().canvases) {
		if (!cb(param, c))
			break;
	}
}

// Sources
obs_source_t *obs_get_source_by_name(const char *name)
{
	if (!name)
		return nullptr;
	for (auto *s : State().sources) {
		if (!s->removed && s->name == name && (!s->canvas || (s->canvas->flags & MAIN)))
			return obs_source_get_ref(s);
	}
	return nullptr;
}
obs_source_t *obs_get_source_by_uuid(const char *uuid)
{
	if (!uuid)
		return nullptr;
	for (auto *s : State().sources) {
		if (!s->removed && s->uuid == uuid)
			return obs_source_get_ref(s);
	}
	for (auto *t : State().transitions) {
		if (t->uuid == uuid)
			return obs_source_get_ref(t);
	}
	return nullptr;
}
obs_source_t *obs_source_get_ref(obs_source_t *source)
{
	if (source)
		++source->refs;
	return source;
}
void obs_source_release(obs_source_t *source)
{
	if (source && --source->refs == 0) {
		if (source->weak) {
			source->weak->source = nullptr;
			obs_weak_source_release(source->weak);
		}
		for (auto *f : source->filters)
			obs_source_release(f);
		if (source->scene)
			obs_scene_release(source->scene);
		obs_data_release(source->settings);
		obs_data_release(source->privateSettings);
		delete source;
	}
}
void obs_source_remove(obs_source_t *source)
{
	if (!source || source->removed)
		return;
	source->removed = true;
	calldata_t cd = {nullptr, 0, 0, false};
	calldata_set_ptr(&cd, "source", source);
	signal_handler_signal(&State().coreSignals, "source_remove", &cd);
	calldata_free(&cd);
}
bool obs_source_removed(const obs_source_t *source) { return !source || source->removed; }
obs_weak_source_t *obs_source_get_weak_source(obs_source_t *source)
{
	if (!source || !source->weak)
		return nullptr;
	obs_weak_source_addref(source->weak);
	return source->weak;
}
void obs_weak_source_addref(obs_weak_source_t *weak)
{
	if (weak)
		++weak->refs;
}
void obs_weak_source_release(obs_weak_source_t *weak)
{
	if (weak && --weak->refs == 0)
		delete weak;
}
obs_source_t *obs_weak_source_get_source(obs_weak_source_t *weak)
{
	return (weak && weak->source) ? obs_source_get_ref(weak->source) : nullptr;
}
bool obs_weak_source_expired(obs_weak_source_t *weak) { return !weak || !weak->source; }
bool obs_weak_source_references_source(obs_weak_source_t *weak, obs_source_t *source)
{
	return weak && weak->source == source;
}

obs_source_t *obs_source_create(const char *id, const char *name, obs_data_t *settings, obs_data_t *)
{
	if (!id || !name)
		return nullptr;
	auto *mainCanvas = State().canvases.empty() ? nullptr : State().canvases.front();
	uint32_t flags = (std::string(id).find("audio") != std::string::npos || std::string(id) == "ffmpeg_source")
				 ? OBS_SOURCE_AUDIO
				 : 0;
	auto *src = CreateSourceInternal(id, name, OBS_SOURCE_TYPE_INPUT, mainCanvas, false, flags, settings);
	State().sources.push_back(src);

	calldata_t cd = {nullptr, 0, 0, false};
	calldata_set_ptr(&cd, "source", src);
	signal_handler_signal(&State().coreSignals, "source_create", &cd);
	calldata_free(&cd);

	return obs_source_get_ref(src);
}
obs_source_t *obs_source_create_private(const char *id, const char *name, obs_data_t *settings)
{
	if (!id || !name)
		return nullptr;
	return CreateSourceInternal(id, name, OBS_SOURCE_TYPE_FILTER, nullptr, false, 0, settings);
}
const char *obs_source_get_name(const obs_source_t *source) { return source ? source->name.c_str() : ""; }
void obs_source_set_name(obs_source_t *source, const char *name)
{
	if (!source || !name)
		return;
	std::string prev = source->name;
	source->name = name;
	calldata_t cd = {nullptr, 0, 0, false};
	calldata_set_ptr(&cd, "source", source);
	calldata_set_string(&cd, "prev_name", prev.c_str());
	calldata_set_string(&cd, "new_name", source->name.c_str());
	if (source->type == OBS_SOURCE_TYPE_FILTER)
		signal_handler_signal(&source->sh, "rename", &cd);
	else
		signal_handler_signal(&State().coreSignals, "source_rename", &cd);
	calldata_free(&cd);
}
const char *obs_source_get_uuid(const obs_source_t *source) { return source ? source->uuid.c_str() : ""; }
const char *obs_source_get_id(const obs_source_t *source) { return source ? source->id.c_str() : ""; }
const char *obs_source_get_unversioned_id(const obs_source_t *source) { return source ? source->unversionedId.c_str() : ""; }
enum obs_source_type obs_source_get_type(const obs_source_t *source)
{
	return source ? source->type : OBS_SOURCE_TYPE_INPUT;
}
uint32_t obs_source_get_output_flags(const obs_source_t *source) { return source ? source->outputFlags : 0; }
uint32_t obs_get_source_output_flags(const char *) { return 0; }
obs_canvas_t *obs_source_get_canvas(const obs_source_t *source)
{
	return (source && source->canvas) ? obs_canvas_get_ref(source->canvas) : nullptr;
}
bool obs_source_is_group(const obs_source_t *source) { return source && source->isGroup; }
bool obs_source_active(const obs_source_t *source) { return source && source->active; }
bool obs_source_showing(const obs_source_t *source) { return source && source->showing; }
void obs_source_inc_showing(obs_source_t *) {}
void obs_source_dec_showing(obs_source_t *) {}
uint32_t obs_source_get_width(obs_source_t *source) { return source ? source->width : 0; }
uint32_t obs_source_get_height(obs_source_t *source) { return source ? source->height : 0; }
void obs_source_video_render(obs_source_t *) {}
bool obs_source_configurable(const obs_source_t *source) { return source && source->configurable; }
obs_data_t *obs_source_get_settings(const obs_source_t *source)
{
	if (!source)
		return obs_data_create();
	obs_data_addref(source->settings);
	return source->settings;
}
obs_data_t *obs_source_get_private_settings(obs_source_t *source)
{
	if (!source)
		return obs_data_create();
	obs_data_addref(source->privateSettings);
	return source->privateSettings;
}
obs_data_t *obs_get_source_defaults(const char *id)
{
	auto *d = obs_data_create();
	if (id && std::strcmp(id, "color_source_v3") == 0) {
		obs_data_set_int(d, "width", 1920);
		obs_data_set_int(d, "height", 1080);
	} else if (id && std::strcmp(id, "gain_filter") == 0) {
		obs_data_set_double(d, "db", 0.0);
	}
	return d;
}
void obs_source_update(obs_source_t *source, obs_data_t *settings)
{
	if (!source)
		return;
	if (settings)
		obs_data_apply(source->settings, settings);
	calldata_t cd = {nullptr, 0, 0, false};
	calldata_set_ptr(&cd, "source", source);
	signal_handler_signal(&State().coreSignals, "source_update", &cd);
	calldata_free(&cd);
}
void obs_source_reset_settings(obs_source_t *source, obs_data_t *settings)
{
	if (!source)
		return;
	ClearObsDataItems(source->settings);
	if (settings)
		obs_data_apply(source->settings, settings);
	calldata_t cd = {nullptr, 0, 0, false};
	calldata_set_ptr(&cd, "source", source);
	signal_handler_signal(&State().coreSignals, "source_update", &cd);
	calldata_free(&cd);
}
void obs_source_update_properties(obs_source_t *) {}
signal_handler_t *obs_source_get_signal_handler(const obs_source_t *source)
{
	return source ? const_cast<signal_handler_t *>(&source->sh) : nullptr;
}
bool obs_source_muted(const obs_source_t *source) { return source && source->muted; }
void obs_source_set_muted(obs_source_t *source, bool muted)
{
	if (!source)
		return;
	source->muted = muted;
	calldata_t cd = {nullptr, 0, 0, false};
	calldata_set_ptr(&cd, "source", source);
	calldata_set_bool(&cd, "muted", muted);
	signal_handler_signal(&source->sh, "mute", &cd);
	calldata_free(&cd);
}
float obs_source_get_volume(const obs_source_t *source) { return source ? source->volume : 0.0f; }
void obs_source_set_volume(obs_source_t *source, float volume)
{
	if (!source)
		return;
	source->volume = volume;
	calldata_t cd = {nullptr, 0, 0, false};
	calldata_set_ptr(&cd, "source", source);
	calldata_set_float(&cd, "volume", volume);
	signal_handler_signal(&source->sh, "volume", &cd);
	calldata_free(&cd);
}
float obs_source_get_balance_value(const obs_source_t *source) { return source ? source->balance : 0.5f; }
void obs_source_set_balance_value(obs_source_t *source, float balance)
{
	if (!source)
		return;
	source->balance = balance;
	calldata_t cd = {nullptr, 0, 0, false};
	calldata_set_ptr(&cd, "source", source);
	calldata_set_float(&cd, "balance", balance);
	signal_handler_signal(&source->sh, "audio_balance", &cd);
	calldata_free(&cd);
}
int64_t obs_source_get_sync_offset(const obs_source_t *source) { return source ? source->syncOffsetNs : 0; }
void obs_source_set_sync_offset(obs_source_t *source, int64_t offset)
{
	if (!source)
		return;
	source->syncOffsetNs = offset;
	calldata_t cd = {nullptr, 0, 0, false};
	calldata_set_ptr(&cd, "source", source);
	calldata_set_int(&cd, "offset", offset);
	signal_handler_signal(&source->sh, "audio_sync", &cd);
	calldata_free(&cd);
}
uint32_t obs_source_get_audio_mixers(const obs_source_t *source) { return source ? source->audioMixers : 0; }
void obs_source_set_audio_mixers(obs_source_t *source, uint32_t mixers)
{
	if (!source)
		return;
	source->audioMixers = mixers;
	calldata_t cd = {nullptr, 0, 0, false};
	calldata_set_ptr(&cd, "source", source);
	calldata_set_int(&cd, "mixers", static_cast<long long>(mixers));
	signal_handler_signal(&source->sh, "audio_mixers", &cd);
	calldata_free(&cd);
}
enum obs_monitoring_type obs_source_get_monitoring_type(const obs_source_t *source)
{
	return source ? source->monitoringType : OBS_MONITORING_TYPE_NONE;
}
void obs_source_set_monitoring_type(obs_source_t *source, enum obs_monitoring_type type)
{
	if (!source)
		return;
	source->monitoringType = type;
	calldata_t cd = {nullptr, 0, 0, false};
	calldata_set_ptr(&cd, "source", source);
	calldata_set_int(&cd, "type", static_cast<long long>(type));
	signal_handler_signal(&source->sh, "audio_monitoring", &cd);
	calldata_free(&cd);
}
enum obs_deinterlace_mode obs_source_get_deinterlace_mode(const obs_source_t *source)
{
	return source ? source->deinterlaceMode : OBS_DEINTERLACE_MODE_DISABLE;
}
void obs_source_set_deinterlace_mode(obs_source_t *source, enum obs_deinterlace_mode mode)
{
	if (source)
		source->deinterlaceMode = mode;
}
enum obs_deinterlace_field_order obs_source_get_deinterlace_field_order(const obs_source_t *source)
{
	return source ? source->deinterlaceFieldOrder : OBS_DEINTERLACE_FIELD_ORDER_TOP;
}
void obs_source_set_deinterlace_field_order(obs_source_t *source, enum obs_deinterlace_field_order order)
{
	if (source)
		source->deinterlaceFieldOrder = order;
}
bool obs_source_enabled(const obs_source_t *source) { return source && source->enabled; }
void obs_source_set_enabled(obs_source_t *source, bool enabled)
{
	if (!source)
		return;
	source->enabled = enabled;
	calldata_t cd = {nullptr, 0, 0, false};
	calldata_set_ptr(&cd, "source", source);
	calldata_set_bool(&cd, "enabled", enabled);
	signal_handler_signal(&source->sh, "enable", &cd);
	calldata_free(&cd);
}
obs_source_t *obs_filter_get_parent(const obs_source_t *filter) { return filter ? filter->parentFilterSource : nullptr; }
obs_source_t *obs_source_get_filter_by_name(obs_source_t *source, const char *name)
{
	if (!source || !name)
		return nullptr;
	for (auto *f : source->filters) {
		if (f->name == name)
			return obs_source_get_ref(f);
	}
	return nullptr;
}
void obs_source_filter_add(obs_source_t *source, obs_source_t *filter)
{
	if (!source || !filter)
		return;
	filter->parentFilterSource = source;
	obs_source_get_ref(filter);
	source->filters.push_back(filter);
	calldata_t cd = {nullptr, 0, 0, false};
	calldata_set_ptr(&cd, "source", source);
	calldata_set_ptr(&cd, "filter", filter);
	signal_handler_signal(&source->sh, "filter_add", &cd);
	calldata_free(&cd);
}
void obs_source_filter_remove(obs_source_t *source, obs_source_t *filter)
{
	if (!source || !filter)
		return;
	auto it = std::find(source->filters.begin(), source->filters.end(), filter);
	if (it == source->filters.end())
		return;
	source->filters.erase(it);
	calldata_t cd = {nullptr, 0, 0, false};
	calldata_set_ptr(&cd, "source", source);
	calldata_set_ptr(&cd, "filter", filter);
	signal_handler_signal(&source->sh, "filter_remove", &cd);
	calldata_free(&cd);
	obs_source_release(filter);
}
void obs_source_filter_set_order(obs_source_t *source, obs_source_t *filter, enum obs_order_movement movement)
{
	if (!source || !filter)
		return;
	auto it = std::find(source->filters.begin(), source->filters.end(), filter);
	if (it == source->filters.end())
		return;
	size_t idx = static_cast<size_t>(it - source->filters.begin());
	if (movement == OBS_ORDER_MOVE_UP && idx > 0)
		std::swap(source->filters[idx], source->filters[idx - 1]);
	else if (movement == OBS_ORDER_MOVE_DOWN && idx + 1 < source->filters.size())
		std::swap(source->filters[idx], source->filters[idx + 1]);
	calldata_t cd = {nullptr, 0, 0, false};
	calldata_set_ptr(&cd, "source", source);
	signal_handler_signal(&source->sh, "reorder_filters", &cd);
	calldata_free(&cd);
}
void obs_source_enum_filters(obs_source_t *source, void (*cb)(obs_source_t *, obs_source_t *, void *), void *param)
{
	if (!source || !cb)
		return;
	for (auto *f : source->filters)
		cb(source, f, param);
}
bool obs_transition_fixed(obs_source_t *transition) { return transition && transition->transitionFixed; }
float obs_transition_get_time(obs_source_t *transition) { return transition ? transition->transitionTime : 0.0f; }
enum obs_media_state obs_source_media_get_state(obs_source_t *source)
{
	return source ? source->mediaState : OBS_MEDIA_STATE_NONE;
}
int64_t obs_source_media_get_duration(obs_source_t *source) { return source ? source->mediaDurationMs : 0; }
int64_t obs_source_media_get_time(obs_source_t *source) { return source ? source->mediaCursorMs : 0; }
void obs_source_media_set_time(obs_source_t *source, int64_t ms)
{
	if (source)
		source->mediaCursorMs = ms;
}
void obs_source_media_play_pause(obs_source_t *source, bool pause)
{
	if (!source)
		return;
	source->mediaState = pause ? OBS_MEDIA_STATE_PAUSED : OBS_MEDIA_STATE_PLAYING;
	calldata_t cd = {nullptr, 0, 0, false};
	calldata_set_ptr(&cd, "source", source);
	signal_handler_signal(&source->sh, pause ? "media_pause" : "media_play", &cd);
	calldata_free(&cd);
}
void obs_source_media_restart(obs_source_t *source)
{
	if (!source)
		return;
	source->mediaCursorMs = 0;
	source->mediaState = OBS_MEDIA_STATE_PLAYING;
	calldata_t cd = {nullptr, 0, 0, false};
	calldata_set_ptr(&cd, "source", source);
	signal_handler_signal(&source->sh, "media_restart", &cd);
	calldata_free(&cd);
}
void obs_source_media_stop(obs_source_t *source)
{
	if (!source)
		return;
	source->mediaState = OBS_MEDIA_STATE_STOPPED;
	calldata_t cd = {nullptr, 0, 0, false};
	calldata_set_ptr(&cd, "source", source);
	signal_handler_signal(&source->sh, "media_stopped", &cd);
	calldata_free(&cd);
}
void obs_source_media_next(obs_source_t *source)
{
	if (!source)
		return;
	calldata_t cd = {nullptr, 0, 0, false};
	calldata_set_ptr(&cd, "source", source);
	signal_handler_signal(&source->sh, "media_next", &cd);
	calldata_free(&cd);
}
void obs_source_media_previous(obs_source_t *source)
{
	if (!source)
		return;
	calldata_t cd = {nullptr, 0, 0, false};
	calldata_set_ptr(&cd, "source", source);
	signal_handler_signal(&source->sh, "media_previous", &cd);
	calldata_free(&cd);
}
void obs_source_add_audio_capture_callback(obs_source_t *, obs_source_audio_capture_t, void *) {}
void obs_source_remove_audio_capture_callback(obs_source_t *, obs_source_audio_capture_t, void *) {}
void obs_enum_sources(bool (*cb)(void *, obs_source_t *), void *param)
{
	if (!cb)
		return;
	for (auto *s : State().sources) {
		if (!s->removed && s->type == OBS_SOURCE_TYPE_INPUT && !cb(param, s))
			break;
	}
}
void obs_enum_scenes(bool (*cb)(void *, obs_source_t *), void *param)
{
	if (!cb)
		return;
	for (auto *s : State().sources) {
		if (!s->removed && s->type == OBS_SOURCE_TYPE_SCENE && !cb(param, s))
			break;
	}
}
bool obs_enum_input_types2(size_t idx, const char **id, const char **unversioned_id)
{
	static constexpr std::pair<const char *, const char *> kTypes[] = {
		{"color_source_v3", "color_source"},
		{"ffmpeg_source", "ffmpeg_source"},
		{"pulse_input_capture", "pulse_input_capture"},
	};
	if (idx >= std::size(kTypes))
		return false;
	if (id)
		*id = kTypes[idx].first;
	if (unversioned_id)
		*unversioned_id = kTypes[idx].second;
	return true;
}
bool obs_enum_filter_types(size_t idx, const char **id)
{
	static constexpr const char *kTypes[] = {"gain_filter", "chroma_key_filter_v2"};
	if (idx >= std::size(kTypes))
		return false;
	if (id)
		*id = kTypes[idx];
	return true;
}
bool obs_enum_transition_types(size_t idx, const char **id)
{
	static constexpr const char *kTypes[] = {"fade_transition", "cut_transition"};
	if (idx >= std::size(kTypes))
		return false;
	if (id)
		*id = kTypes[idx];
	return true;
}

// Properties
obs_properties_t *obs_source_properties(const obs_source_t *)
{
	auto *props = new obs_properties();
	obs_property listProp;
	listProp.name = "device_id";
	listProp.type = OBS_PROPERTY_LIST;
	listProp.format = OBS_COMBO_FORMAT_STRING;
	listProp.listItems.push_back({"Default Device", false, 0, 0.0, "default"});
	props->props.push_back(std::move(listProp));
	obs_property btnProp;
	btnProp.name = "refresh";
	btnProp.type = OBS_PROPERTY_BUTTON;
	props->props.push_back(std::move(btnProp));
	return props;
}
void obs_properties_destroy(obs_properties_t *props) { delete props; }
obs_property_t *obs_properties_get(obs_properties_t *props, const char *property)
{
	if (!props || !property)
		return nullptr;
	for (auto &p : props->props) {
		if (p.name == property)
			return &p;
	}
	return nullptr;
}
enum obs_property_type obs_property_get_type(obs_property_t *p) { return p ? p->type : OBS_PROPERTY_INVALID; }
bool obs_property_enabled(obs_property_t *p) { return p && p->enabled; }
bool obs_property_button_clicked(obs_property_t *p, void *)
{
	if (!p)
		return false;
	++p->buttonClicks;
	return true;
}
enum obs_combo_format obs_property_list_format(obs_property_t *p) { return p ? p->format : OBS_COMBO_FORMAT_INVALID; }
size_t obs_property_list_item_count(obs_property_t *p) { return p ? p->listItems.size() : 0; }
const char *obs_property_list_item_name(obs_property_t *p, size_t idx)
{
	return (p && idx < p->listItems.size()) ? p->listItems[idx].name.c_str() : "";
}
bool obs_property_list_item_disabled(obs_property_t *p, size_t idx)
{
	return p && idx < p->listItems.size() && p->listItems[idx].disabled;
}
long long obs_property_list_item_int(obs_property_t *p, size_t idx)
{
	return (p && idx < p->listItems.size()) ? p->listItems[idx].iVal : 0;
}
double obs_property_list_item_float(obs_property_t *p, size_t idx)
{
	return (p && idx < p->listItems.size()) ? p->listItems[idx].fVal : 0.0;
}
const char *obs_property_list_item_string(obs_property_t *p, size_t idx)
{
	return (p && idx < p->listItems.size()) ? p->listItems[idx].sVal.c_str() : "";
}

// Scene & SceneItems
obs_scene_t *obs_scene_from_source(const obs_source_t *source)
{
	return (source && source->type == OBS_SOURCE_TYPE_SCENE && !source->isGroup) ? source->scene : nullptr;
}
obs_scene_t *obs_group_from_source(const obs_source_t *source)
{
	return (source && source->type == OBS_SOURCE_TYPE_SCENE && source->isGroup) ? source->scene : nullptr;
}
obs_source_t *obs_scene_get_source(const obs_scene_t *scene) { return scene ? scene->source : nullptr; }
obs_scene_t *obs_scene_get_ref(obs_scene_t *scene)
{
	if (scene)
		++scene->refs;
	return scene;
}
void obs_scene_release(obs_scene_t *scene)
{
	if (scene && --scene->refs == 0) {
		for (auto *item : scene->items)
			obs_sceneitem_release(item);
		delete scene;
	}
}
obs_sceneitem_t *obs_scene_add(obs_scene_t *scene, obs_source_t *source)
{
	if (!scene || !source)
		return nullptr;
	auto *item = new obs_scene_item();
	item->id = scene->nextItemId++;
	item->scene = scene;
	item->source = obs_source_get_ref(source);
	item->transform.scale = {1.0f, 1.0f};
	item->transform.alignment = 5;
	item->privateSettings = obs_data_create();
	scene->items.push_back(item);

	calldata_t cd = {nullptr, 0, 0, false};
	calldata_set_ptr(&cd, "scene", scene);
	calldata_set_ptr(&cd, "item", item);
	signal_handler_signal(&scene->source->sh, "item_add", &cd);
	calldata_free(&cd);
	return item;
}
void obs_scene_atomic_update(obs_scene_t *scene, void (*func)(void *, obs_scene_t *), void *data)
{
	if (func)
		func(data, scene);
}
void obs_scene_enum_items(obs_scene_t *scene, bool (*cb)(obs_scene_t *, obs_sceneitem_t *, void *), void *param)
{
	if (!scene || !cb)
		return;
	for (auto *item : scene->items) {
		if (!cb(scene, item, param))
			break;
	}
}
obs_sceneitem_t *obs_scene_find_sceneitem_by_id(obs_scene_t *scene, int64_t id)
{
	if (!scene)
		return nullptr;
	for (auto *item : scene->items) {
		if (item->id == id)
			return item;
	}
	return nullptr;
}
void obs_sceneitem_addref(obs_sceneitem_t *item)
{
	if (item)
		++item->refs;
}
void obs_sceneitem_release(obs_sceneitem_t *item)
{
	if (item && --item->refs == 0) {
		obs_source_release(item->source);
		obs_data_release(item->privateSettings);
		delete item;
	}
}
void obs_sceneitem_remove(obs_sceneitem_t *item)
{
	if (!item || !item->scene)
		return;
	auto *scene = item->scene;
	auto it = std::find(scene->items.begin(), scene->items.end(), item);
	if (it == scene->items.end())
		return;
	scene->items.erase(it);
	calldata_t cd = {nullptr, 0, 0, false};
	calldata_set_ptr(&cd, "scene", scene);
	calldata_set_ptr(&cd, "item", item);
	signal_handler_signal(&scene->source->sh, "item_remove", &cd);
	calldata_free(&cd);
	obs_sceneitem_release(item);
}
int64_t obs_sceneitem_get_id(const obs_sceneitem_t *item) { return item ? item->id : 0; }
int obs_sceneitem_get_order_position(obs_sceneitem_t *item)
{
	if (!item || !item->scene)
		return 0;
	auto &v = item->scene->items;
	auto it = std::find(v.begin(), v.end(), item);
	return it != v.end() ? static_cast<int>(it - v.begin()) : 0;
}
void obs_sceneitem_set_order_position(obs_sceneitem_t *item, int position)
{
	if (!item || !item->scene)
		return;
	auto &v = item->scene->items;
	auto it = std::find(v.begin(), v.end(), item);
	if (it == v.end())
		return;
	v.erase(it);
	size_t idx = position < 0 ? 0 : std::min(static_cast<size_t>(position), v.size());
	v.insert(v.begin() + static_cast<ptrdiff_t>(idx), item);
	calldata_t cd = {nullptr, 0, 0, false};
	calldata_set_ptr(&cd, "scene", item->scene);
	signal_handler_signal(&item->scene->source->sh, "reorder", &cd);
	calldata_free(&cd);
}
obs_source_t *obs_sceneitem_get_source(const obs_sceneitem_t *item) { return item ? item->source : nullptr; }
obs_scene_t *obs_sceneitem_get_scene(const obs_sceneitem_t *item) { return item ? item->scene : nullptr; }
bool obs_sceneitem_is_group(obs_sceneitem_t *item) { return item && item->source && item->source->isGroup; }
bool obs_sceneitem_visible(const obs_sceneitem_t *item) { return item && item->visible; }
bool obs_sceneitem_set_visible(obs_sceneitem_t *item, bool visible)
{
	if (!item)
		return false;
	item->visible = visible;
	if (item->scene && item->scene->source) {
		calldata_t cd = {nullptr, 0, 0, false};
		calldata_set_ptr(&cd, "scene", item->scene);
		calldata_set_ptr(&cd, "item", item);
		calldata_set_bool(&cd, "visible", visible);
		signal_handler_signal(&item->scene->source->sh, "item_visible", &cd);
		calldata_free(&cd);
	}
	return true;
}
bool obs_sceneitem_locked(const obs_sceneitem_t *item) { return item && item->locked; }
bool obs_sceneitem_set_locked(obs_sceneitem_t *item, bool lock)
{
	if (!item)
		return false;
	item->locked = lock;
	if (item->scene && item->scene->source) {
		calldata_t cd = {nullptr, 0, 0, false};
		calldata_set_ptr(&cd, "scene", item->scene);
		calldata_set_ptr(&cd, "item", item);
		calldata_set_bool(&cd, "locked", lock);
		signal_handler_signal(&item->scene->source->sh, "item_locked", &cd);
		calldata_free(&cd);
	}
	return true;
}
void obs_sceneitem_get_info2(const obs_sceneitem_t *item, struct obs_transform_info *info)
{
	if (item && info)
		*info = item->transform;
}
void obs_sceneitem_set_info2(obs_sceneitem_t *item, const struct obs_transform_info *info)
{
	if (!item || !info)
		return;
	item->transform = *info;
	if (item->scene && item->scene->source) {
		calldata_t cd = {nullptr, 0, 0, false};
		calldata_set_ptr(&cd, "scene", item->scene);
		calldata_set_ptr(&cd, "item", item);
		signal_handler_signal(&item->scene->source->sh, "item_transform", &cd);
		calldata_free(&cd);
	}
}
void obs_sceneitem_get_crop(const obs_sceneitem_t *item, struct obs_sceneitem_crop *crop)
{
	if (item && crop)
		*crop = item->crop;
}
void obs_sceneitem_set_crop(obs_sceneitem_t *item, const struct obs_sceneitem_crop *crop)
{
	if (item && crop)
		item->crop = *crop;
}
enum obs_blending_type obs_sceneitem_get_blending_mode(const obs_sceneitem_t *item)
{
	return item ? item->blendMode : OBS_BLEND_NORMAL;
}
void obs_sceneitem_set_blending_mode(obs_sceneitem_t *item, enum obs_blending_type type)
{
	if (item)
		item->blendMode = type;
}
enum obs_blending_method obs_sceneitem_get_blending_method(const obs_sceneitem_t *item)
{
	return item ? item->blendMethod : OBS_BLEND_METHOD_DEFAULT;
}
void obs_sceneitem_set_blending_method(obs_sceneitem_t *item, enum obs_blending_method method)
{
	if (item)
		item->blendMethod = method;
}
obs_data_t *obs_sceneitem_get_private_settings(obs_sceneitem_t *item)
{
	if (!item)
		return obs_data_create();
	obs_data_addref(item->privateSettings);
	return item->privateSettings;
}

// Outputs / Encoders / Services / Hotkeys
obs_output_t *obs_get_output_by_name(const char *name)
{
	if (!name)
		return nullptr;
	for (auto *o : State().outputs) {
		if (o->name == name)
			return obs_output_get_ref(o);
	}
	return nullptr;
}
obs_output_t *obs_output_get_ref(obs_output_t *output)
{
	if (output)
		++output->refs;
	return output;
}
void obs_output_release(obs_output_t *output)
{
	if (output && --output->refs == 0) {
		obs_data_release(output->settings);
		delete output;
	}
}
obs_output_t *obs_weak_output_get_output(obs_weak_output_t *weak)
{
	return (weak && weak->output) ? obs_output_get_ref(weak->output) : nullptr;
}
void obs_weak_output_addref(obs_weak_output_t *weak)
{
	if (weak)
		++weak->refs;
}
void obs_weak_output_release(obs_weak_output_t *weak)
{
	if (weak && --weak->refs == 0)
		delete weak;
}
void obs_enum_outputs(bool (*cb)(void *, obs_output_t *), void *param)
{
	if (!cb)
		return;
	for (auto *o : State().outputs) {
		if (!cb(param, o))
			break;
	}
}
const char *obs_output_get_name(const obs_output_t *output) { return output ? output->name.c_str() : ""; }
const char *obs_output_get_id(const obs_output_t *output) { return output ? output->id.c_str() : ""; }
uint32_t obs_output_get_width(const obs_output_t *output) { return output ? output->width : 0; }
uint32_t obs_output_get_height(const obs_output_t *output) { return output ? output->height : 0; }
uint32_t obs_output_get_flags(const obs_output_t *output) { return output ? output->flags : 0; }
bool obs_output_active(const obs_output_t *output) { return output && output->active; }
bool obs_output_paused(const obs_output_t *output) { return output && output->paused; }
bool obs_output_reconnecting(const obs_output_t *output) { return output && output->reconnecting; }
float obs_output_get_congestion(obs_output_t *output) { return output ? output->congestion : 0.0f; }
uint64_t obs_output_get_total_bytes(const obs_output_t *output) { return output ? output->totalBytes : 0; }
int obs_output_get_frames_dropped(const obs_output_t *output) { return output ? output->framesDropped : 0; }
int obs_output_get_total_frames(const obs_output_t *output) { return output ? output->totalFrames : 0; }
video_t *obs_output_video(const obs_output_t *) { return &State().video; }
obs_encoder_t *obs_output_get_video_encoder2(const obs_output_t *, size_t) { return nullptr; }
obs_data_t *obs_output_get_settings(const obs_output_t *output)
{
	if (!output)
		return obs_data_create();
	obs_data_addref(output->settings);
	return output->settings;
}
void obs_output_update(obs_output_t *output, obs_data_t *settings)
{
	if (output && settings)
		obs_data_apply(output->settings, settings);
}
bool obs_output_start(obs_output_t *output)
{
	if (!output)
		return false;
	output->active = true;
	return true;
}
void obs_output_stop(obs_output_t *output)
{
	if (output)
		output->active = false;
}
signal_handler_t *obs_output_get_signal_handler(const obs_output_t *output)
{
	return output ? const_cast<signal_handler_t *>(&output->sh) : nullptr;
}
void obs_output_output_caption_text2(obs_output_t *, const char *, double) {}

obs_encoder_t *obs_encoder_get_ref(obs_encoder_t *encoder)
{
	if (encoder)
		++encoder->refs;
	return encoder;
}
void obs_encoder_release(obs_encoder_t *encoder)
{
	if (encoder && --encoder->refs == 0)
		delete encoder;
}
obs_encoder_t *obs_weak_encoder_get_encoder(obs_weak_encoder_t *weak)
{
	return (weak && weak->encoder) ? obs_encoder_get_ref(weak->encoder) : nullptr;
}
void obs_weak_encoder_addref(obs_weak_encoder_t *weak)
{
	if (weak)
		++weak->refs;
}
void obs_weak_encoder_release(obs_weak_encoder_t *weak)
{
	if (weak && --weak->refs == 0)
		delete weak;
}
const char *obs_encoder_get_name(const obs_encoder_t *encoder) { return encoder ? encoder->name.c_str() : ""; }
uint32_t obs_encoder_get_frame_rate_divisor(const obs_encoder_t *encoder)
{
	return encoder ? encoder->frameRateDivisor : 1;
}

obs_service_t *obs_service_create(const char *id, const char *name, obs_data_t *settings, obs_data_t *)
{
	auto *s = new obs_service();
	s->type = id ? id : "";
	s->name = name ? name : "";
	s->settings = obs_data_create();
	if (settings)
		obs_data_apply(s->settings, settings);
	return s;
}
obs_service_t *obs_service_get_ref(obs_service_t *service)
{
	if (service)
		++service->refs;
	return service;
}
void obs_service_release(obs_service_t *service)
{
	if (service && --service->refs == 0) {
		obs_data_release(service->settings);
		delete service;
	}
}
obs_service_t *obs_weak_service_get_service(obs_weak_service_t *weak)
{
	return (weak && weak->service) ? obs_service_get_ref(weak->service) : nullptr;
}
void obs_weak_service_addref(obs_weak_service_t *weak)
{
	if (weak)
		++weak->refs;
}
void obs_weak_service_release(obs_weak_service_t *weak)
{
	if (weak && --weak->refs == 0)
		delete weak;
}
const char *obs_service_get_name(const obs_service_t *service) { return service ? service->name.c_str() : ""; }
const char *obs_service_get_type(const obs_service_t *service) { return service ? service->type.c_str() : ""; }
obs_data_t *obs_service_get_settings(const obs_service_t *service)
{
	if (!service)
		return obs_data_create();
	obs_data_addref(service->settings);
	return service->settings;
}
void obs_service_update(obs_service_t *service, obs_data_t *settings)
{
	if (service && settings)
		obs_data_apply(service->settings, settings);
}

void obs_enum_hotkeys(bool (*cb)(void *, obs_hotkey_id, obs_hotkey_t *), void *data)
{
	if (!cb)
		return;
	for (auto &hk : State().hotkeys) {
		if (!cb(data, hk.id, &hk))
			break;
	}
}
obs_hotkey_id obs_hotkey_get_id(const obs_hotkey_t *key) { return key ? key->id : 0; }
const char *obs_hotkey_get_name(const obs_hotkey_t *key) { return key ? key->name.c_str() : ""; }
enum obs_hotkey_registerer_type obs_hotkey_get_registerer_type(const obs_hotkey_t *key)
{
	return key ? key->regType : OBS_HOTKEY_REGISTERER_FRONTEND;
}
void *obs_hotkey_get_registerer(const obs_hotkey_t *key) { return key ? key->registerer : nullptr; }
bool obs_hotkey_trigger_routed_callback(obs_hotkey_id id, bool)
{
	for (auto &hk : State().hotkeys) {
		if (hk.id == id) {
			++hk.triggerCount;
			return true;
		}
	}
	return false;
}
void obs_hotkey_inject_event(obs_key_combination_t, bool) {}
enum obs_key obs_key_from_name(const char *name)
{
	if (name && std::strcmp(name, "OBS_KEY_A") == 0)
		return OBS_KEY_A;
	return OBS_KEY_NONE;
}

// Graphics stubs
gs_texrender_t *gs_texrender_create(enum gs_color_format, enum gs_zstencil_format) { return new gs_texture_render(); }
void gs_texrender_destroy(gs_texrender_t *texrender) { delete texrender; }
void gs_texrender_reset(gs_texrender_t *) {}
bool gs_texrender_begin(gs_texrender_t *texrender, uint32_t cx, uint32_t cy)
{
	if (!texrender)
		return false;
	texrender->cx = cx;
	texrender->cy = cy;
	return true;
}
void gs_texrender_end(gs_texrender_t *) {}
gs_texture_t *gs_texrender_get_texture(const gs_texrender_t *)
{
	static gs_texture tex;
	return &tex;
}
gs_stagesurf_t *gs_stagesurface_create(uint32_t width, uint32_t height, enum gs_color_format)
{
	auto *s = new gs_stage_surface();
	s->width = width;
	s->height = height;
	s->pixels.resize(static_cast<size_t>(width) * height * 4, 0x80);
	return s;
}
void gs_stagesurface_destroy(gs_stagesurf_t *stagesurf) { delete stagesurf; }
void gs_stage_texture(gs_stagesurf_t *, gs_texture_t *) {}
bool gs_stagesurface_map(gs_stagesurf_t *stagesurf, uint8_t **data, uint32_t *linesize)
{
	if (!stagesurf)
		return false;
	*data = stagesurf->pixels.data();
	*linesize = stagesurf->width * 4;
	return true;
}
void gs_stagesurface_unmap(gs_stagesurf_t *) {}
void gs_clear(uint32_t, const struct vec4 *, float, uint8_t) {}
void gs_ortho(float, float, float, float, float, float) {}
void gs_blend_state_push(void) {}
void gs_blend_state_pop(void) {}
void gs_blend_function(enum gs_blend_type, enum gs_blend_type) {}

// Frontend API
void obs_frontend_source_list_free(struct obs_frontend_source_list *source_list)
{
	if (!source_list)
		return;
	for (size_t i = 0; i < source_list->sources.num; ++i)
		obs_source_release(source_list->sources.array[i]);
	bfree(source_list->sources.array);
	source_list->sources.array = nullptr;
	source_list->sources.num = 0;
}
void obs_frontend_add_event_callback(obs_frontend_event_cb callback, void *private_data)
{
	State().frontendCallbacks.push_back({callback, private_data});
}
void obs_frontend_remove_event_callback(obs_frontend_event_cb callback, void *private_data)
{
	auto &v = State().frontendCallbacks;
	v.erase(std::remove_if(v.begin(), v.end(),
			       [&](const auto &p) { return p.first == callback && p.second == private_data; }),
		v.end());
}
void obs_frontend_get_scenes(struct obs_frontend_source_list *sources)
{
	if (!sources)
		return;
	std::vector<obs_source_t *> scenes;
	if (!State().canvases.empty()) {
		for (auto *s : State().canvases.front()->scenes) {
			if (!s->removed && !s->isGroup)
				scenes.push_back(obs_source_get_ref(s));
		}
	}
	sources->sources.num = scenes.size();
	sources->sources.array =
		scenes.empty() ? nullptr
			       : static_cast<obs_source_t **>(bmalloc(scenes.size() * sizeof(obs_source_t *)));
	for (size_t i = 0; i < scenes.size(); ++i)
		sources->sources.array[i] = scenes[i];
}
obs_source_t *obs_frontend_get_current_scene(void) { return obs_source_get_ref(State().currentProgramScene); }
void obs_frontend_set_current_scene(obs_source_t *scene)
{
	State().currentProgramScene = scene;
	MockObs::EmitFrontendEvent(OBS_FRONTEND_EVENT_SCENE_CHANGED);
}
obs_source_t *obs_frontend_get_current_preview_scene(void)
{
	return State().studioMode ? obs_source_get_ref(State().currentPreviewScene) : nullptr;
}
void obs_frontend_set_current_preview_scene(obs_source_t *scene)
{
	State().currentPreviewScene = scene;
	MockObs::EmitFrontendEvent(OBS_FRONTEND_EVENT_PREVIEW_SCENE_CHANGED);
}
void obs_frontend_get_transitions(struct obs_frontend_source_list *sources)
{
	if (!sources)
		return;
	auto &v = State().transitions;
	sources->sources.num = v.size();
	sources->sources.array =
		v.empty() ? nullptr : static_cast<obs_source_t **>(bmalloc(v.size() * sizeof(obs_source_t *)));
	for (size_t i = 0; i < v.size(); ++i)
		sources->sources.array[i] = obs_source_get_ref(v[i]);
}
obs_source_t *obs_frontend_get_current_transition(void) { return obs_source_get_ref(State().currentTransition); }
void obs_frontend_set_current_transition(obs_source_t *transition)
{
	State().currentTransition = transition;
	MockObs::EmitFrontendEvent(OBS_FRONTEND_EVENT_TRANSITION_CHANGED);
}
int obs_frontend_get_transition_duration(void) { return State().transitionDurationMs; }
void obs_frontend_set_transition_duration(int duration)
{
	State().transitionDurationMs = duration;
	MockObs::EmitFrontendEvent(OBS_FRONTEND_EVENT_TRANSITION_DURATION_CHANGED);
}
void obs_frontend_set_tbar_position(int) {}
void obs_frontend_release_tbar(void) {}

static char **AllocNullTermStringList(const std::vector<std::string> &v)
{
	char **arr = static_cast<char **>(bzalloc((v.size() + 1) * sizeof(char *)));
	for (size_t i = 0; i < v.size(); ++i)
		arr[i] = bstrdup(v[i].c_str());
	arr[v.size()] = nullptr;
	return arr;
}
char **obs_frontend_get_scene_collections(void) { return AllocNullTermStringList(State().sceneCollections); }
char *obs_frontend_get_current_scene_collection(void) { return bstrdup(State().currentSceneCollection.c_str()); }
void obs_frontend_set_current_scene_collection(const char *collection)
{
	if (collection)
		State().currentSceneCollection = collection;
}
bool obs_frontend_add_scene_collection(const char *name)
{
	if (!name)
		return false;
	State().sceneCollections.push_back(name);
	State().currentSceneCollection = name;
	return true;
}
char **obs_frontend_get_profiles(void) { return AllocNullTermStringList(State().profiles); }
char *obs_frontend_get_current_profile(void) { return bstrdup(State().currentProfile.c_str()); }
char *obs_frontend_get_current_profile_path(void) { return bstrdup(State().configDir.c_str()); }
void obs_frontend_set_current_profile(const char *profile)
{
	if (profile)
		State().currentProfile = profile;
}
void obs_frontend_create_profile(const char *name)
{
	if (name) {
		State().profiles.push_back(name);
		State().currentProfile = name;
	}
}
void obs_frontend_delete_profile(const char *name)
{
	if (!name)
		return;
	auto &p = State().profiles;
	p.erase(std::remove(p.begin(), p.end(), name), p.end());
}
config_t *obs_frontend_get_app_config(void) { return &State().appConfig; }
config_t *obs_frontend_get_profile_config(void) { return &State().profileConfig; }
void obs_frontend_reset_video(void) {}
obs_service_t *obs_frontend_get_streaming_service(void) { return obs_service_get_ref(State().service); }
void obs_frontend_set_streaming_service(obs_service_t *service)
{
	obs_service_release(State().service);
	State().service = obs_service_get_ref(service);
}
void obs_frontend_save_streaming_service(void) {}
char *obs_frontend_get_current_record_output_path(void) { return bstrdup(State().recordDir.c_str()); }
char *obs_frontend_get_last_replay(void) { return bstrdup(State().lastReplayFile.c_str()); }
char *obs_frontend_get_last_screenshot(void) { return bstrdup(State().lastScreenshotFile.c_str()); }
void obs_frontend_streaming_start(void)
{
	State().streamActive = true;
	if (auto *o = obs_frontend_get_streaming_output()) {
		o->active = true;
		obs_output_release(o);
	}
	MockObs::EmitFrontendEvent(OBS_FRONTEND_EVENT_STREAMING_STARTED);
}
void obs_frontend_streaming_stop(void)
{
	State().streamActive = false;
	if (auto *o = obs_frontend_get_streaming_output()) {
		o->active = false;
		obs_output_release(o);
	}
	MockObs::EmitFrontendEvent(OBS_FRONTEND_EVENT_STREAMING_STOPPED);
}
bool obs_frontend_streaming_active(void) { return State().streamActive; }
obs_output_t *obs_frontend_get_streaming_output(void) { return obs_get_output_by_name("adv_stream"); }
void obs_frontend_recording_start(void)
{
	State().recordActive = true;
	State().recordPaused = false;
	if (auto *o = obs_frontend_get_recording_output()) {
		o->active = true;
		o->paused = false;
		obs_output_release(o);
	}
	MockObs::EmitFrontendEvent(OBS_FRONTEND_EVENT_RECORDING_STARTED);
}
void obs_frontend_recording_stop(void)
{
	State().recordActive = false;
	State().recordPaused = false;
	if (auto *o = obs_frontend_get_recording_output()) {
		o->active = false;
		o->paused = false;
		obs_output_release(o);
	}
	MockObs::EmitFrontendEvent(OBS_FRONTEND_EVENT_RECORDING_STOPPED);
}
bool obs_frontend_recording_active(void) { return State().recordActive; }
void obs_frontend_recording_pause(bool pause)
{
	State().recordPaused = pause;
	if (auto *o = obs_frontend_get_recording_output()) {
		o->paused = pause;
		obs_output_release(o);
	}
	MockObs::EmitFrontendEvent(pause ? OBS_FRONTEND_EVENT_RECORDING_PAUSED : OBS_FRONTEND_EVENT_RECORDING_UNPAUSED);
}
bool obs_frontend_recording_paused(void) { return State().recordPaused; }
bool obs_frontend_recording_split_file(void) { return State().recordActive; }
bool obs_frontend_recording_add_chapter(const char *) { return State().recordActive; }
obs_output_t *obs_frontend_get_recording_output(void) { return obs_get_output_by_name("adv_file_output"); }
void obs_frontend_replay_buffer_start(void)
{
	State().replayActive = true;
	MockObs::EmitFrontendEvent(OBS_FRONTEND_EVENT_REPLAY_BUFFER_STARTED);
}
void obs_frontend_replay_buffer_stop(void)
{
	State().replayActive = false;
	MockObs::EmitFrontendEvent(OBS_FRONTEND_EVENT_REPLAY_BUFFER_STOPPED);
}
void obs_frontend_replay_buffer_save(void) { MockObs::EmitFrontendEvent(OBS_FRONTEND_EVENT_REPLAY_BUFFER_SAVED); }
bool obs_frontend_replay_buffer_active(void) { return State().replayActive; }
obs_output_t *obs_frontend_get_replay_buffer_output(void) { return obs_get_output_by_name("replay_buffer"); }
void obs_frontend_start_virtualcam(void)
{
	State().virtualCamActive = true;
	MockObs::EmitFrontendEvent(OBS_FRONTEND_EVENT_VIRTUALCAM_STARTED);
}
void obs_frontend_stop_virtualcam(void)
{
	State().virtualCamActive = false;
	MockObs::EmitFrontendEvent(OBS_FRONTEND_EVENT_VIRTUALCAM_STOPPED);
}
bool obs_frontend_virtualcam_active(void) { return State().virtualCamActive; }
obs_output_t *obs_frontend_get_virtualcam_output(void) { return obs_get_output_by_name("virtualcam_output"); }
bool obs_frontend_preview_program_mode_active(void) { return State().studioMode; }
void obs_frontend_set_preview_program_mode(bool enable)
{
	State().studioMode = enable;
	MockObs::EmitFrontendEvent(enable ? OBS_FRONTEND_EVENT_STUDIO_MODE_ENABLED : OBS_FRONTEND_EVENT_STUDIO_MODE_DISABLED);
}
void obs_frontend_open_source_properties(obs_source_t *) {}
void obs_frontend_open_source_filters(obs_source_t *) {}
void obs_frontend_open_source_interaction(obs_source_t *) {}
void obs_frontend_open_projector(const char *, int, const char *, const char *) {}

} // extern "C"
