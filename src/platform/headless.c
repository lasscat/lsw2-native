#include <stdio.h>
#include <string.h>

#include "platform.h"
#include "crash_log.h"
#include "ds_debug.h"
#include "ds_mem.h"
#include "ds_os.h"
#include "ds_parity.h"
#include "ds_rom.h"

const char platform_options[] =
    "[--keys FRAME:MASK[/X/Y],...] [--dump DIR] [--dumpfrom F] [--every N] "
    "[--parity DIR] [--warp N] [--warp-from M] [--state-log] [--replay FILE]";
static const char *keys, *dump_dir;
static PlatformInput current_input;
static const char *parity_dir;
static FILE *parity_plan;
static u32 parity_update;
static u16 parity_buttons;
static int warp_target = -1, warp_from = -1;
static bool state_log;
static u32 dump_from, dump_every = 1u;
static u32 status_updates, last_status[7] = {0xFFFFFFFFu};
static bool replay_active, replay_explicit_limit, replay_wide;
static int replay_scale = 1;
static CrashReplay replay;
static size_t replay_input_cursor, replay_config_cursor, replay_debug_cursor;
static u64 replay_poll;

static bool is_hub_slot(u32 slot) {
    return slot >= 10u && slot <= 15u;
}

static u32 rd_main32(ds_ptr va) {
    return (va >= DS_MAIN_RAM_BASE && va + 4u <= DS_MAIN_RAM_BASE + DS_MAIN_RAM_SIZE)
               ? *DS_PTR(u32, va)
               : 0u;
}

static u32 rd_main8(ds_ptr va) {
    return (va >= DS_MAIN_RAM_BASE && va < DS_MAIN_RAM_BASE + DS_MAIN_RAM_SIZE)
               ? *DS_PTR(u8, va)
               : 0u;
}

static void emit_status_if_changed(void) {
    enum {
        STATE_MGR_BASE = 0x02102900u,
        STATE_MGR_OVER = 0x02102904u,
        CUT_FLAG_ADDR = 0x02104D90u,
        PLAYER_INDEX_ADDR = 0x02102822u,
        PLAYER_TABLE_ADDR = 0x02109358u,
        LEVEL_STATE = 4u
    };
    u32 base = rd_main32(STATE_MGR_BASE);
    u32 over = rd_main32(STATE_MGR_OVER);
    u32 pidx = rd_main8(PLAYER_INDEX_ADDR) & 3u;
    u32 player = rd_main32(PLAYER_TABLE_ADDR + 4u * pidx);
    u32 s[7];
    s[0] = base ? rd_main32(base + 4u) : 0xFFu;
    s[1] = (s[0] == LEVEL_STATE) ? rd_main32(base + 0x0Cu) : 0xFFu;
    s[2] = over ? rd_main32(over + 4u) : 0xFFu;
    s[3] = rd_main32(CUT_FLAG_ADDR) & 1u;
    s[4] = (player != 0u) ? 1u : 0u;
    s[5] = player ? rd_main8(player + 0x5D6u) : 0u;
    s[6] = status_updates / 250u;
    bool changed = false;
    for (int k = 0; k < 7; k++) {
        if (s[k] != last_status[k]) changed = true;
    }
    if (changed) {
        printf("status %u base %x slot %u overlay %x cut %u player %u scripted %u frame %u\n",
               status_updates, s[0], s[1], s[2], s[3], s[4], s[5], ds_platform_frame());
        fflush(stdout);
        for (int k = 0; k < 7; k++) last_status[k] = s[k];
    }
    status_updates++;
}

static void state_factory_hook(u32 type, s32 a2, s32 *a3, s32 a4) {
    enum { LEVEL_STATE = 4u, SLOTS = 74u };
    u32 when = status_updates ? status_updates - 1u : 0u;
    u32 slot = (u32)*a3;
    if (state_log) {
        printf("state %u type %x a2 %x a3 %x a4 %x\n", when, type, (u32)a2, slot, (u32)a4);
        fflush(stdout);
    }
    if (warp_target >= 0 && type == LEVEL_STATE && slot < SLOTS &&
        (warp_from >= 0 ? slot == (u32)warp_from : !is_hub_slot(slot))) {
        printf("warp %u slot %u -> %u\n", when, slot, (u32)warp_target);
        fflush(stdout);
        *a3 = warp_target;
        warp_target = -1;
    }
}

