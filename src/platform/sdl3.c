#include "desktop.h"
#include "crash_log.h"
#include "ds_debug.h"
#include "ds_host_file.h"
#include "ds_mem.h"
#include "ds_os.h"
#include "ds_parity.h"
#include "ds_rom.h"
#include "ds_symbols.h"
#include "texture_pack.h"
#ifdef __APPLE__
#include "debug_window.h"
#include "settings_window.h"
#endif
#ifdef LSW2_METAL_GX
#include "gx_metal.h"
#endif

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

const char platform_options[] = "[--mute] [--configdir DIR]";
static DesktopConfig settings;
static char *pref_dir, *config_path;
static const char *save_override, *pref_override;
static bool force_mute, config_dirty, quitting, paused, switching, restarted;
static u64 poll_count;
static SDL_Window *window;
static SDL_Renderer *renderer;
static SDL_Texture *screens[2];
static int frame_scale = 1, pending_scale;
static bool frame_wide, toggle_wide;
static bool have_frame, redraw;
static bool fast_forward_intro;
static int debug_game_speed = 1;       /* 1, 2, 4, or 0 (Max) */
static bool debug_auto_ff_cutscenes;
static bool turbo_held;
static bool freecam_dragging;
static int current_speed_mode = 1;
static int applied_speed_mode = 1;
static u32 ff_vblank_counter;
static u64 last_debug_panel_refresh_ns;
static char last_window_title[160];
static SDL_Gamepad *gamepad;
static bool finger_down;
static SDL_FingerID finger;
static SDL_TouchID touch;
static float touch_x, touch_y;
static u64 next_frame_ns, time_remainder;
static u64 next_present_ns, present_remainder;
static const u64 second_ns = 1000000000ull;
static u64 uploaded_frames, displayed_frame, repeat_presents, presents, guest_updates;
static u64 first_present_ns, last_present_ns, min_interval_ns, max_interval_ns;
static u64 first_update_ns, last_update_ns, first_vblank_ns, last_vblank_ns;
static u64 paced_intervals;
static u64 audio_frames;
static bool vsync;
static SDL_AudioStream *audio;
static bool audio_started;
static unsigned audio_underruns;
static float audio_ratio = 1.0f, audio_gain;

/* The dialog callback can run on an SDL worker. Only the main thread owns
 * the application, its window, and ROM state. */
static SDL_SpinLock dialog_lock;
static bool dialog_pending, dialog_done, dialog_shutdown, dialog_error;
static char *dialog_path;

static void SDLCALL dialog_callback(void *userdata, const char *const *files, int filter) {
    (void)userdata;
    (void)filter;
    char *path = files && files[0] ? SDL_strdup(files[0]) : NULL;
    SDL_LockSpinlock(&dialog_lock);
    bool discard = dialog_shutdown;
    if (!discard) {
        dialog_path = path;
        dialog_error = !files || (files[0] && !path);
        dialog_done = true;
    }
    SDL_UnlockSpinlock(&dialog_lock);
    if (discard) SDL_free(path);
}

static void show_picker(void) {
    static const SDL_DialogFileFilter filters[] = {{"Nintendo DS ROM", "nds"}};
    dialog_pending = true;
    finger_down = false;
    SDL_ShowOpenFileDialog(dialog_callback, NULL, window, filters, 1, settings.rom_path, false);
}

static bool take_dialog_result(char **path, bool *error) {
    SDL_LockSpinlock(&dialog_lock);
    bool ready = dialog_done;
    if (ready) {
        *path = dialog_path;
        *error = dialog_error;
        dialog_path = NULL;
        dialog_done = false;
    }
    SDL_UnlockSpinlock(&dialog_lock);
    if (ready) dialog_pending = false;
    return ready;
}

static void show_error(const char *title, const char *detail) {
    fprintf(stderr, "lsw2-native: %s: %s\n", title, detail);
    char *copy = SDL_strdup(detail);
    SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_ERROR, title, copy ? copy : title, window);
    SDL_free(copy);
}

static void invalid_rom(const char *path) {
    char *detail = NULL;
    SDL_asprintf(&detail, "Could not read a valid USA (AL7E) ROM from:\n%s", path);
    show_error("Invalid ROM", detail ? detail : "Choose the USA (AL7E) Nintendo DS ROM.");
    SDL_free(detail);
}

static bool save_config(void) {
    if (!config_dirty) return true;
    if (config_path && desktop_config_save(&settings, config_path)) {
        config_dirty = false;
        return true;
    }
    fprintf(stderr, "lsw2-native: could not write desktop preferences\n");
    return false;
}

static void remember_rom(const char *path) {
    char *absolute = ds_host_absolute_path(path);
    const char *value = absolute ? absolute : path;
    if (!settings.rom_path || SDL_strcmp(settings.rom_path, value) != 0) {
        char *copy = SDL_strdup(value);
        if (copy) {
            SDL_free(settings.rom_path);
            settings.rom_path = copy;
            config_dirty = true;
        }
    }
    free(absolute);
}

static void open_gamepad(SDL_JoystickID removed) {
    int count = 0;
    SDL_JoystickID *ids = SDL_GetGamepads(&count);
    for (int i = 0; ids && i < count && !gamepad; i++) {
        if (ids[i] != removed) gamepad = SDL_OpenGamepad(ids[i]);
    }
    SDL_free(ids);
}

static void set_vsync(void) {
    SDL_DisplayID display = SDL_GetDisplayForWindow(window);
    const SDL_DisplayMode *mode = display ? SDL_GetCurrentDisplayMode(display) : NULL;
    /* A slower display must not clock the guest. Use the timer in that case. */
    vsync = !settings.present_60 && mode && mode->refresh_rate >= 59.826f &&
            SDL_SetRenderVSync(renderer, 1);
    if (!vsync) SDL_SetRenderVSync(renderer, 0);
    next_frame_ns = 0;
}

static void set_texture_scale(void) {
    SDL_ScaleMode mode = settings.scale == SCALE_LINEAR ? SDL_SCALEMODE_LINEAR : SDL_SCALEMODE_NEAREST;
    SDL_SetTextureScaleMode(screens[0], mode);
    SDL_SetTextureScaleMode(screens[1], mode);
}

static bool resize_framebuffers(int scale, bool wide) {
    SDL_Texture *replacement[2] = {NULL, NULL};
    for (int i = 0; i < 2; i++) {
        int width = (i == 0 && wide) ? DS_WIDE_WIDTH : DS_SCREEN_WIDTH;
        replacement[i] = SDL_CreateTexture(renderer, SDL_PIXELFORMAT_RGBA32, SDL_TEXTUREACCESS_STREAMING,
                                           width * scale, DS_SCREEN_HEIGHT * scale);
        if (!replacement[i]) break;
    }
    if (!replacement[0] || !replacement[1] ||
        ((scale != frame_scale || wide != frame_wide) && !ds_platform_set_render_mode(scale, wide))) {
        if (replacement[0]) SDL_DestroyTexture(replacement[0]);
        if (replacement[1]) SDL_DestroyTexture(replacement[1]);
        return false;
    }
    for (int i = 0; i < 2; i++) {
        if (screens[i]) SDL_DestroyTexture(screens[i]);
        screens[i] = replacement[i];
    }
    frame_scale = scale;
    frame_wide = wide;
    have_frame = false;
    set_texture_scale();
    return true;
}

static ScreenRects get_rects(void) {
    int width = 0, height = 0;
    SDL_GetRenderOutputSize(renderer, &width, &height);
    return desktop_screen_rects(settings.layout, settings.scale, width, height, frame_wide);
}

static bool draw(void) {
    ScreenRects rects = get_rects();
    return SDL_RenderClear(renderer) &&
           (!have_frame || rects.top.w == 0 || SDL_RenderTexture(renderer, screens[0], NULL, &rects.top)) &&
           (!have_frame || rects.bottom.w == 0 || SDL_RenderTexture(renderer, screens[1], NULL, &rects.bottom)) &&
           SDL_RenderPresent(renderer);
}

static void open_audio(void) {
    if (force_mute) return;
    SDL_AudioSpec spec = {SDL_AUDIO_S16, 2, DS_AUDIO_RATE};
    if (SDL_InitSubSystem(SDL_INIT_AUDIO)) {
        audio = SDL_OpenAudioDeviceStream(SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK, &spec, NULL, NULL);
    }
    if (audio) {
        audio_gain = settings.mute ? 0.0f : settings.volume / 100.0f;
    } else {
        fprintf(stderr, "lsw2-native: SDL audio unavailable: %s\n", SDL_GetError());
    }
}

