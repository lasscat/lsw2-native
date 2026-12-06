#include "desktop.h"
#include "ds_host_file.h"

#include <errno.h>
#include <stdlib.h>
#include <string.h>

static const char *const button_names[] = {
    "a", "b", "select", "start", "right", "left", "up", "down", "r", "l", "x", "y"
};
static const char *const layout_names[] = {"stacked", "side-by-side", "top-only", "bottom-only"};
static const char *const scale_names[] = {"nearest", "integer", "linear"};

void desktop_config_defaults(DesktopConfig *config) {
    *config = (DesktopConfig){
        .keys = {
            SDL_SCANCODE_X, SDL_SCANCODE_Z, SDL_SCANCODE_RSHIFT, SDL_SCANCODE_RETURN,
            SDL_SCANCODE_RIGHT, SDL_SCANCODE_LEFT, SDL_SCANCODE_UP, SDL_SCANCODE_DOWN,
            SDL_SCANCODE_W, SDL_SCANCODE_Q, SDL_SCANCODE_S, SDL_SCANCODE_A
        },
        .buttons = {
            SDL_GAMEPAD_BUTTON_EAST, SDL_GAMEPAD_BUTTON_SOUTH, SDL_GAMEPAD_BUTTON_BACK,
            SDL_GAMEPAD_BUTTON_START, SDL_GAMEPAD_BUTTON_DPAD_RIGHT, SDL_GAMEPAD_BUTTON_DPAD_LEFT,
            SDL_GAMEPAD_BUTTON_DPAD_UP, SDL_GAMEPAD_BUTTON_DPAD_DOWN, SDL_GAMEPAD_BUTTON_RIGHT_SHOULDER,
            SDL_GAMEPAD_BUTTON_LEFT_SHOULDER, SDL_GAMEPAD_BUTTON_NORTH, SDL_GAMEPAD_BUTTON_WEST
        },
        .axis_x = SDL_GAMEPAD_AXIS_LEFTX,
        .axis_y = SDL_GAMEPAD_AXIS_LEFTY,
        .deadzone = 16000,
        .width = DS_SCREEN_WIDTH * 2,
        .height = DS_SCREEN_HEIGHT * 4,
        .volume = 100,
        .resolution_scale = 1
    };
}

static int name_index(const char *value, const char *const *names, int count) {
    for (int i = 0; i < count; i++) {
        if (SDL_strcasecmp(value, names[i]) == 0) return i;
    }
    return -1;
}

static int read_int(const char *value, int min, int max, int fallback) {
    char *end;
    errno = 0;
    long number = strtol(value, &end, 10);
    return errno || end == value || *end || number < min || number > max ? fallback : (int)number;
}

static bool read_bool(const char *value, bool fallback) {
    if (SDL_strcasecmp(value, "true") == 0 || strcmp(value, "1") == 0) return true;
    if (SDL_strcasecmp(value, "false") == 0 || strcmp(value, "0") == 0) return false;
    return fallback;
}

bool desktop_key_reserved(SDL_Scancode key) {
    return key == SDL_SCANCODE_ESCAPE || (key >= SDL_SCANCODE_F1 && key <= SDL_SCANCODE_F12);
}

static SDL_GamepadAxis read_axis(const char *value, SDL_GamepadAxis fallback) {
    if (SDL_strcasecmp(value, "none") == 0) return SDL_GAMEPAD_AXIS_INVALID;
    SDL_GamepadAxis axis = SDL_GetGamepadAxisFromString(value);
    return axis >= SDL_GAMEPAD_AXIS_LEFTX && axis <= SDL_GAMEPAD_AXIS_RIGHTY ? axis : fallback;
}