static void status_only_update(void) {
    ds_debug_tick_warp();
    ds_debug_tick_char_swap();
    ds_debug_tick_unlock_100();
    emit_status_if_changed();
}

static bool number(const char **cursor, u32 max, u32 *value) {
    const char *p = *cursor;
    if (*p < '0' || *p > '9') return false;
    u32 n = 0;
    do {
        u32 digit = (u32)(*p++ - '0');
        if (n > max / 10 || (n == max / 10 && digit > max % 10)) return false;
        n = n * 10 + digit;
    } while (*p >= '0' && *p <= '9');
    *cursor = p;
    *value = n;
    return true;
}

static bool read_event(const char **cursor, u32 *frame, PlatformInput *input) {
    const char *p = *cursor;
    u32 buttons, x = 0, y = 0;
    if (!number(&p, UINT32_MAX, frame) || *p++ != ':' ||
        !number(&p, BUTTON_ALL, &buttons)) return false;
    bool down = *p == '/';
    if (down) {
        p++;
        if (!number(&p, DS_SCREEN_WIDTH - 1, &x) || *p++ != '/' ||
            !number(&p, DS_SCREEN_HEIGHT - 1, &y)) return false;
    }
    if (*p == ',' && p[1] != '\0') p++;
    else if (*p != '\0') return false;
    *cursor = p;
    *input = (PlatformInput){.buttons = (u16)buttons, .touch_x = (u16)x,
                             .touch_y = (u16)y, .touch_down = down};
    return true;
}

static void parity_checkpoint(u32 update) {
    char path[1024];
    int count = snprintf(path, sizeof path, "%s/%07u.bin", parity_dir, update);
    FILE *file = count >= 0 && (size_t)count < sizeof path ? fopen(path, "wb") : NULL;
    if (file) {
        bool ok = fwrite(g_ds_mem.itcm, 1, DS_ITCM_SIZE, file) == DS_ITCM_SIZE &&
                  fwrite(g_ds_mem.main_ram, 1, DS_MAIN_RAM_SIZE, file) == DS_MAIN_RAM_SIZE &&
                  fwrite(g_ds_mem.dtcm, 1, DS_DTCM_SIZE, file) == DS_DTCM_SIZE &&
                  fwrite(g_ds_mem.sys_ram, 1, DS_SYS_RAM_SIZE, file) == DS_SYS_RAM_SIZE;
        if (fclose(file) == 0 && ok) return;
    }
    fprintf(stderr, "lsw2-native: cannot write update %u checkpoint in '%s'\n", update, parity_dir);
    ds_platform_stop(1);
}

static void parity_next_update(void) {
    enum { UPDATE_COUNTER = 0x02102988u };
    char line[64];
    const char *p = line;
    u32 mask, action;
    if (!fgets(line, sizeof line, parity_plan) || !number(&p, BUTTON_ALL, &mask) ||
        *p++ != ' ' || !number(&p, 2, &action) || *p != '\n') {
        fprintf(stderr, "lsw2-native: invalid parity plan at update %u\n", parity_update);
        ds_platform_stop(1);
    }
    if (*DS_PTR(u32, UPDATE_COUNTER) != parity_update) {
        fprintf(stderr, "lsw2-native: parity update %u, game counter %u\n",
                parity_update, *DS_PTR(u32, UPDATE_COUNTER));
        ds_platform_stop(1);
    }
    if (state_log || warp_target >= 0) emit_status_if_changed();
    parity_buttons = (u16)mask;
    if (action) parity_checkpoint(parity_update);
    if (action == 2) ds_platform_stop(0);
    parity_update++;
}

static u16 parity_pad(void) {
    return parity_buttons;
}