static void set_audio_paused(bool suspend) {
    if (audio && audio_started) {
        if (suspend) {
            SDL_PauseAudioStreamDevice(audio);
        } else {
            audio_gain = 0.0f;
            SDL_ResumeAudioStreamDevice(audio);
        }
    }
    next_frame_ns = 0;
}

static void set_texture_pack(void) {
    char *relative_pack = NULL;
    if (settings.texture_pack && settings.texture_pack[0] != '/' && pref_dir) {
        relative_pack = ds_host_join_path(pref_dir, settings.texture_pack);
    }
    const char *pack = settings.texture_pack && settings.texture_pack[0] == '/' ?
                       settings.texture_pack : relative_pack;
    ds_texture_pack_open(pack, settings.texture_keys);
    free(relative_pack);
}

#ifdef LSW2_METAL_GX
static bool set_metal(bool enabled) {
    if (!enabled) {
        ds_gx_set_backend(NULL);
        gx_metal_shutdown(settings.video_stats);
        return true;
    }
    if (!gx_metal_init("metal")) {
        fprintf(stderr, "lsw2-native: Metal GX unavailable, using software: %s\n", SDL_GetError());
        return false;
    }
    ds_gx_set_backend(gx_metal_render);
    return true;
}
#endif

static char *crashes_dir_path(void) {
    return pref_dir ? ds_host_join_path(pref_dir, "crashes") : NULL;
}

#ifdef __APPLE__
static void open_in_finder(const char *path, bool reveal_file) {
    if (!path || !*path) return;
    const char *args[4];
    int n = 0;
    args[n++] = "/usr/bin/open";
    if (reveal_file) args[n++] = "-R";
    args[n++] = path;
    args[n] = NULL;
    SDL_PropertiesID props = SDL_CreateProperties();
    SDL_Process *proc = NULL;
    if (props &&
        SDL_SetPointerProperty(props, SDL_PROP_PROCESS_CREATE_ARGS_POINTER, args) &&
        SDL_SetBooleanProperty(props, SDL_PROP_PROCESS_CREATE_BACKGROUND_BOOLEAN, true)) {
        proc = SDL_CreateProcessWithProperties(props);
    }
    if (props) SDL_DestroyProperties(props);
    if (proc) SDL_DestroyProcess(proc);
}
#endif

static void check_previous_crash(void) {
    char *dir = crashes_dir_path();
    if (!dir) return;
    char last_path[1024];
    bool had_crash = ds_crash_log_take_last_crash(dir, last_path, sizeof(last_path));
    free(dir);
    if (!had_crash) return;

    char *msg = NULL;
    SDL_asprintf(&msg,
                 "LSW2 Native crashed in the previous session.\n\n"
                 "A crash log was saved to:\n%s",
                 last_path);
#ifdef __APPLE__
    const SDL_MessageBoxButtonData buttons[] = {
        {SDL_MESSAGEBOX_BUTTON_RETURNKEY_DEFAULT | SDL_MESSAGEBOX_BUTTON_ESCAPEKEY_DEFAULT, 0, "Continue"},
        {0, 1, "Reveal in Finder"}
    };
    SDL_MessageBoxData box = {
        .flags = SDL_MESSAGEBOX_WARNING,
        .window = window,
        .title = "Previous Session Crashed",
        .message = msg ? msg : last_path,
        .numbuttons = 2,
        .buttons = buttons
    };
    int chosen = 0;
    if (SDL_ShowMessageBox(&box, &chosen) && chosen == 1) {
        open_in_finder(last_path, true);
    }
#else
    SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_WARNING, "Previous Session Crashed",
                             msg ? msg : last_path, window);
#endif
    SDL_free(msg);
}

static void on_game_update(void);

static void on_state_factory(u32 type, s32 a2, s32 *a3, s32 a4) {
    ds_crash_log_record_state(type, a2, a3 ? *a3 : 0, a4);
}

static void refresh_parity_hooks(void) {
    /* Always hook updates so interactive debug warps execute at a safe frame boundary. */
    ds_parity_set_hooks(on_game_update, NULL);
    ds_parity_set_state_hook(ds_crash_log_active() ? on_state_factory : NULL);
}

static bool is_bound_game_key(SDL_Scancode key) {
    for (int i = 0; i < DESKTOP_BUTTON_COUNT; i++) {
        if (settings.keys[i] == key) return true;
    }
    return false;
}

static void update_window_title(void) {
    if (!window) return;
    char title[160];
    if (paused) {
        snprintf(title, sizeof(title), "LSW2 Native (Paused)");
    } else {
        char tags[128] = "";
        size_t pos = 0u;
        int spd = turbo_held ? 0 : debug_game_speed;
        if (turbo_held) {
            pos += (size_t)snprintf(tags + pos, sizeof(tags) - pos, "%sTurbo", pos ? " | " : "");
        } else if (spd != 1) {
            pos += (size_t)snprintf(tags + pos, sizeof(tags) - pos, "%s%s", pos ? " | " : "",
                                    spd == 0 ? "Max" : spd == 4 ? "4x" : "2x");
        }
        if (debug_auto_ff_cutscenes) {
            pos += (size_t)snprintf(tags + pos, sizeof(tags) - pos, "%sAutoFF", pos ? " | " : "");
        }
        if (ds_debug_freeze_game()) {
            pos += (size_t)snprintf(tags + pos, sizeof(tags) - pos, "%sFrozen", pos ? " | " : "");
        }
        if (ds_debug_freecam_mode() == DS_FREECAM_SOURCE) {
            pos += (size_t)snprintf(tags + pos, sizeof(tags) - pos, "%sDS Freecam", pos ? " | " : "");
        } else if (ds_debug_freecam_mode() == DS_FREECAM_REGULAR) {
            pos += (size_t)snprintf(tags + pos, sizeof(tags) - pos, "%sFreecam", pos ? " | " : "");
        }
        int mspd = ds_debug_move_speed();
        if (mspd > 1) {
            pos += (size_t)snprintf(tags + pos, sizeof(tags) - pos, "%sMove %dx", pos ? " | " : "", mspd);
        }
        if (ds_debug_god_mode()) {
            pos += (size_t)snprintf(tags + pos, sizeof(tags) - pos, "%sGod", pos ? " | " : "");
        }
        if (ds_debug_moon_jump()) {
            pos += (size_t)snprintf(tags + pos, sizeof(tags) - pos, "%sMoonJump", pos ? " | " : "");
        }
        if (ds_debug_noclip()) {
            pos += (size_t)snprintf(tags + pos, sizeof(tags) - pos, "%sNoclip", pos ? " | " : "");
        }
        if (pos > 0u) {
            snprintf(title, sizeof(title), "LSW2 Native [%s]", tags);
        } else {
            snprintf(title, sizeof(title), "LSW2 Native");
        }
    }
    if (strcmp(title, last_window_title) != 0) {
        snprintf(last_window_title, sizeof(last_window_title), "%s", title);
        SDL_SetWindowTitle(window, title);
    }
}

static int compute_effective_speed_mode(void) {
    if (fast_forward_intro || turbo_held) return 0;
    if (debug_auto_ff_cutscenes) {
        DsDebugStatus st;
        ds_debug_read_status(&st);
        if (st.in_level && (st.in_cutscene || st.overlay_state == 0x1Eu)) return 0;
    }
    return debug_game_speed;
}

static void sync_speed_state(int mode) {
    if (mode == applied_speed_mode) return;
    if (applied_speed_mode == 1) {
        if (vsync && renderer) SDL_SetRenderVSync(renderer, 0);
        if (audio && audio_started) {
            SDL_ClearAudioStream(audio);
            SDL_PauseAudioStreamDevice(audio);
            audio_started = false;
            audio_gain = 0.0f;
        }
        ff_vblank_counter = 0u;
    } else if (mode == 1) {
        set_vsync();
        next_frame_ns = 0;
    }
    applied_speed_mode = mode;
}

static void step_game_speed(int dir) {
    static const int steps[] = {1, 2, 4, 0};
    int idx = 0;
    for (int i = 0; i < 4; i++) {
        if (steps[i] == debug_game_speed) {
            idx = i;
            break;
        }
    }
    idx = (idx + 4 + (dir < 0 ? -1 : 1)) % 4;
    debug_game_speed = steps[idx];
    update_window_title();
}

