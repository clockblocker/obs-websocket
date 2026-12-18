#pragma once

#include <functional>
#include <string>
#include <vector>

#include <obs.h>
#include <obs-frontend-api.h>

#include "obs-websocket.h"

namespace MockObs {

struct CapturedEvent {
	uint64_t requiredIntent = 0;
	std::string eventType;
	std::string eventDataJson;
	uint8_t rpcVersion = 0;
};

void Reset(const std::string &configDir = "");
void Shutdown();

void SetBroadcastEventSink(std::function<void(const CapturedEvent &)> sink);
const std::vector<CapturedEvent> &GetCapturedEvents();
void ClearCapturedEvents();

void EmitFrontendEvent(enum obs_frontend_event ev);
obs_source_t *FindSourceByNameRaw(const std::string &name);
obs_scene_t *FindSceneByNameRaw(const std::string &name);
obs_canvas_t *FindCanvasByUuidRaw(const std::string &uuid);

} // namespace MockObs