bool platform_init(const PlatformConfig *config) {
    keys = config->keys;
    dump_dir = config->dump_dir;
    warp_target = config->warp_slot;
    warp_from = config->warp_from;
    state_log = config->state_log || warp_target >= 0;
    dump_from = config->dump_from;
    dump_every = config->dump_every ? config->dump_every : 1u;
    status_updates = 0;
    last_status[0] = 0xFFFFFFFFu;
    u32 previous = 0;
    const char *p = keys;
    while (p && *p) {
        u32 frame;
        PlatformInput input;
        if (!read_event(&p, &frame, &input) || frame < previous) {
            fprintf(stderr, "lsw2-native: invalid --keys script\n");
            return false;
        }
        previous = frame;
    }
    parity_dir = config->parity_dir;
    replay_active = false;
    replay_explicit_limit = config->frame_limit != 0u;
    replay_input_cursor = 0u;
    replay_config_cursor = 0u;
    replay_debug_cursor = 0u;
    replay_poll = 0u;
    current_input = (PlatformInput){0};
    if (config->replay_path) {
        char err[256] = {0};
        if (!ds_crash_replay_load(config->replay_path, &replay, err, sizeof(err))) {
            fprintf(stderr, "lsw2-native: cannot load replay '%s': %s\n",
                    config->replay_path, err[0] ? err : "invalid format");
            return false;
        }
        replay_active = true;
        if (replay.owner[0]) ds_rom_set_owner(replay.owner);
        if (replay.has_rtc) {
            ds_os_set_fixed_rtc(1, replay.rtc_year, replay.rtc_month, replay.rtc_day,
                                replay.rtc_week, replay.rtc_hour, replay.rtc_minute, replay.rtc_second);
        }
        if (!ds_card_set_memory_save(replay.save_data, replay.save_size)) {
            fprintf(stderr, "lsw2-native: out of memory staging replay save\n");
            ds_crash_replay_free(&replay);
            replay_active = false;
            return false;
        }
        if (replay.resolution_scale != 1 || replay.widescreen) {
            if (ds_platform_set_render_mode(replay.resolution_scale, replay.widescreen)) {
                replay_scale = replay.resolution_scale;
                replay_wide = replay.widescreen;
            }
        }
        state_log = true;
        fprintf(stderr,
                "lsw2-native: replaying '%s' (target frame %u, %zu input events, scale %dx, wide %d, save %u bytes)\n",
                config->replay_path, replay.crash_frame, replay.input_count,
                replay.resolution_scale, replay.widescreen ? 1 : 0, replay.save_size);
    }
    if (parity_dir) {
        char path[1024];
        int count = snprintf(path, sizeof path, "%s/plan.txt", parity_dir);
        parity_plan = count >= 0 && (size_t)count < sizeof path ? fopen(path, "r") : NULL;
        if (!parity_plan) {
            fprintf(stderr, "lsw2-native: cannot open parity plan in '%s'\n", parity_dir);
            return false;
        }
        ds_rom_set_owner("melonDS");
        ds_os_set_fixed_tick(1, 0ull);
        ds_os_set_fixed_rtc(1, 26, 1, 1, 4, 12, 0, 0);
        ds_parity_set_hooks(parity_next_update, parity_pad);
    } else if (state_log) {
        ds_parity_set_hooks(status_only_update, NULL);
    }
    if (state_log) {
        ds_parity_set_state_hook(state_factory_hook);
    }
    return true;
}

bool platform_poll(u32 frame, PlatformInput *input) {
    if (replay_active) {
        if (!replay_explicit_limit && replay.crash_frame > 0u && frame > replay.crash_frame + 120u) {
            fprintf(stderr, "lsw2-native: replay reached frame %u (+120 past crash frame %u) without crashing\n",
                    frame, replay.crash_frame);
            return false;
        }
        while (replay_config_cursor < replay.config_count &&
               replay.configs[replay_config_cursor].poll_index <= replay_poll) {
            const CrashReplayConfig *cfg = &replay.configs[replay_config_cursor++];
            if (ds_platform_set_render_mode(cfg->scale, cfg->wide)) {
                replay_scale = cfg->scale;
                replay_wide = cfg->wide;
            }
        }
        while (replay_debug_cursor < replay.debug_count &&
               replay.debug_events[replay_debug_cursor].poll_index <= replay_poll) {
            const CrashReplayDebug *ev = &replay.debug_events[replay_debug_cursor++];
            switch (ev->kind) {
            case DS_DEBUG_EV_MOVE_SPEED: ds_debug_set_move_speed(ev->value); break;
            case DS_DEBUG_EV_GOD_MODE: ds_debug_set_god_mode(ev->value != 0); break;
            case DS_DEBUG_EV_MOON_JUMP: ds_debug_set_moon_jump(ev->value != 0); break;
            case DS_DEBUG_EV_NOCLIP: ds_debug_set_noclip(ev->value != 0); break;
            case DS_DEBUG_EV_WARP: ds_debug_request_warp((u32)ev->value); break;
            case DS_DEBUG_EV_FREEZE_GAME: ds_debug_set_freeze_game(ev->value != 0); break;
            case DS_DEBUG_EV_FREECAM: ds_debug_set_freecam_mode((DsDebugFreecamMode)ev->value); break;
            case DS_DEBUG_EV_CHAR_SWAP: ds_debug_request_char_swap((u32)ev->value); break;
            case DS_DEBUG_EV_UNLOCK_100: if (ev->value) ds_debug_request_unlock_100(); break;
            }
        }
        while (replay_input_cursor < replay.input_count &&
               replay.inputs[replay_input_cursor].poll_index <= replay_poll) {
            current_input = replay.inputs[replay_input_cursor++].input;
        }
        *input = current_input;
        replay_poll++;
        return true;
    }
    while (keys && *keys) {
        const char *next = keys;
        u32 at;
        PlatformInput state;
        if (!read_event(&next, &at, &state)) return false;
        if (frame < at) break;
        current_input = state;
        keys = next;
    }
    *input = current_input;
    return true;
}

