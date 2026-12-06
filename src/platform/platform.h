#ifndef LSW2_NATIVE_PLATFORM_H
#define LSW2_NATIVE_PLATFORM_H

#include <stdbool.h>

#include "hardware.h"

enum {
    BUTTON_A = 1u << 0, BUTTON_B = 1u << 1,
    BUTTON_SELECT = 1u << 2, BUTTON_START = 1u << 3,
    BUTTON_RIGHT = 1u << 4, BUTTON_LEFT = 1u << 5,
    BUTTON_UP = 1u << 6, BUTTON_DOWN = 1u << 7,
    BUTTON_R = 1u << 8, BUTTON_L = 1u << 9,
    BUTTON_X = 1u << 10, BUTTON_Y = 1u << 11,
    BUTTON_ALL = 0xfffu,
    BUTTON_DIRECTIONS = BUTTON_RIGHT | BUTTON_LEFT | BUTTON_UP | BUTTON_DOWN
};

typedef struct PlatformConfig {
    const char *keys;
    const char *dump_dir;
    const char *save_dir;
    const char *parity_dir;
    const char *replay_path;
    bool mute;
    int warp_slot;   /* -1 = disabled, 0..73 = target slot */
    int warp_from;   /* -1 = any non-hub, 0..73 = specific source slot */
    bool state_log;  /* emit state/status/warp lines to stdout */
    u32 dump_from;   /* first frame to dump (default 0) */
    u32 dump_every;  /* dump every N frames (default 1) */
    u32 frame_limit; /* 0 = unlimited */
} PlatformConfig;

typedef struct PlatformInput {
    u16 buttons;
    u16 touch_x, touch_y;
    bool touch_down;
    u16 analog_angle;
    bool analog_move;
} PlatformInput;

/* Host operations run synchronously on the emulation thread, including SDL events. */
extern const char platform_options[];
bool platform_init(const PlatformConfig *config);
bool platform_poll(u32 frame, PlatformInput *input);
bool platform_wants_frame(void);
void platform_present(u32 frame, const u32 *top, const u32 *bottom);
void platform_audio_queue(const s16 *samples, u32 frames);
void platform_shutdown(void);

/* A cooperative exit from a native game that has no return path. */
_Noreturn void ds_platform_stop(int status);

#endif