static void read_setting(DesktopConfig *config, const char *name, const char *value) {
    if (strcmp(name, "layout") == 0) {
        int index = name_index(value, layout_names, LAYOUT_COUNT);
        if (index >= 0) config->layout = (ScreenLayout)index;
    } else if (strcmp(name, "scale") == 0) {
        int index = name_index(value, scale_names, SCALE_COUNT);
        if (index >= 0) config->scale = (ScreenScale)index;
    } else if (strcmp(name, "volume") == 0) {
        config->volume = read_int(value, 0, 100, config->volume);
    } else if (strcmp(name, "width") == 0) {
        config->width = read_int(value, 128, 16384, config->width);
    } else if (strcmp(name, "height") == 0) {
        config->height = read_int(value, 96, 16384, config->height);
    } else if (strcmp(name, "fullscreen") == 0) {
        config->fullscreen = read_bool(value, config->fullscreen);
    } else if (strcmp(name, "mute") == 0) {
        config->mute = read_bool(value, config->mute);
    } else if (strcmp(name, "present_60") == 0) {
        config->present_60 = read_bool(value, config->present_60);
    } else if (strcmp(name, "skip_intro") == 0) {
        config->skip_intro = read_bool(value, config->skip_intro);
    } else if (strcmp(name, "debug_crashes") == 0) {
        config->debug_crashes = read_bool(value, config->debug_crashes);
    } else if (strcmp(name, "resolution_scale") == 0) {
        config->resolution_scale = read_int(value, 1, DS_MAX_RENDER_SCALE, config->resolution_scale);
    } else if (strcmp(name, "widescreen") == 0) {
        config->widescreen = read_bool(value, config->widescreen);
    } else if (strcmp(name, "gpu_3d") == 0) {
        config->gpu_3d = read_bool(value, config->gpu_3d);
    } else if (strcmp(name, "video_stats") == 0) {
        config->video_stats = read_bool(value, config->video_stats);
    } else if (strcmp(name, "texture_keys") == 0) {
        config->texture_keys = read_bool(value, config->texture_keys);
    } else if (strcmp(name, "deadzone") == 0) {
        config->deadzone = read_int(value, 0, 32767, config->deadzone);
    } else if (strcmp(name, "stick_x") == 0) {
        config->axis_x = read_axis(value, config->axis_x);
    } else if (strcmp(name, "stick_y") == 0) {
        config->axis_y = read_axis(value, config->axis_y);
    } else if (strcmp(name, "stick_mode") == 0) {
        if (SDL_strcasecmp(value, "analog") == 0) config->analog_stick = true;
        if (SDL_strcasecmp(value, "dpad") == 0) config->analog_stick = false;
    } else if (strncmp(name, "key_", 4) == 0) {
        int index = name_index(name + 4, button_names, DESKTOP_BUTTON_COUNT);
        if (index < 0) return;
        SDL_Scancode key = SDL_GetScancodeFromName(value);
        if (SDL_strcasecmp(value, "none") == 0) config->keys[index] = SDL_SCANCODE_UNKNOWN;
        else if (key != SDL_SCANCODE_UNKNOWN && !desktop_key_reserved(key)) config->keys[index] = key;
    } else if (strncmp(name, "pad_", 4) == 0) {
        int index = name_index(name + 4, button_names, DESKTOP_BUTTON_COUNT);
        if (index < 0) return;
        SDL_GamepadButton button = SDL_GetGamepadButtonFromString(value);
        if (button != SDL_GAMEPAD_BUTTON_INVALID || SDL_strcasecmp(value, "none") == 0) {
            config->buttons[index] = button;
        }
    }
}

static char *trim(char *value) {
    while (*value == ' ' || *value == '\t') value++;
    char *end = value + strlen(value);
    while (end > value && (end[-1] == ' ' || end[-1] == '\t')) *--end = '\0';
    return value;
}

void desktop_config_load(DesktopConfig *config, const char *path) {
    if (!path) return;
    char *data = SDL_LoadFile(path, NULL);
    if (!data) return;
    char *state = NULL;
    for (char *line = SDL_strtok_r(data, "\r\n", &state); line;
         line = SDL_strtok_r(NULL, "\r\n", &state)) {
        while (*line == ' ' || *line == '\t') line++;
        if (*line == '#' || *line == ';') continue;
        char *value = strchr(line, '=');
        if (!value) continue;
        *value++ = '\0';
        const char *name = trim(line);
        bool rom = strcmp(name, "rom") == 0;
        if (rom || strcmp(name, "texture_pack") == 0) {
            char **field = rom ? &config->rom_path : &config->texture_pack;
            char *path_value = *value ? SDL_strdup(value) : NULL;
            if (*value && !path_value) continue;
            SDL_free(*field);
            *field = path_value;
        } else {
            read_setting(config, name, trim(value));
        }
    }
    SDL_free(data);
}

static const char *binding_name(const char *name) {
    return name && *name ? name : "none";
}