static void set_debug_move_speed_logged(int speed) {
    int prev = ds_debug_move_speed();
    ds_debug_set_move_speed(speed);
    if (ds_debug_move_speed() != prev && ds_crash_log_active()) {
        ds_crash_log_record_debug(poll_count, DS_DEBUG_EV_MOVE_SPEED, ds_debug_move_speed());
    }
    update_window_title();
}

static void step_move_speed(int dir) {
    static const int steps[] = {1, 2, 3, 5};
    int cur = ds_debug_move_speed();
    int idx = 0;
    for (int i = 0; i < 4; i++) {
        if (steps[i] == cur) {
            idx = i;
            break;
        }
    }
    idx = (idx + 4 + (dir < 0 ? -1 : 1)) % 4;
    set_debug_move_speed_logged(steps[idx]);
}

static void set_debug_god_logged(bool on) {
    if (ds_debug_god_mode() == on) return;
    ds_debug_set_god_mode(on);
    if (ds_crash_log_active()) {
        ds_crash_log_record_debug(poll_count, DS_DEBUG_EV_GOD_MODE, on ? 1 : 0);
    }
    update_window_title();
}

static void set_debug_moon_logged(bool on) {
    if (ds_debug_moon_jump() == on) return;
    ds_debug_set_moon_jump(on);
    if (ds_crash_log_active()) {
        ds_crash_log_record_debug(poll_count, DS_DEBUG_EV_MOON_JUMP, on ? 1 : 0);
    }
    update_window_title();
}

static void set_debug_noclip_logged(bool on) {
    if (ds_debug_noclip() == on) return;
    ds_debug_set_noclip(on);
    if (ds_crash_log_active()) {
        ds_crash_log_record_debug(poll_count, DS_DEBUG_EV_NOCLIP, on ? 1 : 0);
    }
    update_window_title();
}

static void set_debug_freeze_logged(bool on) {
    if (ds_debug_freeze_game() == on) return;
    ds_debug_set_freeze_game(on);
    if (ds_crash_log_active()) {
        ds_crash_log_record_debug(poll_count, DS_DEBUG_EV_FREEZE_GAME, on ? 1 : 0);
    }
    update_window_title();
}

static void set_debug_freecam_logged(DsDebugFreecamMode mode) {
    if (ds_debug_freecam_mode() == mode) return;
    ds_debug_set_freecam_mode(mode);
    if (mode != DS_FREECAM_REGULAR) freecam_dragging = false;
    if (ds_crash_log_active()) {
        ds_crash_log_record_debug(poll_count, DS_DEBUG_EV_FREECAM, (int)mode);
    }
    update_window_title();
}

static void step_freecam_mode(int dir) {
    int cur = (int)ds_debug_freecam_mode();
    int next = (cur + 3 + (dir < 0 ? -1 : 1)) % 3;
    set_debug_freecam_logged((DsDebugFreecamMode)next);
}

static bool request_debug_char_swap_logged(u32 char_id, const char **out_notice) {
    DsDebugStatus st;
    ds_debug_read_status(&st);
    if (!st.in_level || st.player_va == 0u) {
        if (out_notice) *out_notice = "Load into Cantina or a level before swapping characters.";
        return false;
    }
    if (!ds_debug_request_char_swap(char_id)) return false;
    if (ds_crash_log_active()) {
        ds_crash_log_record_debug(poll_count, DS_DEBUG_EV_CHAR_SWAP, (int)char_id);
    }
    if (out_notice) *out_notice = NULL;
    return true;
}

static bool request_debug_unlock_100_logged(const char **out_notice) {
    if (!ds_debug_request_unlock_100()) return false;
    if (ds_crash_log_active()) {
        ds_crash_log_record_debug(poll_count, DS_DEBUG_EV_UNLOCK_100, 1);
    }
    if (out_notice) *out_notice = "Unlocked 100% progress, all characters/extras & 9,999,999 studs.";
    return true;
}

static bool request_debug_warp_logged(u32 slot, const char **out_notice) {
    DsDebugStatus st;
    ds_debug_read_status(&st);
    if (!st.in_level) {
        if (out_notice) *out_notice = "Load a save into Cantina or a level before warping.";
        return false;
    }
    if (!ds_debug_request_warp(slot)) return false;
    if (ds_crash_log_active()) {
        ds_crash_log_record_debug(poll_count, DS_DEBUG_EV_WARP, (int)slot);
    }
    if (out_notice) *out_notice = NULL;
    return true;
}

static void reset_all_debug_mods(void) {
    debug_game_speed = 1;
    debug_auto_ff_cutscenes = false;
    set_debug_freeze_logged(false);
    set_debug_freecam_logged(DS_FREECAM_OFF);
    set_debug_move_speed_logged(1);
    set_debug_god_logged(false);
    set_debug_moon_logged(false);
    set_debug_noclip_logged(false);
    ds_debug_cancel_warp();
    ds_debug_cancel_char_swap();
    ds_debug_cancel_unlock_100();
    update_window_title();
}

static void *read_initial_save(u32 *out_size) {
    *out_size = 0u;
    const char *dir = save_override ? save_override : pref_dir;
    if (!dir) return NULL;
    const DsRomHeader *hdr = ds_rom_header();
    const char *code = hdr && hdr->game_code[0] ? hdr->game_code : "LSW2";
    char name[9];
    snprintf(name, sizeof(name), "%.4s.sav", code);
    char *path = ds_host_join_path(dir, name);
    if (!path) return NULL;
    size_t len = 0u;
    void *data = SDL_LoadFile(path, &len);
    free(path);
    if (data && len > 0u && len <= 4u * 1024u * 1024u) {
        *out_size = (u32)len;
        return data;
    }
    SDL_free(data);
    return NULL;
}

static void start_crash_logging(bool full_replay) {
    if (ds_crash_log_active()) return;
    char *dir = crashes_dir_path();
    if (!dir) return;

    time_t now = time(NULL);
    struct tm *lt = localtime(&now);
    s32 y = (lt && lt->tm_year >= 100) ? (lt->tm_year - 100 > 99 ? 99 : lt->tm_year - 100) : 0;
    s32 m = lt ? lt->tm_mon + 1 : 1;
    s32 d = lt ? lt->tm_mday : 1;
    s32 w = lt ? lt->tm_wday : 0;
    s32 h = lt ? lt->tm_hour : 0;
    s32 mi = lt ? lt->tm_min : 0;
    s32 s = lt ? lt->tm_sec : 0;
    if (full_replay) ds_os_set_fixed_rtc(1, y, m, d, w, h, mi, s);

    u32 save_size = 0u;
    void *save_data = full_replay ? read_initial_save(&save_size) : NULL;

    CrashSessionMeta meta = {
        .crashes_dir = dir,
        .owner = "Player",
        .texture_pack = settings.texture_pack,
        .resolution_scale = frame_scale,
        .widescreen = frame_wide,
        .gpu_3d = settings.gpu_3d,
        .present_60 = settings.present_60,
        .skip_intro = settings.skip_intro,
        .analog_stick = settings.analog_stick,
        .replay_complete = full_replay,
        .start_frame = full_replay ? 0u : ds_platform_frame(),
        .has_rtc = full_replay,
        .rtc_year = y,
        .rtc_month = m,
        .rtc_day = d,
        .rtc_week = w,
        .rtc_hour = h,
        .rtc_minute = mi,
        .rtc_second = s,
        .initial_save = (const u8 *)save_data,
        .initial_save_size = save_size
    };
    if (!ds_crash_log_start(&meta)) {
        fprintf(stderr, "lsw2-native: could not start crash log in '%s'\n", dir);
    }
    SDL_free(save_data);
    free(dir);
    refresh_parity_hooks();
}

#ifdef __APPLE__
static void open_settings(void) {
    if (settings_window_open(window, &settings, ds_crash_log_is_full_replay())) {
        finger_down = false;
        if (!paused) set_audio_paused(true);
    } else {
        show_error("Could not open settings", SDL_GetError());
    }
}

static void finish_settings(void) {
    settings_window_close();
    SDL_RaiseWindow(window);
    if (!paused) set_audio_paused(false);
}

