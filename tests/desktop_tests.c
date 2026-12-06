#include "desktop.h"
#include "ds_host_file.h"

#include <math.h>
#include <stdio.h>
#include <string.h>

#define CHECK(cond) do { \
    if (!(cond)) { \
        fprintf(stderr, "%s:%d: %s failed\n", __FILE__, __LINE__, #cond); \
        return false; \
    } \
} while (0)

static bool config_test(void) {
    const char *input_path = "m6-desktop-tests/edit.ini", *output = "m6-desktop-tests/roundtrip.ini";
    const char profile[] =
        "; Preferences\r\n"
        "rom=/Games/USA = AL7E.nds\r\n"
        "layout=side-by-side\r\nscale=linear\r\n"
        "width=700\r\nheight=520\r\nfullscreen=true\r\n"
        "volume=35\r\nvolume=999\r\nmute=1\r\n"
        "deadzone=12000\r\nstick_x=rightx\r\nstick_y=none\r\nstick_mode=analog\r\n"
        "key_a = K\r\nkey_b=none\r\nkey_select=F5\r\n"
        "pad_x=leftstick\r\npad_y=none\r\n"
        "present_60=1\r\nwidescreen=true\r\ngpu_3d=1\r\nskip_intro=true\r\ndebug_crashes=1\r\n"
        "resolution_scale=3\r\nresolution_scale=9\r\ntexture_pack=Packs/Original = RGBA\r\n";
    CHECK(ds_host_write_atomic(input_path, profile, sizeof profile - 1));
    DesktopConfig config, reloaded;
    desktop_config_defaults(&config);
    CHECK(!config.present_60 && !config.widescreen && !config.gpu_3d && !config.skip_intro && !config.debug_crashes);
    CHECK(!config.texture_pack && config.resolution_scale == 1 && !config.analog_stick);
    desktop_config_load(&config, input_path);
    CHECK(config.rom_path && strcmp(config.rom_path, "/Games/USA = AL7E.nds") == 0);
    CHECK(config.layout == LAYOUT_SIDE_BY_SIDE && config.scale == SCALE_LINEAR);
    CHECK(config.width == 700 && config.height == 520 && config.fullscreen);
    CHECK(config.volume == 35 && config.mute && config.deadzone == 12000);
    CHECK(config.axis_x == SDL_GAMEPAD_AXIS_RIGHTX && config.axis_y == SDL_GAMEPAD_AXIS_INVALID);
    CHECK(config.keys[0] == SDL_SCANCODE_K && config.keys[1] == SDL_SCANCODE_UNKNOWN);
    CHECK(config.keys[2] == SDL_SCANCODE_RSHIFT);
    CHECK(desktop_key_reserved(SDL_SCANCODE_ESCAPE) && desktop_key_reserved(SDL_SCANCODE_F1) &&
          desktop_key_reserved(SDL_SCANCODE_F12) && !desktop_key_reserved(SDL_SCANCODE_W) &&
          !desktop_key_reserved(SDL_SCANCODE_SPACE));
    CHECK(config.buttons[10] == SDL_GAMEPAD_BUTTON_LEFT_STICK);
    CHECK(config.buttons[11] == SDL_GAMEPAD_BUTTON_INVALID);
    bool keyboard[SDL_SCANCODE_COUNT] = {0};
    keyboard[SDL_SCANCODE_X] = keyboard[SDL_SCANCODE_Z] = keyboard[SDL_SCANCODE_F5] = true;
    PlatformInput input = {0};
    desktop_controls(&config, keyboard, SDL_SCANCODE_COUNT, NULL, &input);
    CHECK(input.buttons == 0 && !input.analog_move);
    keyboard[SDL_SCANCODE_K] = keyboard[SDL_SCANCODE_RSHIFT] = true;
    desktop_controls(&config, keyboard, SDL_SCANCODE_COUNT, NULL, &input);
    CHECK(input.buttons == (BUTTON_A | BUTTON_SELECT));
    CHECK(desktop_config_save(&config, output));
    desktop_config_defaults(&reloaded);
    desktop_config_load(&reloaded, output);
    CHECK(reloaded.rom_path && strcmp(config.rom_path, reloaded.rom_path) == 0);
    CHECK(memcmp(config.keys, reloaded.keys, sizeof config.keys) == 0);
    CHECK(memcmp(config.buttons, reloaded.buttons, sizeof config.buttons) == 0);
    CHECK(config.layout == reloaded.layout && config.scale == reloaded.scale);
    CHECK(config.width == reloaded.width && config.height == reloaded.height);
    CHECK(config.volume == reloaded.volume && config.mute == reloaded.mute);
    CHECK(config.fullscreen == reloaded.fullscreen && config.deadzone == reloaded.deadzone);
    CHECK(config.axis_x == reloaded.axis_x && config.axis_y == reloaded.axis_y);
    CHECK(config.present_60 && config.widescreen && config.gpu_3d && config.resolution_scale == 3);
    CHECK(reloaded.present_60 && reloaded.widescreen && reloaded.gpu_3d && reloaded.resolution_scale == 3);
    CHECK(reloaded.texture_pack && strcmp(reloaded.texture_pack, "Packs/Original = RGBA") == 0);
    CHECK(config.analog_stick && reloaded.analog_stick);
    CHECK(config.skip_intro && reloaded.skip_intro);
    CHECK(config.debug_crashes && reloaded.debug_crashes);
    SDL_free(config.texture_pack);
    SDL_free(reloaded.texture_pack);
    SDL_free(config.rom_path);
    SDL_free(reloaded.rom_path);
    CHECK(remove(input_path) == 0 && remove(output) == 0);
    return true;
}