bool platform_wants_frame(void) {
    u32 frame = ds_platform_frame();
    if (dump_dir != NULL) {
        return frame >= dump_from && ((frame - dump_from) % dump_every) == 0u;
    }
    return replay_active && (replay.crash_frame == 0u || frame + 600u >= replay.crash_frame);
}

static void write_le32(u8 *dst, u32 word) {
    for (int i = 0; i < 4; i++) dst[i] = (u8)(word >> (8 * i));
}

void platform_present(u32 frame, const u32 *top, const u32 *bottom) {
    if (!dump_dir) return;
    char path[1024];
    int count = snprintf(path, sizeof path, "%s/%06u.bmp", dump_dir, frame);
    FILE *file = count >= 0 && (size_t)count < sizeof path ? fopen(path, "wb") : NULL;
    if (!file) {
        fprintf(stderr, "lsw2-native: cannot open frame dump in '%s'\n", dump_dir);
        ds_platform_stop(1);
    }

    enum { ROW_BYTES = DS_SCREEN_WIDTH * 3, HEIGHT = DS_SCREEN_HEIGHT * 2 };
    u8 header[54] = {'B', 'M'};
    write_le32(header + 2, sizeof header + HEIGHT * ROW_BYTES);
    write_le32(header + 10, sizeof header);
    write_le32(header + 14, 40);
    write_le32(header + 18, DS_SCREEN_WIDTH);
    write_le32(header + 22, HEIGHT);
    header[26] = 1;
    header[28] = 24;
    bool ok = fwrite(header, 1, sizeof header, file) == sizeof header;
    int top_stride = (replay_wide ? DS_WIDE_WIDTH : DS_SCREEN_WIDTH) * replay_scale;
    int top_x0 = replay_wide ? ((DS_WIDE_WIDTH - DS_SCREEN_WIDTH) / 2) * replay_scale : 0;
    int bot_stride = DS_SCREEN_WIDTH * replay_scale;
    for (int y = HEIGHT - 1; y >= 0 && ok; y--) {
        const u32 *line = y < DS_SCREEN_HEIGHT
            ? top + (y * replay_scale) * top_stride + top_x0
            : bottom + ((y - DS_SCREEN_HEIGHT) * replay_scale) * bot_stride;
        u8 row[ROW_BYTES];
        for (int x = 0; x < DS_SCREEN_WIDTH; x++) {
            u32 px = line[x * replay_scale];
            row[3 * x] = (u8)(px >> 16);
            row[3 * x + 1] = (u8)(px >> 8);
            row[3 * x + 2] = (u8)px;
        }
        ok = fwrite(row, 1, sizeof row, file) == sizeof row;
    }
    int close_status = fclose(file);
    if (!ok || close_status != 0) {
        fprintf(stderr, "lsw2-native: cannot write frame dump '%s'\n", path);
        ds_platform_stop(1);
    }
}

void platform_audio_queue(const s16 *samples, u32 frames) {
    /* The mixer still advances channels and alarms with no host playback device. */
    (void)samples;
    (void)frames;
}

void platform_shutdown(void) {
    ds_parity_set_state_hook(NULL);
    ds_parity_set_hooks(NULL, NULL);
    if (parity_plan) {
        fclose(parity_plan);
        parity_plan = NULL;
    }
    if (replay_active) {
        ds_crash_replay_free(&replay);
        replay_active = false;
    }
    replay_scale = 1;
    replay_wide = false;
    ds_platform_release_render_buffers();
}