static void apply_settings(void) {
    const DesktopConfig *draft = settings_window_draft();
    const char *old_pack = settings.texture_pack ? settings.texture_pack : "";
    const char *new_pack = draft->texture_pack ? draft->texture_pack : "";
    bool pack_changed = SDL_strcmp(old_pack, new_pack) != 0;
    char *pack = pack_changed && *new_pack ? SDL_strdup(new_pack) : NULL;
    if (pack_changed && *new_pack && !pack) {
        settings_window_error("Could not store the selected folder.");
        return;
    }
    int prev_scale = frame_scale;
    bool prev_wide = frame_wide;
    bool prev_gpu = settings.gpu_3d;
    if ((draft->resolution_scale != frame_scale || draft->widescreen != frame_wide) &&
        !resize_framebuffers(draft->resolution_scale, draft->widescreen)) {
        SDL_free(pack);
        settings_window_error("Could not allocate the requested screen resolution.");
        return;
    }
    settings.resolution_scale = frame_scale;
    settings.widescreen = frame_wide;
    pending_scale = 0;
    toggle_wide = false;
    settings.scale = draft->scale;
    settings.present_60 = draft->present_60;
    settings.analog_stick = draft->analog_stick;
    settings.skip_intro = draft->skip_intro;
    settings.debug_crashes = draft->debug_crashes;
    SDL_memcpy(settings.keys, draft->keys, sizeof settings.keys);
    if (pack_changed) {
        SDL_free(settings.texture_pack);
        settings.texture_pack = pack;
        ds_gx_invalidate_textures();
        set_texture_pack();
    }
    bool metal_ok = true;
#ifdef LSW2_METAL_GX
    if (settings.gpu_3d != draft->gpu_3d) metal_ok = set_metal(draft->gpu_3d);
#endif
    settings.gpu_3d = draft->gpu_3d;
    if (settings.debug_crashes && !ds_crash_log_active()) {
        start_crash_logging(false);
    } else if (!settings.debug_crashes && ds_crash_log_active()) {
        ds_crash_log_stop_discard();
        refresh_parity_hooks();
    } else if (ds_crash_log_active() &&
               (frame_scale != prev_scale || frame_wide != prev_wide || settings.gpu_3d != prev_gpu)) {
        ds_crash_log_record_config(poll_count, frame_scale, frame_wide, settings.gpu_3d);
    }
    set_texture_scale();
    set_vsync();
    redraw = true;
    config_dirty = true;
    bool saved = save_config();
    finish_settings();
    if (!metal_ok) show_error("Metal renderer unavailable", "The game is using the software renderer.");
    if (!saved) show_error("Could not save preferences", "The settings were applied for this session.");
}

static DebugPanelState build_debug_panel_state(void) {
    DebugPanelState s = {
        .game_speed = debug_game_speed,
        .turbo_held = turbo_held,
        .auto_ff_cutscenes = debug_auto_ff_cutscenes,
        .freeze_game = ds_debug_freeze_game(),
        .freecam_mode = ds_debug_freecam_mode(),
        .move_speed = ds_debug_move_speed(),
        .god_mode = ds_debug_god_mode(),
        .moon_jump = ds_debug_moon_jump(),
        .noclip = ds_debug_noclip(),
        .frame = ds_platform_frame(),
        .pending_warp = ds_debug_pending_warp(),
        .pending_char = ds_debug_pending_char_swap()
    };
    ds_debug_read_status(&s.status);
    return s;
}

static void refresh_debug_panel(const char *notice) {
    if (!debug_window_get()) return;
    DebugPanelState s = build_debug_panel_state();
    debug_window_refresh(&s, notice);
    last_debug_panel_refresh_ns = SDL_GetTicksNS();
}

static void toggle_debug_window(void) {
    if (debug_window_get()) {
        debug_window_close();
        SDL_RaiseWindow(window);
        return;
    }
    DebugPanelState s = build_debug_panel_state();
    if (!debug_window_open(window, &s)) {
        show_error("Could not open Debug Tools", SDL_GetError());
    } else {
        last_debug_panel_refresh_ns = SDL_GetTicksNS();
    }
}

static void handle_debug_event(const SDL_Event *event) {
    const char *notice = NULL;
    DsDebugStatus st;
    ds_debug_read_status(&st);
    switch (debug_window_event(event)) {
    case DEBUG_ACTION_NONE: return;
    case DEBUG_ACTION_GAME_SPEED_PREV: step_game_speed(-1); break;
    case DEBUG_ACTION_GAME_SPEED_NEXT: step_game_speed(1); break;
    case DEBUG_ACTION_TOGGLE_AUTO_FF:
        debug_auto_ff_cutscenes = !debug_auto_ff_cutscenes;
        update_window_title();
        break;
    case DEBUG_ACTION_TOGGLE_FREEZE:
        set_debug_freeze_logged(!ds_debug_freeze_game());
        break;
    case DEBUG_ACTION_FREECAM_PREV: step_freecam_mode(-1); break;
    case DEBUG_ACTION_FREECAM_NEXT: step_freecam_mode(1); break;
    case DEBUG_ACTION_MOVE_SPEED_PREV: step_move_speed(-1); break;
    case DEBUG_ACTION_MOVE_SPEED_NEXT: step_move_speed(1); break;
    case DEBUG_ACTION_TOGGLE_GOD_MODE: set_debug_god_logged(!ds_debug_god_mode()); break;
    case DEBUG_ACTION_TOGGLE_MOON_JUMP: set_debug_moon_logged(!ds_debug_moon_jump()); break;
    case DEBUG_ACTION_TOGGLE_NOCLIP: set_debug_noclip_logged(!ds_debug_noclip()); break;
    case DEBUG_ACTION_CHAR_SWAP_SELECTED:
        request_debug_char_swap_logged(debug_window_selected_char(), &notice);
        break;
    case DEBUG_ACTION_WARP_SELECTED:
        request_debug_warp_logged(debug_window_selected_slot(), &notice);
        break;
    case DEBUG_ACTION_WARP_RELOAD:
        if (st.in_level && st.level_slot < DS_DEBUG_SLOT_COUNT) {
            debug_window_select_slot(st.level_slot);
            request_debug_warp_logged(st.level_slot, &notice);
        } else {
            notice = "Load a save into Cantina or a level before reloading.";
        }
        break;
    case DEBUG_ACTION_WARP_CANTINA:
        debug_window_select_slot(DS_DEBUG_CANTINA_SLOT);
        request_debug_warp_logged(DS_DEBUG_CANTINA_SLOT, &notice);
        break;
    case DEBUG_ACTION_WARP_PREV: {
        u32 base = (st.in_level && st.level_slot < DS_DEBUG_SLOT_COUNT)
                       ? st.level_slot : debug_window_selected_slot();
        u32 prev = (base + DS_DEBUG_SLOT_COUNT - 1u) % DS_DEBUG_SLOT_COUNT;
        debug_window_select_slot(prev);
        request_debug_warp_logged(prev, &notice);
        break;
    }
    case DEBUG_ACTION_WARP_NEXT: {
        u32 base = (st.in_level && st.level_slot < DS_DEBUG_SLOT_COUNT)
                       ? st.level_slot : debug_window_selected_slot();
        u32 next = (base + 1u) % DS_DEBUG_SLOT_COUNT;
        debug_window_select_slot(next);
        request_debug_warp_logged(next, &notice);
        break;
    }
    case DEBUG_ACTION_UNLOCK_100:
        request_debug_unlock_100_logged(&notice);
        break;
    case DEBUG_ACTION_RESET_ALL:
        reset_all_debug_mods();
        notice = "Reset all debug modifiers to defaults.";
        break;
    case DEBUG_ACTION_CLOSE:
        debug_window_close();
        SDL_RaiseWindow(window);
        return;
    }
    refresh_debug_panel(notice);
}

static void handle_settings_event(const SDL_Event *event) {
    switch (settings_window_event(event, dialog_pending)) {
    case SETTINGS_APPLY: apply_settings(); break;
    case SETTINGS_CANCEL: finish_settings(); break;
    case SETTINGS_CHOOSE_FOLDER: {
        const char *folder = settings_window_draft()->texture_pack;
        dialog_pending = true;
        SDL_ShowOpenFolderDialog(dialog_callback, NULL, settings_window_get(),
                                 folder && folder[0] == '/' ? folder : pref_dir, false);
        break;
    }
    case SETTINGS_OPEN_CRASH_LOGS: {
        char *dir = crashes_dir_path();
        if (!dir || !ds_host_ensure_dir(dir)) {
            settings_window_error("Could not create the crash logs folder.");
        } else {
            open_in_finder(dir, false);
        }
        free(dir);
        break;
    }
    case SETTINGS_OPEN_DEBUG_TOOLS:
        finish_settings();
        if (!debug_window_get()) toggle_debug_window();
        else SDL_RaiseWindow(debug_window_get());
        break;
    case SETTINGS_NONE: break;
    }
}

