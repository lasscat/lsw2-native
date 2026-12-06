#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include <stdio.h>

#include "platform.h"
#include "ds_rom.h"

const char platform_options[] = "[--mute]";
static SDL_Window *window;
static SDL_Renderer *renderer;
static SDL_Texture *screens;
static SDL_AudioStream *audio;
static SDL_Gamepad *gamepad;
static u64 next_frame_ns, time_remainder;

static void open_gamepad(void) {
    int count = 0;
    SDL_JoystickID *ids = SDL_GetGamepads(&count);
    if (count > 0) gamepad = SDL_OpenGamepad(ids[0]);
    SDL_free(ids);
}

bool platform_init(const PlatformConfig *config) {
    if (config->keys || config->dump_dir || config->parity_dir ||
        config->warp_slot >= 0 || config->state_log) {
        fprintf(stderr, "lsw2-native: --keys, --dump, --parity, --warp and --state-log require lsw2-native-headless\n");
        return false;
    }
    if (!SDL_Init(SDL_INIT_VIDEO | SDL_INIT_GAMEPAD) ||
        !SDL_CreateWindowAndRenderer("LSW2 Native", DS_SCREEN_WIDTH * 2,
                                     DS_SCREEN_HEIGHT * 4, SDL_WINDOW_RESIZABLE,
                                     &window, &renderer) ||
        !SDL_SetRenderLogicalPresentation(renderer, DS_SCREEN_WIDTH, DS_SCREEN_HEIGHT * 2,
                                          SDL_LOGICAL_PRESENTATION_LETTERBOX)) {
        fprintf(stderr, "lsw2-native: SDL video initialization failed: %s\n", SDL_GetError());
        return false;
    }
    screens = SDL_CreateTexture(renderer, SDL_PIXELFORMAT_RGBA32, SDL_TEXTUREACCESS_STREAMING,
                                DS_SCREEN_WIDTH, DS_SCREEN_HEIGHT * 2);
    if (!screens || !SDL_SetTextureScaleMode(screens, SDL_SCALEMODE_NEAREST)) {
        fprintf(stderr, "lsw2-native: SDL texture initialization failed: %s\n", SDL_GetError());
        return false;
    }
    if (!config->mute) {
        SDL_AudioSpec spec = {SDL_AUDIO_S16, 2, DS_AUDIO_RATE};
        if (SDL_InitSubSystem(SDL_INIT_AUDIO)) {
            audio = SDL_OpenAudioDeviceStream(SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK, &spec, NULL, NULL);
        }
        if (!audio) fprintf(stderr, "lsw2-native: SDL audio unavailable: %s\n", SDL_GetError());
    }
    if (!config->save_dir) {
        char *pref = SDL_GetPrefPath(NULL, "lsw2-native");
        if (pref) ds_card_set_save_dir(pref);
        SDL_free(pref);
    }
    open_gamepad();
    return true;
}