static bool gamepad_test(void) {
    CHECK(SDL_Init(SDL_INIT_GAMEPAD));
    SDL_VirtualJoystickDesc desc;
    SDL_INIT_INTERFACE(&desc);
    desc.type = SDL_JOYSTICK_TYPE_GAMEPAD;
    desc.naxes = SDL_GAMEPAD_AXIS_COUNT;
    desc.nbuttons = SDL_GAMEPAD_BUTTON_COUNT;
    SDL_JoystickID id = SDL_AttachVirtualJoystick(&desc);
    CHECK(id);
    SDL_Gamepad *pad = SDL_OpenGamepad(id);
    CHECK(pad);
    SDL_Joystick *stick = SDL_GetGamepadJoystick(pad);
    CHECK(stick);
    DesktopConfig config;
    desktop_config_defaults(&config);
    config.buttons[0] = SDL_GAMEPAD_BUTTON_LEFT_STICK;
    config.axis_x = SDL_GAMEPAD_AXIS_RIGHTX;
    config.axis_y = SDL_GAMEPAD_AXIS_INVALID;
    config.deadzone = 12000;
    CHECK(SDL_SetJoystickVirtualButton(stick, SDL_GAMEPAD_BUTTON_LEFT_STICK, true));
    CHECK(SDL_SetJoystickVirtualAxis(stick, SDL_GAMEPAD_AXIS_LEFTY, -32768));
    CHECK(SDL_SetJoystickVirtualAxis(stick, SDL_GAMEPAD_AXIS_RIGHTX, 12000));
    SDL_UpdateJoysticks();
    PlatformInput input = {0};
    desktop_controls(&config, NULL, 0, pad, &input);
    CHECK(input.buttons == BUTTON_A && !input.analog_move);
    CHECK(SDL_SetJoystickVirtualAxis(stick, SDL_GAMEPAD_AXIS_RIGHTX, -12001));
    SDL_UpdateJoysticks();
    input = (PlatformInput){0};
    desktop_controls(&config, NULL, 0, pad, &input);
    CHECK(input.buttons == (BUTTON_A | BUTTON_LEFT) && !input.analog_move);

    config.analog_stick = true;
    config.axis_y = SDL_GAMEPAD_AXIS_RIGHTY;
    CHECK(SDL_SetJoystickVirtualAxis(stick, SDL_GAMEPAD_AXIS_RIGHTX, -22000));
    CHECK(SDL_SetJoystickVirtualAxis(stick, SDL_GAMEPAD_AXIS_RIGHTY, -13000));
    SDL_UpdateJoysticks();
    input = (PlatformInput){0};
    desktop_controls(&config, NULL, 0, pad, &input);
    CHECK(input.analog_move && input.analog_angle > 0xa000 && input.analog_angle < 0xb000);
    CHECK(input.buttons == (BUTTON_A | BUTTON_UP | BUTTON_LEFT));
    bool keyboard[SDL_SCANCODE_COUNT] = {[SDL_SCANCODE_RIGHT] = true};
    input = (PlatformInput){0};
    desktop_controls(&config, keyboard, SDL_SCANCODE_COUNT, pad, &input);
    CHECK(!input.analog_move && input.buttons == (BUTTON_A | BUTTON_RIGHT));

    CHECK(SDL_SetJoystickVirtualAxis(stick, SDL_GAMEPAD_AXIS_RIGHTX, 9000));
    CHECK(SDL_SetJoystickVirtualAxis(stick, SDL_GAMEPAD_AXIS_RIGHTY, 9000));
    SDL_UpdateJoysticks();
    input = (PlatformInput){0};
    desktop_controls(&config, NULL, 0, pad, &input);
    CHECK(input.analog_move && input.analog_angle == 0x2000);
    CHECK(SDL_SetJoystickVirtualAxis(stick, SDL_GAMEPAD_AXIS_RIGHTX, 8000));
    CHECK(SDL_SetJoystickVirtualAxis(stick, SDL_GAMEPAD_AXIS_RIGHTY, 8000));
    SDL_UpdateJoysticks();
    input = (PlatformInput){0};
    desktop_controls(&config, NULL, 0, pad, &input);
    CHECK(!input.analog_move && input.buttons == BUTTON_A);
    CHECK(SDL_DetachVirtualJoystick(id));
    SDL_CloseGamepad(pad);
    SDL_Quit();
    return true;
}