static void settings_folder_result(void) {
    if (!dialog_pending) return;
    char *path;
    bool error;
    if (!take_dialog_result(&path, &error)) return;
    if (error) settings_window_error("The folder picker could not open.");
    else if (path) settings_window_folder(path);
    SDL_free(path);
}
#endif

static bool game_suspended(void) {
#ifdef __APPLE__
    if (settings_window_get()) return true;
#endif
    return paused || switching;
}

static bool restart_with_rom(const char *path) {
    const char *base = SDL_GetBasePath();
#if defined(LSW2_MACOS_BUNDLE)
    const char *program = "Contents/MacOS/lsw2-native";
#else
    const char *program = "lsw2-native";
#endif
    char *executable = base ? ds_host_join_path(base, program) : NULL;
    if (!executable) return false;
    char *absolute = ds_host_absolute_path(path);
    const char *args[8] = {executable, absolute ? absolute : path};
    int count = 2;
    if (force_mute) args[count++] = "--mute";
    if (save_override) {
        args[count++] = "--savedir";
        args[count++] = save_override;
    }
    if (pref_override) {
        args[count++] = "--configdir";
        args[count++] = pref_override;
    }
    args[count] = NULL;
    SDL_PropertiesID properties = SDL_CreateProperties();
    save_config();
    SDL_Process *process = NULL;
    if (properties && SDL_SetPointerProperty(properties, SDL_PROP_PROCESS_CREATE_ARGS_POINTER, args) &&
        SDL_SetBooleanProperty(properties, SDL_PROP_PROCESS_CREATE_BACKGROUND_BOOLEAN, true)) {
        process = SDL_CreateProcessWithProperties(properties);
    }
    if (properties) SDL_DestroyProperties(properties);
    free(absolute);
    free(executable);
    if (!process) return false;
    SDL_DestroyProcess(process);
    return true;
}

static void change_rom_result(void) {
    char *path;
    bool error;
    if (!take_dialog_result(&path, &error)) return;
    if (error) {
        show_error("ROM picker unavailable", "Supply the USA (AL7E) ROM on the command line.");
    } else if (path) {
        if (!ds_rom_load_usa_file(path, false)) {
            invalid_rom(path);
        } else if (restart_with_rom(path)) {
            restarted = true;
            quitting = true;
        } else {
            show_error("Could not restart", SDL_GetError());
        }
    }
    SDL_free(path);
    switching = false;
    if (!paused && !quitting) set_audio_paused(false);
}

static void desktop_key(SDL_Scancode key) {
    switch (key) {
    case SDL_SCANCODE_F2:
        settings.layout = (ScreenLayout)((settings.layout + 1) % LAYOUT_COUNT);
        break;
    case SDL_SCANCODE_F3:
        settings.scale = (ScreenScale)((settings.scale + 1) % SCALE_COUNT);
        set_texture_scale();
        break;
    case SDL_SCANCODE_F4:
        paused = !paused;
        update_window_title();
        set_audio_paused(paused);
        return;
    case SDL_SCANCODE_F5:
        switching = true;
        if (!paused) set_audio_paused(true);
        show_picker();
        return;
    case SDL_SCANCODE_F6:
        settings.mute = !settings.mute;
        break;
    case SDL_SCANCODE_F7:
        settings.volume = settings.volume >= 10 ? settings.volume - 10 : 0;
        break;
    case SDL_SCANCODE_F8:
        settings.volume = settings.volume <= 90 ? settings.volume + 10 : 100;
        break;
    case SDL_SCANCODE_F9:
        toggle_wide = !toggle_wide;
        return;
    case SDL_SCANCODE_F10:
        pending_scale = (pending_scale ? pending_scale : frame_scale) % DS_MAX_RENDER_SCALE + 1;
        return;
    case SDL_SCANCODE_F11: {
        bool fullscreen = (SDL_GetWindowFlags(window) & SDL_WINDOW_FULLSCREEN) != 0;
        if (!SDL_SetWindowFullscreen(window, !fullscreen)) return;
        settings.fullscreen = !fullscreen;
        break;
    }
    default:
        return;
    }
    redraw = true;
    config_dirty = true;
}

static bool debug_hotkey(SDL_Scancode key, SDL_Keymod mod) {
    if (mod & (SDL_KMOD_CTRL | SDL_KMOD_ALT | SDL_KMOD_GUI)) return false;
    if (is_bound_game_key(key)) return false;
    const char *notice = NULL;
    switch (key) {
    case SDL_SCANCODE_LEFTBRACKET:
        step_game_speed(-1);
        break;
    case SDL_SCANCODE_RIGHTBRACKET:
        step_game_speed(1);
        break;
    case SDL_SCANCODE_MINUS:
        step_move_speed(-1);
        break;
    case SDL_SCANCODE_EQUALS:
        step_move_speed(1);
        break;
    case SDL_SCANCODE_BACKSLASH:
        set_debug_god_logged(!ds_debug_god_mode());
        break;
    case SDL_SCANCODE_P:
        set_debug_freeze_logged(!ds_debug_freeze_game());
        break;
    case SDL_SCANCODE_F:
        step_freecam_mode(1);
        break;
    case SDL_SCANCODE_R:
        if (ds_debug_freecam_mode() == DS_FREECAM_REGULAR) {
            ds_debug_freecam_reset_pose();
            break;
        }
        return false;
    case SDL_SCANCODE_COMMA:
    case SDL_SCANCODE_PERIOD: {
        DsDebugStatus st;
        ds_debug_read_status(&st);
        u32 cur = (st.player_va != 0u && st.char_id < DS_DEBUG_CHAR_COUNT) ? st.char_id : 0u;
        u32 next = key == SDL_SCANCODE_PERIOD
                       ? (cur + 1u) % DS_DEBUG_CHAR_COUNT
                       : (cur + DS_DEBUG_CHAR_COUNT - 1u) % DS_DEBUG_CHAR_COUNT;
#ifdef __APPLE__
        debug_window_select_char(next);
#endif
        request_debug_char_swap_logged(next, &notice);
        break;
    }
    case SDL_SCANCODE_PAGEUP:
    case SDL_SCANCODE_PAGEDOWN: {
        DsDebugStatus st;
        ds_debug_read_status(&st);
        u32 cur = (st.in_level && st.level_slot < DS_DEBUG_SLOT_COUNT) ? st.level_slot : 6u;
        u32 next = key == SDL_SCANCODE_PAGEUP
                       ? (cur + 1u) % DS_DEBUG_SLOT_COUNT
                       : (cur + DS_DEBUG_SLOT_COUNT - 1u) % DS_DEBUG_SLOT_COUNT;
#ifdef __APPLE__
        debug_window_select_slot(next);
#endif
        request_debug_warp_logged(next, &notice);
        break;
    }
    default:
        return false;
    }
#ifdef __APPLE__
    refresh_debug_panel(notice);
#else
    (void)notice;
#endif
    return true;
}

