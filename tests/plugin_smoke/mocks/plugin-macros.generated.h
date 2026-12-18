#pragma once

#include <util/base.h>

#define blog(level, msg, ...) blog(level, "[obs-websocket] " msg, ##__VA_ARGS__)
#define blog_debug(msg, ...)              \
	if (IsDebugEnabled())             \
		blog(LOG_INFO, "[debug] " msg, ##__VA_ARGS__)

#define OBS_WEBSOCKET_VERSION "5.7.6"
#define OBS_WEBSOCKET_RPC_VERSION 1
#define QT_TO_UTF8(str) (str).toUtf8().constData()