static bool touch_test(void) {
    for (int mode = 0; mode < LAYOUT_COUNT; mode++) {
        for (int scale = 0; scale < SCALE_COUNT; scale++) {
            ScreenRects screens = desktop_screen_rects((ScreenLayout)mode, (ScreenScale)scale, 1490, 902, false);
            PlatformInput input = {0};
            SDL_FRect box = screens.bottom;
            CHECK(!desktop_touch(&screens, 0, 0, &input));
            if (mode == LAYOUT_TOP_ONLY) {
                CHECK(!desktop_touch(&screens, 745, 451, &input));
                continue;
            }
            CHECK(desktop_touch(&screens, box.x, box.y, &input));
            CHECK(input.touch_x == 0 && input.touch_y == 0);
            CHECK(desktop_touch(&screens, box.x + box.w - 0.01f, box.y + box.h - 0.01f, &input));
            CHECK(input.touch_x == 255 && input.touch_y == 191);
            CHECK(!desktop_touch(&screens, box.x + box.w, box.y, &input));
            CHECK(!desktop_touch(&screens, box.x, box.y + box.h, &input));
            CHECK(!desktop_touch(&screens, box.x - 0.01f, box.y, &input));
            if (mode != LAYOUT_BOTTOM_ONLY) {
                CHECK(!desktop_touch(&screens, screens.top.x, screens.top.y, &input));
                if (mode == LAYOUT_STACKED) CHECK(box.y == screens.top.y + screens.top.h);
                if (mode == LAYOUT_SIDE_BY_SIDE) CHECK(box.x == screens.top.x + screens.top.w);
            }
        }
    }
    ScreenRects small = desktop_screen_rects(LAYOUT_BOTTOM_ONLY, SCALE_INTEGER, 128, 96, false);
    CHECK(small.bottom.w == 128 && small.bottom.h == 96);
    ScreenRects minimized = desktop_screen_rects(LAYOUT_BOTTOM_ONLY, SCALE_NEAREST, 0, 0, false);
    PlatformInput input = {0};
    CHECK(!desktop_touch(&minimized, 0, 0, &input));
    return true;
}

static bool widescreen_test(void) {
    const int sizes[][2] = {{128, 96}, {749, 903}, {1490, 902}, {3840, 2160}};
    for (size_t i = 0; i < SDL_arraysize(sizes); i++) {
        for (int layout = 0; layout < LAYOUT_COUNT; layout++) {
            for (int scale = 0; scale < SCALE_COUNT; scale++) {
                ScreenRects rects = desktop_screen_rects((ScreenLayout)layout, (ScreenScale)scale,
                                                          sizes[i][0], sizes[i][1], true);
                SDL_FRect top = rects.top, bottom = rects.bottom;
                PlatformInput input = {0};
                if (layout != LAYOUT_BOTTOM_ONLY) {
                    CHECK(fabsf(top.w / top.h - (float)DS_WIDE_WIDTH / DS_SCREEN_HEIGHT) < 0.001f);
                    CHECK(top.x >= -0.001f && top.x + top.w <= sizes[i][0] + 0.001f);
                    CHECK(!desktop_touch(&rects, top.x + top.w / 2, top.y + top.h / 2, &input));
                }
                if (layout == LAYOUT_TOP_ONLY) {
                    CHECK(bottom.w == 0 && bottom.h == 0);
                    continue;
                }
                CHECK(fabsf(bottom.w / bottom.h - 4.0f / 3.0f) < 0.001f);
                CHECK(bottom.x >= -0.001f && bottom.x + bottom.w <= sizes[i][0] + 0.001f);
                CHECK(desktop_touch(&rects, bottom.x, bottom.y, &input));
                CHECK(input.touch_x == 0 && input.touch_y == 0);
                CHECK(desktop_touch(&rects, bottom.x + bottom.w * 0.501f,
                                    bottom.y + bottom.h * 0.501f, &input));
                CHECK(input.touch_x == 128 && input.touch_y == 96);
                CHECK(desktop_touch(&rects, bottom.x + bottom.w - 0.01f,
                                    bottom.y + bottom.h - 0.01f, &input));
                CHECK(input.touch_x == 255 && input.touch_y == 191);
                CHECK(!desktop_touch(&rects, bottom.x + bottom.w, bottom.y, &input));
                CHECK(!desktop_touch(&rects, bottom.x, bottom.y + bottom.h, &input));
            }
        }
    }
    return true;
}

int main(void) {
    return config_test() && gamepad_test() && touch_test() && widescreen_test() ? 0 : 1;
}