static void handle_event(const SDL_Event *event, bool active_game) {
#ifdef __APPLE__
    SDL_Window *panel = settings_window_get();
    if (panel && SDL_GetWindowFromEvent(event) == panel) {
        handle_settings_event(event);
        return;
    }
    SDL_Window *dbg = debug_window_get();
    if (dbg && SDL_GetWindowFromEvent(event) == dbg) {
        handle_debug_event(event);
        return;
    }
    if (event->type >= SDL_EVENT_WINDOW_FIRST && event->type <= SDL_EVENT_WINDOW_LAST &&
        event->window.windowID != SDL_GetWindowID(window)) return;
#endif
    switch (event->type) {
    case SDL_EVENT_QUIT:
    case SDL_EVENT_WINDOW_CLOSE_REQUESTED:
        quitting = true;
        break;
    case SDL_EVENT_KEY_DOWN:
        if (!dialog_pending && !event->key.repeat) {
#ifdef __APPLE__
            if (panel) break;
            if (active_game && (event->key.scancode == SDL_SCANCODE_F1 ||
                (event->key.scancode == SDL_SCANCODE_COMMA && (event->key.mod & SDL_KMOD_GUI)))) {
                open_settings();
                break;
            }
            if (active_game && (event->key.scancode == SDL_SCANCODE_F12 ||
                (event->key.scancode == SDL_SCANCODE_D && (event->key.mod & SDL_KMOD_GUI)))) {
                toggle_debug_window();
                break;
            }
#endif
            if (event->key.scancode == SDL_SCANCODE_ESCAPE) quitting = true;
            else if (active_game && !debug_hotkey(event->key.scancode, event->key.mod)) {
                desktop_key(event->key.scancode);
            }
        }
        break;
    case SDL_EVENT_WINDOW_RESIZED:
        if (!settings.fullscreen && !(SDL_GetWindowFlags(window) &
                                      (SDL_WINDOW_FULLSCREEN | SDL_WINDOW_MAXIMIZED))) {
            settings.width = event->window.data1;
            settings.height = event->window.data2;
            config_dirty = true;
        }
        redraw = true;
        break;
    case SDL_EVENT_WINDOW_PIXEL_SIZE_CHANGED:
    case SDL_EVENT_WINDOW_EXPOSED:
        redraw = true;
        break;
    case SDL_EVENT_WINDOW_ENTER_FULLSCREEN:
    case SDL_EVENT_WINDOW_LEAVE_FULLSCREEN:
        settings.fullscreen = event->type == SDL_EVENT_WINDOW_ENTER_FULLSCREEN;
        config_dirty = true;
        redraw = true;
        break;
    case SDL_EVENT_WINDOW_DISPLAY_CHANGED:
        set_vsync();
        break;
    case SDL_EVENT_WINDOW_FOCUS_LOST:
        finger_down = false;
        freecam_dragging = false;
        break;
    case SDL_EVENT_MOUSE_BUTTON_DOWN:
        if (active_game && !dialog_pending && !game_suspended() &&
            ds_debug_freecam_mode() == DS_FREECAM_REGULAR) {
            if (event->button.button == SDL_BUTTON_RIGHT) {
                freecam_dragging = true;
            } else if (event->button.button == SDL_BUTTON_LEFT) {
                float rx = event->button.x, ry = event->button.y;
                if (SDL_RenderCoordinatesFromWindow(renderer, rx, ry, &rx, &ry)) {
                    ScreenRects rects = get_rects();
                    SDL_FPoint pt = {rx, ry};
                    if (!SDL_PointInRectFloat(&pt, &rects.bottom)) {
                        freecam_dragging = true;
                    }
                }
            }
        }
        break;
    case SDL_EVENT_MOUSE_BUTTON_UP:
        if (freecam_dragging &&
            (event->button.button == SDL_BUTTON_LEFT || event->button.button == SDL_BUTTON_RIGHT)) {
            freecam_dragging = false;
        }
        break;
    case SDL_EVENT_MOUSE_MOTION:
        if (freecam_dragging && ds_debug_freecam_mode() == DS_FREECAM_REGULAR) {
            ds_debug_freecam_add_look(-event->motion.xrel * 0.0055f,
                                      -event->motion.yrel * 0.0055f);
        }
        break;
    case SDL_EVENT_FINGER_DOWN:
        if (!finger_down && !dialog_pending && !game_suspended()) {
            touch = event->tfinger.touchID;
            finger = event->tfinger.fingerID;
            touch_x = event->tfinger.x;
            touch_y = event->tfinger.y;
            finger_down = true;
        }
        break;
    case SDL_EVENT_FINGER_MOTION:
    case SDL_EVENT_FINGER_UP:
    case SDL_EVENT_FINGER_CANCELED:
        if (finger_down && touch == event->tfinger.touchID && finger == event->tfinger.fingerID) {
            finger_down = event->type == SDL_EVENT_FINGER_MOTION;
            touch_x = event->tfinger.x;
            touch_y = event->tfinger.y;
        }
        break;
    case SDL_EVENT_GAMEPAD_REMOVED:
        if (gamepad && event->gdevice.which == SDL_GetGamepadID(gamepad)) {
            SDL_CloseGamepad(gamepad);
            gamepad = NULL;
            open_gamepad(event->gdevice.which);
        }
        break;
    case SDL_EVENT_GAMEPAD_ADDED:
        if (!gamepad) open_gamepad(0);
        break;
    default:
        break;
    }
}

static void pump_events(bool waiting, bool active_game) {
    SDL_Event event;
    if (waiting && SDL_WaitEventTimeout(&event, 16)) handle_event(&event, active_game);
    while (!quitting && SDL_PollEvent(&event)) handle_event(&event, active_game);
}

int desktop_load_rom(const char *requested, const PlatformConfig *options, const char *directory) {
    if (options->keys || options->dump_dir || options->parity_dir || options->replay_path ||
        options->warp_slot >= 0 || options->state_log) {
        fprintf(stderr, "lsw2-native: --keys, --dump, --parity, --replay, --warp and --state-log require lsw2-native-headless\n");
        return 2;
    }
    pref_override = directory;
    force_mute = options->mute;
    save_override = options->save_dir;
    desktop_config_defaults(&settings);
    pref_dir = directory ? SDL_strdup(directory) : SDL_GetPrefPath(NULL, "lsw2-native");
    config_path = pref_dir ? ds_host_join_path(pref_dir, "config.ini") : NULL;
    desktop_config_load(&settings, config_path);

    SDL_SetHint(SDL_HINT_TOUCH_MOUSE_EVENTS, "0");
    SDL_SetHint(SDL_HINT_MOUSE_TOUCH_EVENTS, "0");
    if (!SDL_Init(SDL_INIT_VIDEO) ||
        !SDL_CreateWindowAndRenderer("LSW2 Native", settings.width, settings.height,
                                    SDL_WINDOW_RESIZABLE | SDL_WINDOW_HIGH_PIXEL_DENSITY,
                                    &window, &renderer)) {
        show_error("SDL video initialization failed", SDL_GetError());
        return 1;
    }
    if (SDL_InitSubSystem(SDL_INIT_GAMEPAD)) open_gamepad(0);
    SDL_SetWindowMinimumSize(window, 128, 96);
    if (!resize_framebuffers(settings.resolution_scale, settings.widescreen)) {
        if ((!settings.widescreen && settings.resolution_scale == 1) || !resize_framebuffers(1, false)) {
            show_error("SDL texture initialization failed", SDL_GetError());
            return 1;
        }
        fprintf(stderr, "lsw2-native: could not allocate scaled render buffers, using 1x\n");
    }
    set_vsync();
    check_previous_crash();

    const char *path = requested && *requested ? requested : settings.rom_path;
    if (path && ds_rom_load_usa_file(path, true)) {
        remember_rom(path);
    } else {
        if (path) {
            invalid_rom(path);
            if (requested && *requested) return 1;
        }
        if (!draw()) return 1;
        show_picker();
        while (!quitting) {
            pump_events(true, false);
            char *selection;
            bool error;
            if (quitting || !take_dialog_result(&selection, &error)) continue;
            if (error) {
                show_error("ROM picker unavailable", "Supply the USA (AL7E) ROM on the command line.");
                return 1;
            }
            if (!selection) return 0;
            bool valid = ds_rom_load_usa_file(selection, true) != 0;
            if (valid) remember_rom(selection);
            else invalid_rom(selection);
            SDL_free(selection);
            if (valid) break;
            show_picker();
        }
    }
    if (quitting) {
        ds_rom_unload();
        return 0;
    }
    save_config();
    if (settings.fullscreen && !SDL_SetWindowFullscreen(window, true)) settings.fullscreen = false;
    return 0;
}

static void count_update(void) {
    if (fast_forward_intro) return;
    last_update_ns = SDL_GetTicksNS();
    if (!guest_updates) first_update_ns = last_update_ns;
    guest_updates++;
}

static void on_game_update(void) {
    ds_debug_tick_warp();
    ds_debug_tick_char_swap();
    ds_debug_tick_unlock_100();
    if (settings.video_stats) count_update();
    if (ds_crash_log_active()) ds_crash_log_record_update();
}

