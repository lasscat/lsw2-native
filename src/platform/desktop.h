#ifndef LSW2_NATIVE_DESKTOP_H
#define LSW2_NATIVE_DESKTOP_H

#include <SDL3/SDL.h>

#include "platform.h"

typedef enum ScreenLayout {
    LAYOUT_STACKED, LAYOUT_SIDE_BY_SIDE, LAYOUT_TOP_ONLY, LAYOUT_BOTTOM_ONLY, LAYOUT_COUNT
} ScreenLayout;

typedef enum ScreenScale {
    SCALE_NEAREST, SCALE_INTEGER, SCALE_LINEAR, SCALE_COUNT
} ScreenScale;

enum { DESKTOP_BUTTON_COUNT = 12 };

typedef struct DesktopConfig {
    char *rom_path;
    char *texture_pack;
    SDL_Scancode keys[DESKTOP_BUTTON_COUNT];
    SDL_GamepadButton buttons[DESKTOP_BUTTON_COUNT];
    SDL_GamepadAxis axis_x, axis_y;
    int deadzone, width, height, volume, resolution_scale;
    ScreenLayout layout;
    ScreenScale scale;
    bool fullscreen, mute, present_60, widescreen, gpu_3d, video_stats, texture_keys, analog_stick;
    bool skip_intro, debug_crashes;
} DesktopConfig;

void desktop_config_defaults(DesktopConfig *config);
void desktop_config_load(DesktopConfig *config, const char *path);
bool desktop_config_save(const DesktopConfig *config, const char *path);
bool desktop_key_reserved(SDL_Scancode key);
void desktop_controls(const DesktopConfig *config, const bool *keys, int key_count,
                      SDL_Gamepad *gamepad, PlatformInput *input);

typedef struct ScreenRects {
    SDL_FRect top, bottom;
} ScreenRects;

ScreenRects desktop_screen_rects(ScreenLayout layout, ScreenScale scale, int width, int height,
                                bool widescreen);
bool desktop_touch(const ScreenRects *rects, float x, float y, PlatformInput *input);

/* Prepare the SDL frontend and load a ROM before starting the guest. */
int desktop_load_rom(const char *requested, const PlatformConfig *options, const char *pref_override);

#endif