bool desktop_config_save(const DesktopConfig *config, const char *path) {
    if (!path || (config->rom_path && strpbrk(config->rom_path, "\r\n")) ||
        (config->texture_pack && strpbrk(config->texture_pack, "\r\n"))) return false;
    SDL_IOStream *out = SDL_IOFromDynamicMem();
    if (!out) return false;
    bool ok = SDL_IOprintf(out,
        "# LSW2 Native preferences\n"
        "# Edit bindings with the app closed. Use 'none' to disable a binding.\n"
        "rom=%s\nlayout=%s\nscale=%s\nwidth=%d\nheight=%d\nfullscreen=%s\n"
        "volume=%d\nmute=%s\ndeadzone=%d\nstick_x=%s\nstick_y=%s\nstick_mode=%s\n"
        "present_60=%d\nwidescreen=%d\ngpu_3d=%d\nvideo_stats=%d\nresolution_scale=%d\n"
        "texture_pack=%s\ntexture_keys=%d\nskip_intro=%d\ndebug_crashes=%d\n",
        config->rom_path ? config->rom_path : "", layout_names[config->layout],
        scale_names[config->scale], config->width, config->height,
        config->fullscreen ? "true" : "false", config->volume, config->mute ? "true" : "false",
        config->deadzone, binding_name(SDL_GetGamepadStringForAxis(config->axis_x)),
        binding_name(SDL_GetGamepadStringForAxis(config->axis_y)),
        config->analog_stick ? "analog" : "dpad", config->present_60,
        config->widescreen, config->gpu_3d, config->video_stats, config->resolution_scale,
        config->texture_pack ? config->texture_pack : "", config->texture_keys,
        config->skip_intro, config->debug_crashes) != 0;
    for (int i = 0; ok && i < DESKTOP_BUTTON_COUNT; i++) {
        ok = SDL_IOprintf(out, "key_%s=%s\npad_%s=%s\n", button_names[i],
                          binding_name(SDL_GetScancodeName(config->keys[i])), button_names[i],
                          binding_name(SDL_GetGamepadStringForButton(config->buttons[i]))) != 0;
    }
    if (ok) {
        void *data = SDL_GetPointerProperty(SDL_GetIOProperties(out),
                                           SDL_PROP_IOSTREAM_DYNAMIC_MEMORY_POINTER, NULL);
        Sint64 length = SDL_TellIO(out);
        ok = data && length > 0 && ds_host_write_atomic(path, data, (size_t)length);
    }
    SDL_CloseIO(out);
    return ok;
}

void desktop_controls(const DesktopConfig *config, const bool *keys, int key_count,
                      SDL_Gamepad *gamepad, PlatformInput *input) {
    input->analog_move = false;
    input->analog_angle = 0;
    for (int i = 0; i < DESKTOP_BUTTON_COUNT; i++) {
        SDL_Scancode key = config->keys[i];
        SDL_GamepadButton button = config->buttons[i];
        if ((keys && key > SDL_SCANCODE_UNKNOWN && (int)key < key_count && keys[key]) ||
            (gamepad && button != SDL_GAMEPAD_BUTTON_INVALID && SDL_GetGamepadButton(gamepad, button))) {
            input->buttons |= (u16)(1u << i);
        }
    }
    if (gamepad && config->deadzone < 32767) {
        int x = config->axis_x == SDL_GAMEPAD_AXIS_INVALID ? 0 : SDL_GetGamepadAxis(gamepad, config->axis_x);
        int y = config->axis_y == SDL_GAMEPAD_AXIS_INVALID ? 0 : SDL_GetGamepadAxis(gamepad, config->axis_y);
        if (!config->analog_stick) {
            if (x > config->deadzone) input->buttons |= BUTTON_RIGHT;
            if (x < -config->deadzone) input->buttons |= BUTTON_LEFT;
            if (y > config->deadzone) input->buttons |= BUTTON_DOWN;
            if (y < -config->deadzone) input->buttons |= BUTTON_UP;
        } else if (!(input->buttons & BUTTON_DIRECTIONS) &&
                   (s64)x * x + (s64)y * y > (s64)config->deadzone * config->deadzone) {
            /* 0 points down and 0x4000 points right in the game's direction field. */
            const double turns_per_radian = 10430.3783504704527;
            static const u16 menu_direction[] = {
                BUTTON_DOWN, BUTTON_DOWN | BUTTON_RIGHT, BUTTON_RIGHT, BUTTON_UP | BUTTON_RIGHT,
                BUTTON_UP, BUTTON_UP | BUTTON_LEFT, BUTTON_LEFT, BUTTON_DOWN | BUTTON_LEFT
            };
            input->analog_move = true;
            input->analog_angle = (u16)(s32)SDL_lround(SDL_atan2(x, y) * turns_per_radian);
            input->buttons |= menu_direction[((input->analog_angle + 0x1000u) >> 13) & 7];
        }
    }
}
