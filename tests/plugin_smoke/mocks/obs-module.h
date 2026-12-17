#pragma once

#include <obs.h>

#ifdef __cplusplus
extern "C" {
#endif

char *obs_module_config_path(const char *file);
const char *obs_module_text(const char *lookup);

#ifdef __cplusplus
}
#endif
