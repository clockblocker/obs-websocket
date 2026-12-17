#pragma once

#include <cstdint>

#ifdef __cplusplus
extern "C" {
#endif

struct config_data;
typedef struct config_data config_t;

bool config_has_user_value(config_t *config, const char *section, const char *name);
bool config_has_default_value(config_t *config, const char *section, const char *name);
const char *config_get_string(config_t *config, const char *section, const char *name);
const char *config_get_default_string(config_t *config, const char *section, const char *name);
bool config_get_bool(config_t *config, const char *section, const char *name);
uint64_t config_get_uint(config_t *config, const char *section, const char *name);
int64_t config_get_int(config_t *config, const char *section, const char *name);
void config_set_string(config_t *config, const char *section, const char *name, const char *value);
void config_set_bool(config_t *config, const char *section, const char *name, bool value);
void config_set_uint(config_t *config, const char *section, const char *name, uint64_t value);
bool config_remove_value(config_t *config, const char *section, const char *name);
int config_save(config_t *config);
int config_save_safe(config_t *config, const char *temp_ext, const char *backup_ext);

#ifdef __cplusplus
}
#endif
