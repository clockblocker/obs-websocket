#pragma once

#include <cmath>
#include <cstdbool>
#include <cstddef>
#include <cstdint>

#include <util/base.h>
#include <util/config-file.h>

#if defined(__SSE__) || defined(__x86_64__)
#include <xmmintrin.h>
#endif

#ifdef __cplusplus
extern "C" {
#endif

#define MAX_AUDIO_MIXES 6
#define MAX_AUDIO_CHANNELS 8
#define MAX_AV_PLANES 8
#define MAX_OUTPUT_VIDEO_ENCODERS 6

#define OBS_SOURCE_AUDIO (1u << 1)
#define OBS_SOURCE_ASYNC (1u << 2)
#define OBS_SOURCE_INTERACTION (1u << 5)
#define OBS_SOURCE_CAP_DISABLED (1u << 11)
#define OBS_SOURCE_MONITOR_BY_DEFAULT (1u << 15)

#define OBS_OUTPUT_VIDEO (1u << 0)
#define OBS_OUTPUT_AUDIO (1u << 1)
#define OBS_OUTPUT_ENCODED (1u << 2)
#define OBS_OUTPUT_MULTI_TRACK (1u << 3)
#define OBS_OUTPUT_SERVICE (1u << 4)

#define INTERACT_SHIFT_KEY (1u << 1)
#define INTERACT_CONTROL_KEY (1u << 2)
#define INTERACT_ALT_KEY (1u << 3)
#define INTERACT_COMMAND_KEY (1u << 10)

enum obs_canvas_flags {
	MAIN = (1 << 0),
	ACTIVATE = (1 << 1),
	MIX_AUDIO = (1 << 2),
	SCENE_REF = (1 << 3),
	EPHEMERAL = (1 << 4),
};

enum obs_source_type {
	OBS_SOURCE_TYPE_INPUT = 0,
	OBS_SOURCE_TYPE_FILTER = 1,
	OBS_SOURCE_TYPE_TRANSITION = 2,
	OBS_SOURCE_TYPE_SCENE = 3,
};

enum obs_monitoring_type {
	OBS_MONITORING_TYPE_NONE = 0,
	OBS_MONITORING_TYPE_MONITOR_ONLY = 1,
	OBS_MONITORING_TYPE_MONITOR_AND_OUTPUT = 2,
};

enum obs_media_state {
	OBS_MEDIA_STATE_NONE = 0,
	OBS_MEDIA_STATE_PLAYING = 1,
	OBS_MEDIA_STATE_OPENING = 2,
	OBS_MEDIA_STATE_BUFFERING = 3,
	OBS_MEDIA_STATE_PAUSED = 4,
	OBS_MEDIA_STATE_STOPPED = 5,
	OBS_MEDIA_STATE_ENDED = 6,
	OBS_MEDIA_STATE_ERROR = 7,
};

enum obs_bounds_type {
	OBS_BOUNDS_NONE = 0,
	OBS_BOUNDS_STRETCH = 1,
	OBS_BOUNDS_SCALE_INNER = 2,
	OBS_BOUNDS_SCALE_OUTER = 3,
	OBS_BOUNDS_SCALE_TO_WIDTH = 4,
	OBS_BOUNDS_SCALE_TO_HEIGHT = 5,
	OBS_BOUNDS_MAX_ONLY = 6,
};

enum obs_blending_type {
	OBS_BLEND_NORMAL = 0,
	OBS_BLEND_ADDITIVE = 1,
	OBS_BLEND_SUBTRACT = 2,
	OBS_BLEND_SCREEN = 3,
	OBS_BLEND_MULTIPLY = 4,
	OBS_BLEND_LIGHTEN = 5,
	OBS_BLEND_DARKEN = 6,
};

enum obs_blending_method {
	OBS_BLEND_METHOD_DEFAULT = 0,
	OBS_BLEND_METHOD_SRGB_OFF = 1,
};

enum obs_deinterlace_mode {
	OBS_DEINTERLACE_MODE_DISABLE = 0,
	OBS_DEINTERLACE_MODE_DISCARD = 1,
	OBS_DEINTERLACE_MODE_RETRO = 2,
	OBS_DEINTERLACE_MODE_BLEND = 3,
	OBS_DEINTERLACE_MODE_BLEND_2X = 4,
	OBS_DEINTERLACE_MODE_LINEAR = 5,
	OBS_DEINTERLACE_MODE_LINEAR_2X = 6,
	OBS_DEINTERLACE_MODE_YADIF = 7,
	OBS_DEINTERLACE_MODE_YADIF_2X = 8,
};

enum obs_deinterlace_field_order {
	OBS_DEINTERLACE_FIELD_ORDER_TOP = 0,
	OBS_DEINTERLACE_FIELD_ORDER_BOTTOM = 1,
};

enum obs_order_movement {
	OBS_ORDER_MOVE_UP = 0,
	OBS_ORDER_MOVE_DOWN = 1,
	OBS_ORDER_MOVE_TOP = 2,
	OBS_ORDER_MOVE_BOTTOM = 3,
};

enum obs_data_type {
	OBS_DATA_NULL = 0,
	OBS_DATA_STRING = 1,
	OBS_DATA_NUMBER = 2,
	OBS_DATA_BOOLEAN = 3,
	OBS_DATA_OBJECT = 4,
	OBS_DATA_ARRAY = 5,
};

enum obs_data_number_type {
	OBS_DATA_NUM_INVALID = 0,
	OBS_DATA_NUM_INT = 1,
	OBS_DATA_NUM_DOUBLE = 2,
};

enum obs_property_type {
	OBS_PROPERTY_INVALID = 0,
	OBS_PROPERTY_BOOL = 1,
	OBS_PROPERTY_INT = 2,
	OBS_PROPERTY_FLOAT = 3,
	OBS_PROPERTY_TEXT = 4,
	OBS_PROPERTY_PATH = 5,
	OBS_PROPERTY_LIST = 6,
	OBS_PROPERTY_COLOR = 7,
	OBS_PROPERTY_BUTTON = 8,
};

enum obs_combo_format {
	OBS_COMBO_FORMAT_INVALID = 0,
	OBS_COMBO_FORMAT_INT = 1,
	OBS_COMBO_FORMAT_FLOAT = 2,
	OBS_COMBO_FORMAT_STRING = 3,
};

enum obs_hotkey_registerer_type {
	OBS_HOTKEY_REGISTERER_FRONTEND = 0,
	OBS_HOTKEY_REGISTERER_SOURCE = 1,
	OBS_HOTKEY_REGISTERER_OUTPUT = 2,
	OBS_HOTKEY_REGISTERER_ENCODER = 3,
	OBS_HOTKEY_REGISTERER_SERVICE = 4,
};

enum obs_key {
	OBS_KEY_NONE = 0,
	OBS_KEY_A = 1,
	OBS_KEY_LAST_VALUE = 100,
};

enum obs_task_type {
	OBS_TASK_UI = 0,
	OBS_TASK_GRAPHICS = 1,
	OBS_TASK_AUDIO = 2,
};

enum obs_peak_meter_type {
	SAMPLE_PEAK_METER = 0,
	TRUE_PEAK_METER = 1,
};

enum gs_color_format { GS_RGBA = 0 };
enum gs_zstencil_format { GS_ZS_NONE = 0 };
enum gs_blend_type { GS_BLEND_ZERO = 0, GS_BLEND_ONE = 1 };
#define GS_CLEAR_COLOR (1u << 0)

struct vec2 {
	float x;
	float y;
};
struct vec4 {
	float x;
	float y;
	float z;
	float w;
};
static inline void vec2_set(struct vec2 *dst, float x, float y)
{
	dst->x = x;
	dst->y = y;
}
static inline void vec4_zero(struct vec4 *dst)
{
	dst->x = dst->y = dst->z = dst->w = 0.0f;
}

struct obs_transform_info {
	struct vec2 pos;
	float rot;
	struct vec2 scale;
	uint32_t alignment;
	enum obs_bounds_type bounds_type;
	uint32_t bounds_alignment;
	struct vec2 bounds;
	bool crop_to_bounds;
};

struct obs_sceneitem_crop {
	int left;
	int top;
	int right;
	int bottom;
};

struct obs_video_info {
	uint32_t fps_num;
	uint32_t fps_den;
	uint32_t base_width;
	uint32_t base_height;
	uint32_t output_width;
	uint32_t output_height;
};

struct obs_key_combination {
	uint32_t modifiers;
	enum obs_key key;
};
typedef struct obs_key_combination obs_key_combination_t;
typedef size_t obs_hotkey_id;

struct audio_data {
	uint8_t *data[MAX_AV_PLANES];
	uint32_t frames;
	uint64_t timestamp;
};

// Forward-declared opaque mock OBS objects
struct obs_data;
typedef struct obs_data obs_data_t;
struct obs_data_array;
typedef struct obs_data_array obs_data_array_t;
struct obs_data_item;
typedef struct obs_data_item obs_data_item_t;
struct obs_source;
typedef struct obs_source obs_source_t;
struct obs_weak_source;
typedef struct obs_weak_source obs_weak_source_t;
struct obs_scene;
typedef struct obs_scene obs_scene_t;
struct obs_scene_item;
typedef struct obs_scene_item obs_sceneitem_t;
struct obs_canvas;
typedef struct obs_canvas obs_canvas_t;
struct obs_output;
typedef struct obs_output obs_output_t;
struct obs_weak_output;
typedef struct obs_weak_output obs_weak_output_t;
struct obs_encoder;
typedef struct obs_encoder obs_encoder_t;
struct obs_weak_encoder;
typedef struct obs_weak_encoder obs_weak_encoder_t;
struct obs_service;
typedef struct obs_service obs_service_t;
struct obs_weak_service;
typedef struct obs_weak_service obs_weak_service_t;
struct obs_hotkey;
typedef struct obs_hotkey obs_hotkey_t;
struct obs_properties;
typedef struct obs_properties obs_properties_t;
struct obs_property;
typedef struct obs_property obs_property_t;
struct video_output;
typedef struct video_output video_t;
struct signal_handler;
typedef struct signal_handler signal_handler_t;
struct proc_handler;
typedef struct proc_handler proc_handler_t;
struct gs_texture_render;
typedef struct gs_texture_render gs_texrender_t;
struct gs_stage_surface;
typedef struct gs_stage_surface gs_stagesurf_t;
struct gs_texture;
typedef struct gs_texture gs_texture_t;

// calldata_t (compatible with `{0, 0, 0, 0}` in obs-websocket-api.h)
struct calldata {
	void *impl;
	size_t reserved1;
	size_t reserved2;
	bool reserved3;
};
typedef struct calldata calldata_t;

void calldata_init(calldata_t *data);
void calldata_free(calldata_t *data);
void calldata_set_int(calldata_t *data, const char *name, long long val);
void calldata_set_float(calldata_t *data, const char *name, double val);
void calldata_set_bool(calldata_t *data, const char *name, bool val);
void calldata_set_ptr(calldata_t *data, const char *name, void *ptr);
void calldata_set_string(calldata_t *data, const char *name, const char *str);
bool calldata_get_ptr(const calldata_t *data, const char *name, void **ptr);
bool calldata_get_string(const calldata_t *data, const char *name, const char **str);
long long calldata_int(const calldata_t *data, const char *name);
double calldata_float(const calldata_t *data, const char *name);
bool calldata_bool(const calldata_t *data, const char *name);
void *calldata_ptr(const calldata_t *data, const char *name);
const char *calldata_string(const calldata_t *data, const char *name);

// Signal & proc handlers
typedef void (*signal_callback_t)(void *data, calldata_t *cd);
typedef void (*proc_handler_proc_t)(void *data, calldata_t *cd);
signal_handler_t *signal_handler_create(void);
void signal_handler_destroy(signal_handler_t *sh);
void signal_handler_connect(signal_handler_t *sh, const char *signal, signal_callback_t cb, void *data);
void signal_handler_disconnect(signal_handler_t *sh, const char *signal, signal_callback_t cb, void *data);
void signal_handler_signal(signal_handler_t *sh, const char *signal, calldata_t *cd);

proc_handler_t *proc_handler_create(void);
void proc_handler_destroy(proc_handler_t *ph);
void proc_handler_add(proc_handler_t *ph, const char *decl, proc_handler_proc_t proc, void *data);
bool proc_handler_call(proc_handler_t *ph, const char *name, calldata_t *params);

// obs_data / obs_data_array / obs_data_item
obs_data_t *obs_data_create(void);
void obs_data_addref(obs_data_t *data);
void obs_data_release(obs_data_t *data);
void obs_data_apply(obs_data_t *target, obs_data_t *apply_data);
void obs_data_erase(obs_data_t *data, const char *name);
bool obs_data_has_user_value(obs_data_t *data, const char *name);
const char *obs_data_get_string(obs_data_t *data, const char *name);
long long obs_data_get_int(obs_data_t *data, const char *name);
double obs_data_get_double(obs_data_t *data, const char *name);
bool obs_data_get_bool(obs_data_t *data, const char *name);
obs_data_t *obs_data_get_obj(obs_data_t *data, const char *name);
obs_data_array_t *obs_data_get_array(obs_data_t *data, const char *name);
void obs_data_set_string(obs_data_t *data, const char *name, const char *val);
void obs_data_set_int(obs_data_t *data, const char *name, long long val);
void obs_data_set_double(obs_data_t *data, const char *name, double val);
void obs_data_set_bool(obs_data_t *data, const char *name, bool val);
void obs_data_set_obj(obs_data_t *data, const char *name, obs_data_t *obj);
void obs_data_set_array(obs_data_t *data, const char *name, obs_data_array_t *array);
const char *obs_data_get_json(obs_data_t *data);

obs_data_array_t *obs_data_array_create(void);
void obs_data_array_addref(obs_data_array_t *array);
void obs_data_array_release(obs_data_array_t *array);
size_t obs_data_array_count(obs_data_array_t *array);
obs_data_t *obs_data_array_item(obs_data_array_t *array, size_t idx);
void obs_data_array_push_back(obs_data_array_t *array, obs_data_t *obj);

obs_data_item_t *obs_data_first(obs_data_t *data);
obs_data_item_t *obs_data_item_byname(obs_data_t *data, const char *name);
bool obs_data_item_next(obs_data_item_t **item);
void obs_data_item_release(obs_data_item_t **item);
const char *obs_data_item_get_name(obs_data_item_t *item);
enum obs_data_type obs_data_item_gettype(obs_data_item_t *item);
enum obs_data_number_type obs_data_item_numtype(obs_data_item_t *item);
bool obs_data_item_has_user_value(obs_data_item_t *item);
const char *obs_data_item_get_string(obs_data_item_t *item);
long long obs_data_item_get_int(obs_data_item_t *item);
double obs_data_item_get_double(obs_data_item_t *item);
bool obs_data_item_get_bool(obs_data_item_t *item);
obs_data_t *obs_data_item_get_obj(obs_data_item_t *item);
obs_data_array_t *obs_data_item_get_array(obs_data_item_t *item);

// Core OBS global queries
uint32_t obs_get_version(void);
const char *obs_get_version_string(void);
double obs_get_active_fps(void);
uint64_t obs_get_average_frame_time_ns(void);
uint32_t obs_get_lagged_frames(void);
uint32_t obs_get_total_frames(void);
video_t *obs_get_video(void);
bool obs_get_video_info(struct obs_video_info *ovi);
bool obs_video_active(void);
uint64_t video_output_get_frame_time(const video_t *video);
uint32_t video_output_get_skipped_frames(const video_t *video);
uint32_t video_output_get_total_frames(const video_t *video);
bool obs_audio_monitoring_available(void);
signal_handler_t *obs_get_signal_handler(void);
proc_handler_t *obs_get_proc_handler(void);
obs_source_t *obs_get_output_source(uint32_t channel);
void obs_queue_task(enum obs_task_type type, void (*task)(void *), void *param, bool wait);
void obs_add_tick_callback(void (*tick)(void *, float), void *param);
void obs_remove_tick_callback(void (*tick)(void *, float), void *param);
void obs_enter_graphics(void);
void obs_leave_graphics(void);

// Volume helpers
#ifdef __cplusplus
static inline float obs_mul_to_db(float mul) { return (mul == 0.0f) ? -INFINITY : (20.0f * std::log10(mul)); }
static inline float obs_db_to_mul(float db) { return std::isfinite(db) ? std::pow(10.0f, db / 20.0f) : 0.0f; }
#else
static inline float obs_mul_to_db(float mul) { return (mul == 0.0f) ? -INFINITY : (20.0f * log10f(mul)); }
static inline float obs_db_to_mul(float db) { return isfinite(db) ? powf(10.0f, db / 20.0f) : 0.0f; }
#endif

// Canvas API
obs_canvas_t *obs_get_main_canvas(void);
obs_canvas_t *obs_get_canvas_by_uuid(const char *uuid);
obs_canvas_t *obs_canvas_get_ref(obs_canvas_t *canvas);
void obs_canvas_release(obs_canvas_t *canvas);
const char *obs_canvas_get_name(obs_canvas_t *canvas);
const char *obs_canvas_get_uuid(obs_canvas_t *canvas);
uint32_t obs_canvas_get_flags(obs_canvas_t *canvas);
bool obs_canvas_get_video_info(obs_canvas_t *canvas, struct obs_video_info *ovi);
bool obs_canvas_removed(obs_canvas_t *canvas);
signal_handler_t *obs_canvas_get_signal_handler(obs_canvas_t *canvas);
obs_source_t *obs_canvas_get_source_by_name(obs_canvas_t *canvas, const char *name);
obs_scene_t *obs_canvas_scene_create(obs_canvas_t *canvas, const char *name);
void obs_canvas_enum_scenes(obs_canvas_t *canvas, bool (*cb)(void *, obs_source_t *), void *param);
void obs_enum_canvases(bool (*cb)(void *, obs_canvas_t *), void *param);

// Source / Input / Filter / Transition API
obs_source_t *obs_get_source_by_name(const char *name);
obs_source_t *obs_get_source_by_uuid(const char *uuid);
obs_source_t *obs_source_get_ref(obs_source_t *source);
void obs_source_release(obs_source_t *source);
void obs_source_remove(obs_source_t *source);
bool obs_source_removed(const obs_source_t *source);
obs_weak_source_t *obs_source_get_weak_source(obs_source_t *source);
void obs_weak_source_addref(obs_weak_source_t *weak);
void obs_weak_source_release(obs_weak_source_t *weak);
obs_source_t *obs_weak_source_get_source(obs_weak_source_t *weak);
bool obs_weak_source_expired(obs_weak_source_t *weak);
bool obs_weak_source_references_source(obs_weak_source_t *weak, obs_source_t *source);

obs_source_t *obs_source_create(const char *id, const char *name, obs_data_t *settings, obs_data_t *hotkey_data);
obs_source_t *obs_source_create_private(const char *id, const char *name, obs_data_t *settings);
const char *obs_source_get_name(const obs_source_t *source);
void obs_source_set_name(obs_source_t *source, const char *name);
const char *obs_source_get_uuid(const obs_source_t *source);
const char *obs_source_get_id(const obs_source_t *source);
const char *obs_source_get_unversioned_id(const obs_source_t *source);
enum obs_source_type obs_source_get_type(const obs_source_t *source);
uint32_t obs_source_get_output_flags(const obs_source_t *source);
uint32_t obs_get_source_output_flags(const char *id);
obs_canvas_t *obs_source_get_canvas(const obs_source_t *source);
bool obs_source_is_group(const obs_source_t *source);
bool obs_source_active(const obs_source_t *source);
bool obs_source_showing(const obs_source_t *source);
void obs_source_inc_showing(obs_source_t *source);
void obs_source_dec_showing(obs_source_t *source);
uint32_t obs_source_get_width(obs_source_t *source);
uint32_t obs_source_get_height(obs_source_t *source);
void obs_source_video_render(obs_source_t *source);
bool obs_source_configurable(const obs_source_t *source);
obs_data_t *obs_source_get_settings(const obs_source_t *source);
obs_data_t *obs_source_get_private_settings(obs_source_t *source);
obs_data_t *obs_get_source_defaults(const char *id);
void obs_source_update(obs_source_t *source, obs_data_t *settings);
void obs_source_reset_settings(obs_source_t *source, obs_data_t *settings);
void obs_source_update_properties(obs_source_t *source);
signal_handler_t *obs_source_get_signal_handler(const obs_source_t *source);
bool obs_source_muted(const obs_source_t *source);
void obs_source_set_muted(obs_source_t *source, bool muted);
float obs_source_get_volume(const obs_source_t *source);
void obs_source_set_volume(obs_source_t *source, float volume);
float obs_source_get_balance_value(const obs_source_t *source);
void obs_source_set_balance_value(obs_source_t *source, float balance);
int64_t obs_source_get_sync_offset(const obs_source_t *source);
void obs_source_set_sync_offset(obs_source_t *source, int64_t offset);
uint32_t obs_source_get_audio_mixers(const obs_source_t *source);
void obs_source_set_audio_mixers(obs_source_t *source, uint32_t mixers);
enum obs_monitoring_type obs_source_get_monitoring_type(const obs_source_t *source);
void obs_source_set_monitoring_type(obs_source_t *source, enum obs_monitoring_type type);
enum obs_deinterlace_mode obs_source_get_deinterlace_mode(const obs_source_t *source);
void obs_source_set_deinterlace_mode(obs_source_t *source, enum obs_deinterlace_mode mode);
enum obs_deinterlace_field_order obs_source_get_deinterlace_field_order(const obs_source_t *source);
void obs_source_set_deinterlace_field_order(obs_source_t *source, enum obs_deinterlace_field_order order);
bool obs_source_enabled(const obs_source_t *source);
void obs_source_set_enabled(obs_source_t *source, bool enabled);
obs_source_t *obs_filter_get_parent(const obs_source_t *filter);
obs_source_t *obs_source_get_filter_by_name(obs_source_t *source, const char *name);
void obs_source_filter_add(obs_source_t *source, obs_source_t *filter);
void obs_source_filter_remove(obs_source_t *source, obs_source_t *filter);
void obs_source_filter_set_order(obs_source_t *source, obs_source_t *filter, enum obs_order_movement movement);
void obs_source_enum_filters(obs_source_t *source, void (*cb)(obs_source_t *, obs_source_t *, void *), void *param);
bool obs_transition_fixed(obs_source_t *transition);
float obs_transition_get_time(obs_source_t *transition);
enum obs_media_state obs_source_media_get_state(obs_source_t *source);
int64_t obs_source_media_get_duration(obs_source_t *source);
int64_t obs_source_media_get_time(obs_source_t *source);
void obs_source_media_set_time(obs_source_t *source, int64_t ms);
void obs_source_media_play_pause(obs_source_t *source, bool pause);
void obs_source_media_restart(obs_source_t *source);
void obs_source_media_stop(obs_source_t *source);
void obs_source_media_next(obs_source_t *source);
void obs_source_media_previous(obs_source_t *source);
typedef void (*obs_source_audio_capture_t)(void *param, obs_source_t *source, const struct audio_data *audio_data, bool muted);
void obs_source_add_audio_capture_callback(obs_source_t *source, obs_source_audio_capture_t cb, void *param);
void obs_source_remove_audio_capture_callback(obs_source_t *source, obs_source_audio_capture_t cb, void *param);
void obs_enum_sources(bool (*cb)(void *, obs_source_t *), void *param);
void obs_enum_scenes(bool (*cb)(void *, obs_source_t *), void *param);
bool obs_enum_input_types2(size_t idx, const char **id, const char **unversioned_id);
bool obs_enum_filter_types(size_t idx, const char **id);
bool obs_enum_transition_types(size_t idx, const char **id);

// Properties
obs_properties_t *obs_source_properties(const obs_source_t *source);
void obs_properties_destroy(obs_properties_t *props);
obs_property_t *obs_properties_get(obs_properties_t *props, const char *property);
enum obs_property_type obs_property_get_type(obs_property_t *p);
bool obs_property_enabled(obs_property_t *p);
bool obs_property_button_clicked(obs_property_t *p, void *obj);
enum obs_combo_format obs_property_list_format(obs_property_t *p);
size_t obs_property_list_item_count(obs_property_t *p);
const char *obs_property_list_item_name(obs_property_t *p, size_t idx);
bool obs_property_list_item_disabled(obs_property_t *p, size_t idx);
long long obs_property_list_item_int(obs_property_t *p, size_t idx);
double obs_property_list_item_float(obs_property_t *p, size_t idx);
const char *obs_property_list_item_string(obs_property_t *p, size_t idx);

// Scene & SceneItem API
obs_scene_t *obs_scene_from_source(const obs_source_t *source);
obs_scene_t *obs_group_from_source(const obs_source_t *source);
obs_source_t *obs_scene_get_source(const obs_scene_t *scene);
obs_scene_t *obs_scene_get_ref(obs_scene_t *scene);
void obs_scene_release(obs_scene_t *scene);
obs_sceneitem_t *obs_scene_add(obs_scene_t *scene, obs_source_t *source);
void obs_scene_atomic_update(obs_scene_t *scene, void (*func)(void *, obs_scene_t *), void *data);
void obs_scene_enum_items(obs_scene_t *scene, bool (*cb)(obs_scene_t *, obs_sceneitem_t *, void *), void *param);
obs_sceneitem_t *obs_scene_find_sceneitem_by_id(obs_scene_t *scene, int64_t id);

void obs_sceneitem_addref(obs_sceneitem_t *item);
void obs_sceneitem_release(obs_sceneitem_t *item);
void obs_sceneitem_remove(obs_sceneitem_t *item);
int64_t obs_sceneitem_get_id(const obs_sceneitem_t *item);
int obs_sceneitem_get_order_position(obs_sceneitem_t *item);
void obs_sceneitem_set_order_position(obs_sceneitem_t *item, int position);
obs_source_t *obs_sceneitem_get_source(const obs_sceneitem_t *item);
obs_scene_t *obs_sceneitem_get_scene(const obs_sceneitem_t *item);
bool obs_sceneitem_is_group(obs_sceneitem_t *item);
bool obs_sceneitem_visible(const obs_sceneitem_t *item);
bool obs_sceneitem_set_visible(obs_sceneitem_t *item, bool visible);
bool obs_sceneitem_locked(const obs_sceneitem_t *item);
bool obs_sceneitem_set_locked(obs_sceneitem_t *item, bool lock);
void obs_sceneitem_get_info2(const obs_sceneitem_t *item, struct obs_transform_info *info);
void obs_sceneitem_set_info2(obs_sceneitem_t *item, const struct obs_transform_info *info);
void obs_sceneitem_get_crop(const obs_sceneitem_t *item, struct obs_sceneitem_crop *crop);
void obs_sceneitem_set_crop(obs_sceneitem_t *item, const struct obs_sceneitem_crop *crop);
enum obs_blending_type obs_sceneitem_get_blending_mode(const obs_sceneitem_t *item);
void obs_sceneitem_set_blending_mode(obs_sceneitem_t *item, enum obs_blending_type type);
enum obs_blending_method obs_sceneitem_get_blending_method(const obs_sceneitem_t *item);
void obs_sceneitem_set_blending_method(obs_sceneitem_t *item, enum obs_blending_method method);
obs_data_t *obs_sceneitem_get_private_settings(obs_sceneitem_t *item);

// Output / Encoder / Service / Hotkey API
obs_output_t *obs_get_output_by_name(const char *name);
obs_output_t *obs_output_get_ref(obs_output_t *output);
void obs_output_release(obs_output_t *output);
obs_output_t *obs_weak_output_get_output(obs_weak_output_t *weak);
void obs_weak_output_addref(obs_weak_output_t *weak);
void obs_weak_output_release(obs_weak_output_t *weak);
void obs_enum_outputs(bool (*cb)(void *, obs_output_t *), void *param);
const char *obs_output_get_name(const obs_output_t *output);
const char *obs_output_get_id(const obs_output_t *output);
uint32_t obs_output_get_width(const obs_output_t *output);
uint32_t obs_output_get_height(const obs_output_t *output);
uint32_t obs_output_get_flags(const obs_output_t *output);
bool obs_output_active(const obs_output_t *output);
bool obs_output_paused(const obs_output_t *output);
bool obs_output_reconnecting(const obs_output_t *output);
float obs_output_get_congestion(obs_output_t *output);
uint64_t obs_output_get_total_bytes(const obs_output_t *output);
int obs_output_get_frames_dropped(const obs_output_t *output);
int obs_output_get_total_frames(const obs_output_t *output);
video_t *obs_output_video(const obs_output_t *output);
obs_encoder_t *obs_output_get_video_encoder2(const obs_output_t *output, size_t idx);
obs_data_t *obs_output_get_settings(const obs_output_t *output);
void obs_output_update(obs_output_t *output, obs_data_t *settings);
bool obs_output_start(obs_output_t *output);
void obs_output_stop(obs_output_t *output);
signal_handler_t *obs_output_get_signal_handler(const obs_output_t *output);
void obs_output_output_caption_text2(obs_output_t *output, const char *caption_text, double display_duration);

obs_encoder_t *obs_encoder_get_ref(obs_encoder_t *encoder);
void obs_encoder_release(obs_encoder_t *encoder);
obs_encoder_t *obs_weak_encoder_get_encoder(obs_weak_encoder_t *weak);
void obs_weak_encoder_addref(obs_weak_encoder_t *weak);
void obs_weak_encoder_release(obs_weak_encoder_t *weak);
const char *obs_encoder_get_name(const obs_encoder_t *encoder);
uint32_t obs_encoder_get_frame_rate_divisor(const obs_encoder_t *encoder);

obs_service_t *obs_service_create(const char *id, const char *name, obs_data_t *settings, obs_data_t *hotkey_data);
obs_service_t *obs_service_get_ref(obs_service_t *service);
void obs_service_release(obs_service_t *service);
obs_service_t *obs_weak_service_get_service(obs_weak_service_t *weak);
void obs_weak_service_addref(obs_weak_service_t *weak);
void obs_weak_service_release(obs_weak_service_t *weak);
const char *obs_service_get_name(const obs_service_t *service);
const char *obs_service_get_type(const obs_service_t *service);
obs_data_t *obs_service_get_settings(const obs_service_t *service);
void obs_service_update(obs_service_t *service, obs_data_t *settings);

void obs_enum_hotkeys(bool (*cb)(void *, obs_hotkey_id, obs_hotkey_t *), void *data);
obs_hotkey_id obs_hotkey_get_id(const obs_hotkey_t *key);
const char *obs_hotkey_get_name(const obs_hotkey_t *key);
enum obs_hotkey_registerer_type obs_hotkey_get_registerer_type(const obs_hotkey_t *key);
void *obs_hotkey_get_registerer(const obs_hotkey_t *key);
bool obs_hotkey_trigger_routed_callback(obs_hotkey_id id, bool pressed);
void obs_hotkey_inject_event(obs_key_combination_t combo, bool pressed);
enum obs_key obs_key_from_name(const char *name);

// Graphics stubs for GetSourceScreenshot / SaveSourceScreenshot
gs_texrender_t *gs_texrender_create(enum gs_color_format format, enum gs_zstencil_format zsformat);
void gs_texrender_destroy(gs_texrender_t *texrender);
void gs_texrender_reset(gs_texrender_t *texrender);
bool gs_texrender_begin(gs_texrender_t *texrender, uint32_t cx, uint32_t cy);
void gs_texrender_end(gs_texrender_t *texrender);
gs_texture_t *gs_texrender_get_texture(const gs_texrender_t *texrender);
gs_stagesurf_t *gs_stagesurface_create(uint32_t width, uint32_t height, enum gs_color_format color_format);
void gs_stagesurface_destroy(gs_stagesurf_t *stagesurf);
void gs_stage_texture(gs_stagesurf_t *dst, gs_texture_t *src);
bool gs_stagesurface_map(gs_stagesurf_t *stagesurf, uint8_t **data, uint32_t *linesize);
void gs_stagesurface_unmap(gs_stagesurf_t *stagesurf);
void gs_clear(uint32_t clear_flags, const struct vec4 *color, float depth, uint8_t stencil);
void gs_ortho(float left, float right, float top, float bottom, float znear, float zfar);
void gs_blend_state_push(void);
void gs_blend_state_pop(void);
void gs_blend_function(enum gs_blend_type src, enum gs_blend_type dest);

#ifdef __cplusplus
}
#endif
