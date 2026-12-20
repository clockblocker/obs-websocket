#pragma once

#include <obs.h>

#ifdef __cplusplus
extern "C" {
#endif

enum obs_frontend_event {
	OBS_FRONTEND_EVENT_STREAMING_STARTING = 0,
	OBS_FRONTEND_EVENT_STREAMING_STARTED,
	OBS_FRONTEND_EVENT_STREAMING_STOPPING,
	OBS_FRONTEND_EVENT_STREAMING_STOPPED,
	OBS_FRONTEND_EVENT_RECORDING_STARTING,
	OBS_FRONTEND_EVENT_RECORDING_STARTED,
	OBS_FRONTEND_EVENT_RECORDING_STOPPING,
	OBS_FRONTEND_EVENT_RECORDING_STOPPED,
	OBS_FRONTEND_EVENT_SCENE_CHANGED,
	OBS_FRONTEND_EVENT_SCENE_LIST_CHANGED,
	OBS_FRONTEND_EVENT_TRANSITION_CHANGED,
	OBS_FRONTEND_EVENT_TRANSITION_STOPPED,
	OBS_FRONTEND_EVENT_TRANSITION_LIST_CHANGED,
	OBS_FRONTEND_EVENT_SCENE_COLLECTION_CHANGED,
	OBS_FRONTEND_EVENT_SCENE_COLLECTION_LIST_CHANGED,
	OBS_FRONTEND_EVENT_PROFILE_CHANGED,
	OBS_FRONTEND_EVENT_PROFILE_LIST_CHANGED,
	OBS_FRONTEND_EVENT_EXIT,
	OBS_FRONTEND_EVENT_REPLAY_BUFFER_STARTING,
	OBS_FRONTEND_EVENT_REPLAY_BUFFER_STARTED,
	OBS_FRONTEND_EVENT_REPLAY_BUFFER_STOPPING,
	OBS_FRONTEND_EVENT_REPLAY_BUFFER_STOPPED,
	OBS_FRONTEND_EVENT_STUDIO_MODE_ENABLED,
	OBS_FRONTEND_EVENT_STUDIO_MODE_DISABLED,
	OBS_FRONTEND_EVENT_PREVIEW_SCENE_CHANGED,
	OBS_FRONTEND_EVENT_SCENE_COLLECTION_CLEANUP,
	OBS_FRONTEND_EVENT_FINISHED_LOADING,
	OBS_FRONTEND_EVENT_RECORDING_PAUSED,
	OBS_FRONTEND_EVENT_RECORDING_UNPAUSED,
	OBS_FRONTEND_EVENT_TRANSITION_DURATION_CHANGED,
	OBS_FRONTEND_EVENT_REPLAY_BUFFER_SAVED,
	OBS_FRONTEND_EVENT_VIRTUALCAM_STARTED,
	OBS_FRONTEND_EVENT_VIRTUALCAM_STOPPED,
	OBS_FRONTEND_EVENT_TBAR_VALUE_CHANGED,
	OBS_FRONTEND_EVENT_SCENE_COLLECTION_CHANGING,
	OBS_FRONTEND_EVENT_PROFILE_CHANGING,
	OBS_FRONTEND_EVENT_SCRIPTING_SHUTDOWN,
	OBS_FRONTEND_EVENT_SCREENSHOT_TAKEN,
};

typedef void (*obs_frontend_event_cb)(enum obs_frontend_event event, void *private_data);

struct obs_frontend_source_list_array {
	obs_source_t **array;
	size_t num;
};
struct obs_frontend_source_list {
	struct obs_frontend_source_list_array sources;
};

void obs_frontend_source_list_free(struct obs_frontend_source_list *source_list);

void obs_frontend_add_event_callback(obs_frontend_event_cb callback, void *private_data);
void obs_frontend_remove_event_callback(obs_frontend_event_cb callback, void *private_data);

void obs_frontend_get_scenes(struct obs_frontend_source_list *sources);
obs_source_t *obs_frontend_get_current_scene(void);
void obs_frontend_set_current_scene(obs_source_t *scene);
obs_source_t *obs_frontend_get_current_preview_scene(void);
void obs_frontend_set_current_preview_scene(obs_source_t *scene);

void obs_frontend_get_transitions(struct obs_frontend_source_list *sources);
obs_source_t *obs_frontend_get_current_transition(void);
void obs_frontend_set_current_transition(obs_source_t *transition);
int obs_frontend_get_transition_duration(void);
void obs_frontend_set_transition_duration(int duration);
void obs_frontend_set_tbar_position(int position);
void obs_frontend_release_tbar(void);

char **obs_frontend_get_scene_collections(void);
char *obs_frontend_get_current_scene_collection(void);
void obs_frontend_set_current_scene_collection(const char *collection);
bool obs_frontend_add_scene_collection(const char *name);

char **obs_frontend_get_profiles(void);
char *obs_frontend_get_current_profile(void);
char *obs_frontend_get_current_profile_path(void);
void obs_frontend_set_current_profile(const char *profile);
void obs_frontend_create_profile(const char *name);
void obs_frontend_delete_profile(const char *name);

config_t *obs_frontend_get_app_config(void);
config_t *obs_frontend_get_profile_config(void);
void obs_frontend_reset_video(void);

obs_service_t *obs_frontend_get_streaming_service(void);
void obs_frontend_set_streaming_service(obs_service_t *service);
void obs_frontend_save_streaming_service(void);

char *obs_frontend_get_current_record_output_path(void);
char *obs_frontend_get_last_replay(void);
char *obs_frontend_get_last_screenshot(void);

void obs_frontend_streaming_start(void);
void obs_frontend_streaming_stop(void);
bool obs_frontend_streaming_active(void);
obs_output_t *obs_frontend_get_streaming_output(void);

void obs_frontend_recording_start(void);
void obs_frontend_recording_stop(void);
bool obs_frontend_recording_active(void);
void obs_frontend_recording_pause(bool pause);
bool obs_frontend_recording_paused(void);
bool obs_frontend_recording_split_file(void);
bool obs_frontend_recording_add_chapter(const char *name);
obs_output_t *obs_frontend_get_recording_output(void);

void obs_frontend_replay_buffer_start(void);
void obs_frontend_replay_buffer_stop(void);
void obs_frontend_replay_buffer_save(void);
bool obs_frontend_replay_buffer_active(void);
obs_output_t *obs_frontend_get_replay_buffer_output(void);

void obs_frontend_start_virtualcam(void);
void obs_frontend_stop_virtualcam(void);
bool obs_frontend_virtualcam_active(void);
obs_output_t *obs_frontend_get_virtualcam_output(void);

bool obs_frontend_preview_program_mode_active(void);
void obs_frontend_set_preview_program_mode(bool enable);
void obs_frontend_open_source_properties(obs_source_t *source);
void obs_frontend_open_source_filters(obs_source_t *source);
void obs_frontend_open_source_interaction(obs_source_t *source);
void obs_frontend_open_projector(const char *type, int monitor, const char *geometry, const char *name);

#ifdef __cplusplus
}
#endif