static void update_intro(u32 frame) {
    if (!fast_forward_intro) return;
    /* State 6 at +0x84 of the USA startup-screen object is the title's
     * input-wait phase. Let the original fades and asset setup run, while
     * omitting host video and audio until that phase becomes visible. */
    enum { STARTUP_SCREEN = 6, STARTUP_PHASE = 0x84, TITLE_READY = 6, STARTUP_FRAME_LIMIT = 3600 };
    ds_ptr screen = DS_GLOBAL(ds_ptr, data_02102900);
    bool valid = screen >= DS_MAIN_RAM_BASE &&
                 screen <= DS_MAIN_RAM_BASE + DS_MAIN_RAM_SIZE - STARTUP_PHASE - sizeof(u16);
    if (!settings.skip_intro || frame >= STARTUP_FRAME_LIMIT || (valid &&
        (DS_FIELD_R(u32, screen, 4) != STARTUP_SCREEN ||
         DS_FIELD_R(u16, screen, STARTUP_PHASE) >= TITLE_READY))) {
        fast_forward_intro = false;
        next_frame_ns = 0;
    }
}

bool platform_init(const PlatformConfig *config) {
    if (!config->save_dir && pref_dir) ds_card_set_save_dir(pref_dir);
    poll_count = 0u;
    if (settings.debug_crashes) start_crash_logging(true);
    else refresh_parity_hooks();
    fast_forward_intro = settings.skip_intro;
    if (settings.texture_pack || settings.texture_keys) set_texture_pack();
#ifdef LSW2_METAL_GX
    if (settings.gpu_3d) set_metal(true);
#endif
    open_audio();
    return true;
}

