#ifndef LSW2_NATIVE_CRASH_LOG_H
#define LSW2_NATIVE_CRASH_LOG_H

#include <stdbool.h>
#include <stddef.h>

#include "ds_debug.h"
#include "platform.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct CrashSessionMeta {
    const char *crashes_dir;
    const char *owner;
    const char *texture_pack;
    int resolution_scale;
    bool widescreen;
    bool gpu_3d;
    bool present_60;
    bool skip_intro;
    bool analog_stick;
    bool replay_complete;
    u32 start_frame;
    bool has_rtc;
    s32 rtc_year, rtc_month, rtc_day, rtc_week, rtc_hour, rtc_minute, rtc_second;
    const u8 *initial_save;
    u32 initial_save_size;
} CrashSessionMeta;

typedef struct CrashReplayInput {
    u64 poll_index;
    PlatformInput input;
} CrashReplayInput;

typedef struct CrashReplayConfig {
    u64 poll_index;
    int scale;
    bool wide;
    bool gpu_3d;
} CrashReplayConfig;

typedef struct CrashReplayDebug {
    u64 poll_index;
    DsDebugEventKind kind;
    int value;
} CrashReplayDebug;

typedef struct CrashReplay {
    bool replay_complete;
    bool has_rtc;
    s32 rtc_year, rtc_month, rtc_day, rtc_week, rtc_hour, rtc_minute, rtc_second;
    char owner[16];
    int resolution_scale;
    bool widescreen;
    bool gpu_3d;
    u32 crash_frame;
    u8 *save_data;
    u32 save_size;
    CrashReplayInput *inputs;
    size_t input_count;
    CrashReplayConfig *configs;
    size_t config_count;
    CrashReplayDebug *debug_events;
    size_t debug_count;
} CrashReplay;

bool ds_crash_log_start(const CrashSessionMeta *meta);
bool ds_crash_log_active(void);
bool ds_crash_log_is_full_replay(void);
const char *ds_crash_log_dir(void);
void ds_crash_log_record_input(u64 poll_index, const PlatformInput *input);
void ds_crash_log_record_config(u64 poll_index, int scale, bool wide, bool gpu_3d);
void ds_crash_log_record_debug(u64 poll_index, DsDebugEventKind kind, int value);
void ds_crash_log_record_update(void);
void ds_crash_log_record_state(u32 type, s32 a2, s32 a3, s32 a4);
void ds_crash_log_note_fatal(const char *msg);
void ds_crash_log_finish(int exit_status);
void ds_crash_log_stop_discard(void);
bool ds_crash_log_take_last_crash(const char *crashes_dir, char *out_path, size_t out_cap);

bool ds_crash_replay_load(const char *path, CrashReplay *out, char *err, size_t err_cap);
void ds_crash_replay_free(CrashReplay *replay);

#ifdef __cplusplus
}
#endif

#endif /* LSW2_NATIVE_CRASH_LOG_H */