bool platform_poll(u32 frame, PlatformInput *input) {
    static const struct { SDL_Scancode key; u16 button; } keymap[] = {
        {SDL_SCANCODE_X, BUTTON_A}, {SDL_SCANCODE_Z, BUTTON_B},
        {SDL_SCANCODE_RSHIFT, BUTTON_SELECT}, {SDL_SCANCODE_RETURN, BUTTON_START},
        {SDL_SCANCODE_RIGHT, BUTTON_RIGHT}, {SDL_SCANCODE_LEFT, BUTTON_LEFT},
        {SDL_SCANCODE_UP, BUTTON_UP}, {SDL_SCANCODE_DOWN, BUTTON_DOWN},
        {SDL_SCANCODE_W, BUTTON_R}, {SDL_SCANCODE_Q, BUTTON_L},
        {SDL_SCANCODE_S, BUTTON_X}, {SDL_SCANCODE_A, BUTTON_Y}
    };
    static const struct { SDL_GamepadButton key; u16 button; } padmap[] = {
        {SDL_GAMEPAD_BUTTON_EAST, BUTTON_A}, {SDL_GAMEPAD_BUTTON_SOUTH, BUTTON_B},
        {SDL_GAMEPAD_BUTTON_BACK, BUTTON_SELECT}, {SDL_GAMEPAD_BUTTON_START, BUTTON_START},
        {SDL_GAMEPAD_BUTTON_DPAD_RIGHT, BUTTON_RIGHT}, {SDL_GAMEPAD_BUTTON_DPAD_LEFT, BUTTON_LEFT},
        {SDL_GAMEPAD_BUTTON_DPAD_UP, BUTTON_UP}, {SDL_GAMEPAD_BUTTON_DPAD_DOWN, BUTTON_DOWN},
        {SDL_GAMEPAD_BUTTON_RIGHT_SHOULDER, BUTTON_R}, {SDL_GAMEPAD_BUTTON_LEFT_SHOULDER, BUTTON_L},
        {SDL_GAMEPAD_BUTTON_NORTH, BUTTON_X}, {SDL_GAMEPAD_BUTTON_WEST, BUTTON_Y}
    };
    SDL_Event event;
    while (SDL_PollEvent(&event)) {
        if (event.type == SDL_EVENT_QUIT || event.type == SDL_EVENT_WINDOW_CLOSE_REQUESTED ||
            (event.type == SDL_EVENT_KEY_DOWN && event.key.scancode == SDL_SCANCODE_ESCAPE)) {
            return false;
        }
        if (event.type == SDL_EVENT_GAMEPAD_REMOVED && gamepad &&
            event.gdevice.which == SDL_GetGamepadID(gamepad)) {
            SDL_CloseGamepad(gamepad);
            gamepad = NULL;
            open_gamepad();
        }
        if (event.type == SDL_EVENT_GAMEPAD_ADDED && !gamepad) open_gamepad();
    }
    const bool *keys = SDL_GetKeyboardState(NULL);
    for (size_t i = 0; i < sizeof keymap / sizeof keymap[0]; i++) {
        if (keys[keymap[i].key]) input->buttons |= keymap[i].button;
    }
    if (gamepad) {
        for (size_t i = 0; i < sizeof padmap / sizeof padmap[0]; i++) {
            if (SDL_GetGamepadButton(gamepad, padmap[i].key)) input->buttons |= padmap[i].button;
        }
        int x = SDL_GetGamepadAxis(gamepad, SDL_GAMEPAD_AXIS_LEFTX);
        int y = SDL_GetGamepadAxis(gamepad, SDL_GAMEPAD_AXIS_LEFTY);
        if (x > 16000) input->buttons |= BUTTON_RIGHT;
        if (x < -16000) input->buttons |= BUTTON_LEFT;
        if (y > 16000) input->buttons |= BUTTON_DOWN;
        if (y < -16000) input->buttons |= BUTTON_UP;
    }
    float x, y;
    if ((SDL_GetMouseState(&x, &y) & SDL_BUTTON_LMASK) &&
        SDL_RenderCoordinatesFromWindow(renderer, x, y, &x, &y) &&
        x >= 0 && x < DS_SCREEN_WIDTH && y >= DS_SCREEN_HEIGHT && y < DS_SCREEN_HEIGHT * 2) {
        input->touch_down = true;
        input->touch_x = (u16)x;
        input->touch_y = (u16)(y - DS_SCREEN_HEIGHT);
    }
    (void)frame;
    return true;
}

bool platform_wants_frame(void) {
    return true;
}

void platform_present(u32 frame, const u32 *top, const u32 *bottom) {
    const SDL_Rect top_rect = {0, 0, DS_SCREEN_WIDTH, DS_SCREEN_HEIGHT};
    const SDL_Rect bottom_rect = {0, DS_SCREEN_HEIGHT, DS_SCREEN_WIDTH, DS_SCREEN_HEIGHT};
    int pitch = DS_SCREEN_WIDTH * (int)sizeof(u32);
    if (!SDL_UpdateTexture(screens, &top_rect, top, pitch) ||
        !SDL_UpdateTexture(screens, &bottom_rect, bottom, pitch) ||
        !SDL_RenderClear(renderer) ||
        !SDL_RenderTexture(renderer, screens, NULL, NULL) ||
        !SDL_RenderPresent(renderer)) {
        fprintf(stderr, "lsw2-native: SDL present failed: %s\n", SDL_GetError());
        ds_platform_stop(1);
    }
    /* The audio stream drains independently. Pace the guest at the DS video rate. */
    u64 now = SDL_GetTicksNS();
    if (next_frame_ns > now) {
        SDL_DelayPrecise(next_frame_ns - now);
    } else if (frame == 0 || now - next_frame_ns > 17000000u) {
        next_frame_ns = now;
    }
    time_remainder += 560190ull * 1000000000ull;
    next_frame_ns += time_remainder / DS_ARM_CLOCK;
    time_remainder %= DS_ARM_CLOCK;
}

void platform_audio_queue(const s16 *samples, u32 frames) {
    if (!audio) return;
    const int bytes_per_frame = 2 * (int)sizeof(s16);
    int queued = SDL_GetAudioStreamQueued(audio);
    if (queued > DS_AUDIO_RATE / 10 * bytes_per_frame) SDL_ClearAudioStream(audio);
    if (!SDL_PutAudioStreamData(audio, samples, (int)frames * bytes_per_frame)) {
        fprintf(stderr, "lsw2-native: SDL audio stopped: %s\n", SDL_GetError());
        SDL_DestroyAudioStream(audio);
        audio = NULL;
        return;
    }
    if (SDL_AudioStreamDevicePaused(audio) &&
        SDL_GetAudioStreamQueued(audio) >= DS_AUDIO_RATE / 30 * bytes_per_frame) {
        SDL_ResumeAudioStreamDevice(audio);
    }
}

void platform_shutdown(void) {
    if (gamepad) SDL_CloseGamepad(gamepad);
    if (audio) SDL_DestroyAudioStream(audio);
    if (screens) SDL_DestroyTexture(screens);
    if (renderer) SDL_DestroyRenderer(renderer);
    if (window) SDL_DestroyWindow(window);
    SDL_Quit();
}