bool platform_poll(u32 frame, PlatformInput *input) {
    pump_events(false, true);
    while (!quitting && game_suspended()) {
        if (switching) change_rom_result();
#ifdef __APPLE__
        if (settings_window_get()) settings_folder_result();
#endif
        if (!quitting && redraw) {
            if (!draw()) {
                const char *err = SDL_GetError();
                fprintf(stderr, "lsw2-native: SDL present failed: %s\n", err);
                ds_crash_log_note_fatal(err);
                ds_platform_stop(1);
            }
            redraw = false;
        }
        if (!quitting && game_suspended()) pump_events(true, true);
    }
    if (quitting) return false;
    update_intro(frame);
    if (pending_scale || toggle_wide) {
        int scale = pending_scale ? pending_scale : frame_scale;
        bool wide = toggle_wide ? !frame_wide : frame_wide;
        if (scale != frame_scale || wide != frame_wide) {
            if (resize_framebuffers(scale, wide)) {
                settings.resolution_scale = frame_scale;
                settings.widescreen = frame_wide;
                config_dirty = true;
                if (ds_crash_log_active()) {
                    ds_crash_log_record_config(poll_count, frame_scale, frame_wide, settings.gpu_3d);
                }
            } else {
                fprintf(stderr, "lsw2-native: could not change render dimensions\n");
            }
        }
        pending_scale = 0;
        toggle_wide = false;
    }
    bool has_focus = (SDL_GetWindowFlags(window) & SDL_WINDOW_INPUT_FOCUS) != 0;
    bool prev_turbo = turbo_held;
    turbo_held = false;
    bool regular_freecam = ds_debug_freecam_mode() == DS_FREECAM_REGULAR;
    ds_debug_freecam_set_input(0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
    if (has_focus) {
        int key_count;
        const bool *keys = SDL_GetKeyboardState(&key_count);
        if (!is_bound_game_key(SDL_SCANCODE_TAB) && SDL_SCANCODE_TAB < key_count) {
            turbo_held = keys[SDL_SCANCODE_TAB];
        }
        if (regular_freecam) {
            float speed = 6144.0f; /* 1.5 world units/frame in Q12 */
            if ((SDL_SCANCODE_LSHIFT < key_count && keys[SDL_SCANCODE_LSHIFT]) ||
                (SDL_SCANCODE_RSHIFT < key_count && keys[SDL_SCANCODE_RSHIFT])) {
                speed *= 3.0f;
            } else if ((SDL_SCANCODE_LALT < key_count && keys[SDL_SCANCODE_LALT]) ||
                       (SDL_SCANCODE_RALT < key_count && keys[SDL_SCANCODE_RALT])) {
                speed *= 0.3f;
            }
            float fwd = 0.0f, right = 0.0f, up = 0.0f, yaw = 0.0f, pitch = 0.0f;
            if (SDL_SCANCODE_W < key_count && keys[SDL_SCANCODE_W]) fwd += speed;
            if (SDL_SCANCODE_S < key_count && keys[SDL_SCANCODE_S]) fwd -= speed;
            if (SDL_SCANCODE_D < key_count && keys[SDL_SCANCODE_D]) right += speed;
            if (SDL_SCANCODE_A < key_count && keys[SDL_SCANCODE_A]) right -= speed;
            if ((SDL_SCANCODE_E < key_count && keys[SDL_SCANCODE_E]) ||
                (SDL_SCANCODE_SPACE < key_count && keys[SDL_SCANCODE_SPACE])) up += speed;
            if ((SDL_SCANCODE_Q < key_count && keys[SDL_SCANCODE_Q]) ||
                (SDL_SCANCODE_C < key_count && keys[SDL_SCANCODE_C])) up -= speed;
            if (SDL_SCANCODE_LEFT < key_count && keys[SDL_SCANCODE_LEFT]) yaw += 0.035f;
            if (SDL_SCANCODE_RIGHT < key_count && keys[SDL_SCANCODE_RIGHT]) yaw -= 0.035f;
            if (SDL_SCANCODE_UP < key_count && keys[SDL_SCANCODE_UP]) pitch += 0.028f;
            if (SDL_SCANCODE_DOWN < key_count && keys[SDL_SCANCODE_DOWN]) pitch -= 0.028f;
            ds_debug_freecam_set_input(fwd, right, up, yaw, pitch);
            /* Suppress DS keyboard controls while Regular Freecam owns the keyboard. */
            desktop_controls(&settings, NULL, 0, gamepad, input);
        } else {
            desktop_controls(&settings, keys, key_count, gamepad, input);
        }
        float x, y;
        bool down;
        if (finger_down) {
            int width, height;
            down = SDL_GetWindowSize(window, &width, &height);
            x = down ? touch_x * width : 0;
            y = down ? touch_y * height : 0;
        } else {
            down = !freecam_dragging && SDL_GetMouseFocus() == window &&
                   (SDL_GetMouseState(&x, &y) & SDL_BUTTON_LMASK);
        }
        if (down && SDL_RenderCoordinatesFromWindow(renderer, x, y, &x, &y)) {
            ScreenRects rects = get_rects();
            desktop_touch(&rects, x, y, input);
        }
    }
    current_speed_mode = compute_effective_speed_mode();
    sync_speed_state(current_speed_mode);
    if (turbo_held != prev_turbo) update_window_title();
#ifdef __APPLE__
    if (debug_window_get()) {
        u64 now_ns = SDL_GetTicksNS();
        if (now_ns - last_debug_panel_refresh_ns >= second_ns / 4u) {
            refresh_debug_panel(NULL);
        }
    }
#endif
    if (ds_crash_log_active()) ds_crash_log_record_input(poll_count, input);
    poll_count++;
    return true;
}

bool platform_wants_frame(void) {
    if (fast_forward_intro) return false;
    if (current_speed_mode == 0) return (ff_vblank_counter++ & 3u) == 0u;
    if (current_speed_mode == 4) return (ff_vblank_counter++ & 1u) == 0u;
    return true;
}

static void upload_frame(const u32 *top, const u32 *bottom) {
    const int pitch = DS_SCREEN_WIDTH * frame_scale * (int)sizeof(u32);
    const int top_pitch = (frame_wide ? DS_WIDE_WIDTH : DS_SCREEN_WIDTH) * frame_scale * (int)sizeof(u32);
    if (!SDL_UpdateTexture(screens[0], NULL, top, top_pitch) ||
        !SDL_UpdateTexture(screens[1], NULL, bottom, pitch)) {
        const char *err = SDL_GetError();
        fprintf(stderr, "lsw2-native: SDL screen upload failed: %s\n", err);
        ds_crash_log_note_fatal(err);
        ds_platform_stop(1);
    }
    have_frame = true;
    uploaded_frames++;
}

static void present_frame(void) {
    if (!draw()) {
        const char *err = SDL_GetError();
        fprintf(stderr, "lsw2-native: SDL present failed: %s\n", err);
        ds_crash_log_note_fatal(err);
        ds_platform_stop(1);
    }
    redraw = false;
    if (!settings.video_stats) return;
    u64 now = SDL_GetTicksNS();
    if (presents) {
        u64 interval = now - last_present_ns;
        if (!min_interval_ns || interval < min_interval_ns) min_interval_ns = interval;
        if (interval > max_interval_ns) max_interval_ns = interval;
        if (interval >= 15 * second_ns / 1000 && interval <= 18 * second_ns / 1000) paced_intervals++;
    } else {
        first_present_ns = now;
    }
    last_present_ns = now;
    presents++;
    if (displayed_frame == uploaded_frames) repeat_presents++;
    displayed_frame = uploaded_frames;
}

static void wait_until(u64 deadline) {
    u64 now = SDL_GetTicksNS();
    if (deadline > now) SDL_DelayPrecise(deadline - now);
}

static void advance_present(void) {
    present_remainder += second_ns;
    next_present_ns += present_remainder / 60;
    present_remainder %= 60;
}

void platform_present(u32 frame, const u32 *top, const u32 *bottom) {
    (void)frame;
    if (current_speed_mode == 0) {
        upload_frame(top, bottom);
        present_frame();
        next_frame_ns = 0;
        return;
    }
    if (current_speed_mode == 2 || current_speed_mode == 4) {
        /* 2x renders every VBlank (stride 1 -> 1/2 DS period); 4x renders every 2nd VBlank (stride 2 -> 1/2 DS period). */
        const u64 step_time = (DS_FRAME_CYCLES * second_ns) / 2u;
        u64 now = SDL_GetTicksNS();
        if (!next_frame_ns || (now > next_frame_ns && now - next_frame_ns > 2 * step_time / DS_ARM_CLOCK)) {
            next_frame_ns = now;
            time_remainder = 0;
        }
        if (next_frame_ns > now) SDL_DelayPrecise(next_frame_ns - now);
        upload_frame(top, bottom);
        present_frame();
        time_remainder += step_time;
        next_frame_ns += time_remainder / DS_ARM_CLOCK;
        time_remainder %= DS_ARM_CLOCK;
        return;
    }
    const u64 frame_time = DS_FRAME_CYCLES * second_ns;
    u64 now = SDL_GetTicksNS();
    if (!next_frame_ns || (now > next_frame_ns && now - next_frame_ns > 2 * frame_time / DS_ARM_CLOCK)) {
        next_frame_ns = next_present_ns = now;
        time_remainder = present_remainder = 0;
    }
    if (settings.present_60) {
        /* The guest still retires one VBlank per DS period. A faster host
         * samples the latest completed pair of screens, including repeats. */
        while (next_present_ns < next_frame_ns) {
            u64 deadline = next_present_ns;
            advance_present();
            if (next_present_ns <= SDL_GetTicksNS()) continue;
            wait_until(deadline);
            present_frame();
        }
        wait_until(next_frame_ns);
        upload_frame(top, bottom);
        if (next_present_ns == next_frame_ns) {
            present_frame();
            advance_present();
        }
    } else {
        if (!vsync && next_frame_ns > now) SDL_DelayPrecise(next_frame_ns - now);
        upload_frame(top, bottom);
        present_frame();
        if (vsync) wait_until(next_frame_ns);
    }
    time_remainder += frame_time;
    next_frame_ns += time_remainder / DS_ARM_CLOCK;
    time_remainder %= DS_ARM_CLOCK;
    if (settings.video_stats) {
        last_vblank_ns = SDL_GetTicksNS();
        if (uploaded_frames == 1) first_vblank_ns = last_vblank_ns;
    }
}

static double measured_rate(u64 count, u64 first, u64 last) {
    return count > 1 && last > first ? (count - 1) * (double)second_ns / (last - first) : 0.0;
}

void platform_audio_queue(const s16 *samples, u32 frames) {
    if (!audio || fast_forward_intro || current_speed_mode != 1) return;
    const int bytes_per_frame = 2 * (int)sizeof(s16);
    const int target_frames = DS_AUDIO_RATE / 18;
    int queued_bytes = SDL_GetAudioStreamQueued(audio);
    int queued = queued_bytes / bytes_per_frame;
    if (audio_started && queued_bytes == 0) {
        SDL_PauseAudioStreamDevice(audio);
        audio_started = false;
        audio_ratio = 1.0f;
        audio_gain = 0.0f;
        audio_underruns++;
    }
    if (audio_started) {
        /* A few milliseconds of queue error should move pitch imperceptibly.
         * Bound the correction and smooth it across several guest frames. */
        float correction = (float)(queued - target_frames) / (DS_AUDIO_RATE * 2);
        float target_ratio = 1.0f + SDL_clamp(correction, -0.02f, 0.02f);
        audio_ratio += (target_ratio - audio_ratio) * 0.08f;
    }
    float target_gain = settings.mute ? 0.0f : settings.volume / 100.0f;
    s16 scaled[DS_AUDIO_BUFFER_FRAMES * 2];
    if (target_gain != 1.0f || audio_gain != 1.0f) {
        for (u32 i = 0; i < frames; i++) {
            float gain = audio_gain + (target_gain - audio_gain) * (float)(i + 1) / frames;
            scaled[i * 2] = (s16)(samples[i * 2] * gain);
            scaled[i * 2 + 1] = (s16)(samples[i * 2 + 1] * gain);
        }
        samples = scaled;
        audio_gain = target_gain;
    }
    if (queued_bytes < 0 || !SDL_SetAudioStreamFrequencyRatio(audio, audio_ratio) ||
        !SDL_PutAudioStreamData(audio, samples, (int)frames * bytes_per_frame)) {
        fprintf(stderr, "lsw2-native: SDL audio stopped: %s\n", SDL_GetError());
        SDL_DestroyAudioStream(audio);
        audio = NULL;
        return;
    }
    if (!audio_started && queued + (int)frames >= target_frames) {
        audio_started = SDL_ResumeAudioStreamDevice(audio);
    }
    audio_frames += frames;
}

void platform_shutdown(void) {
    SDL_LockSpinlock(&dialog_lock);
    dialog_shutdown = true;
    char *unused = dialog_path;
    dialog_path = NULL;
    SDL_UnlockSpinlock(&dialog_lock);
    SDL_free(unused);
#ifdef __APPLE__
    debug_window_close();
    settings_window_close();
#endif
    if (!restarted) save_config();
    if (gamepad) SDL_CloseGamepad(gamepad);
    if (audio) SDL_DestroyAudioStream(audio);
    if (audio_underruns) {
        fprintf(stderr, "lsw2-native: rebuffered audio %u time(s)\n", audio_underruns);
    }
    if (settings.video_stats && presents > 1) {
        double elapsed = (double)(last_present_ns - first_present_ns) / second_ns;
        fprintf(stderr, "lsw2-native: %.3f s, %llu presents (%.3f Hz), %llu repeated VBlanks, "
                "%llu rendered VBlanks (%.3f Hz), %llu paced guest updates (%.3f Hz), "
                "present intervals %.3f..%.3f ms (%llu within 15..18 ms), "
                "audio %llu frames and %u rebuffer(s)\n",
                elapsed, (unsigned long long)presents, measured_rate(presents, first_present_ns, last_present_ns),
                (unsigned long long)repeat_presents, (unsigned long long)uploaded_frames,
                measured_rate(uploaded_frames, first_vblank_ns, last_vblank_ns),
                (unsigned long long)guest_updates, measured_rate(guest_updates, first_update_ns, last_update_ns),
                min_interval_ns / 1e6, max_interval_ns / 1e6,
                (unsigned long long)paced_intervals,
                (unsigned long long)audio_frames, audio_underruns);
    }
    ds_parity_set_state_hook(NULL);
    ds_parity_set_hooks(NULL, NULL);
#ifdef LSW2_METAL_GX
    if (settings.gpu_3d) set_metal(false);
#endif
    if (ds_texture_pack_active()) ds_texture_pack_close();
    if (frame_scale > 1 || frame_wide) ds_platform_release_render_buffers();
    for (int i = 0; i < 2; i++) {
        if (screens[i]) SDL_DestroyTexture(screens[i]);
    }
    if (renderer) SDL_DestroyRenderer(renderer);
    if (window) SDL_DestroyWindow(window);
    SDL_free(settings.rom_path);
    SDL_free(settings.texture_pack);
    SDL_free(pref_dir);
    free(config_path);
    SDL_Quit();
}
