#include <inttypes.h>
#include <setjmp.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "platform.h"
#include "crash_log.h"
#include "ds_boot.h"
#include "ds_compat.h"
#include "ds_debug.h"
#include "ds_fn_table.h"
#include "ds_mmio.h"
#include "ds_os.h"
#include "ds_rom.h"
#include "game_protos.h"

#ifdef LSW2_DESKTOP
#include <SDL3/SDL_main.h>
#include "desktop.h"
#endif

static jmp_buf stop_target;
static int exit_status;

_Noreturn void ds_platform_stop(int status) {
    exit_status = status;
    longjmp(stop_target, 1);
}

static void on_terminate(void) {
    ds_platform_stop(0);
}

static bool execute_debug_warp(u32 slot) {
    if (slot >= DS_DEBUG_SLOT_COUNT) return false;
    DsDebugStatus st;
    ds_debug_read_status(&st);
    func_02088b78(DS_ADDR(data_02104df4));
    DS_FIELD_W(u8, DS_ADDR(data_02104d90), 0x50u, 0u);
    DS_FIELD_W(s8, DS_ADDR(data_02104d90), 0x51u, -1);
    DS_GLOBAL(u32, data_02104d90) &= ~1u;
    game_state_request_transition((s32)DS_ADDR(data_02102900), 4, 0, 4, (s32)slot, 0);
    if (st.overlay_state != 0x30u) {
        game_state_request_transition((s32)DS_ADDR(data_02102900), 0x30, 1, 0, 0, 0);
    }
    return true;
}

static bool execute_debug_char_swap(u32 char_id) {
    if (char_id >= DS_DEBUG_CHAR_COUNT) return false;
    DsDebugStatus st;
    ds_debug_read_status(&st);
    if (!st.in_level || st.transition_busy || st.player_va == 0u) return false;

    u8 pidx = DS_FIELD_R(u8, DS_ADDR(data_021027f8), 0x2Au) & 3u;
    s32 saved_slot = DS_GLOBAL(s32, data_027e02a4);
    DS_GLOBAL(s32, data_027e02a4) = 0;

    ds_debug_set_bypass_swap_fit(true);
    game_party_swap_slot_character(DS_ADDR(data_0210930c), (s32)pidx, (s32)char_id);
    ds_debug_set_bypass_swap_fit(false);

    ds_ptr obj = DS_FIELD_R(ds_ptr, DS_ADDR(data_02109358), (u32)pidx * 4u);
    if (obj != 0u && DS_FIELD_R(u8, obj, 0x40u) == 0u) {
        u8 cid = DS_FIELD_R(u8, obj, 0x6BBu);
        if (cid < 0x54u || cid > 0x63u) {
            func_02004b78(obj, 0xd);
        }
    }
    DS_GLOBAL(s32, data_027e02a4) = saved_slot;
    return true;
}

static bool resolve_debug_char_name(u32 char_id, char *out, size_t cap) {
    if (char_id >= DS_DEBUG_CHAR_COUNT || !out || cap == 0u) return false;
    if (DS_FIELD_R(ds_ptr, DS_ADDR(data_020fe5c8), 0u) == 0u ||
        DS_FIELD_R(ds_ptr, DS_ADDR(data_020fe5c8), 4u) == 0u) {
        return false;
    }
    ds_ptr mark = ds_stack_mark();
    ds_ptr buf_va = ds_stack_alloc(128u);
    s32 rc = game_text_decompress_huffman((s32)(char_id + 0x1CBu), buf_va, 128);
    size_t dst = 0u;
    if (rc == 0) {
        const u8 *src = DS_PTR(const u8, buf_va);
        for (size_t i = 0u; i < 128u && src[i] != 0u && dst + 1u < cap; i++) {
            u8 b = src[i];
            if (b >= 0xF0u) {
                if (i + 1u < 128u && src[i + 1u] != 0u) i++;
                continue;
            }
            if (b == '\n' || b == '\r' || b == '\t') {
                if (dst > 0u && out[dst - 1u] != ' ') out[dst++] = ' ';
            } else if (b >= 0x20u && b < 0x7Fu) {
                out[dst++] = (char)b;
            }
        }
        while (dst > 0u && out[dst - 1u] == ' ') dst--;
    }
    out[dst] = '\0';
    ds_stack_restore(mark);
    return dst > 0u;
}

static bool execute_debug_unlock_100(void) {
    ds_ptr base = DS_ADDR(data_02104d90);
    game_save_unlock_all_characters((s32)base);
    game_save_unlock_character(base, 73);
    game_save_unlock_character(base, 74);
    game_save_unlock_character(base, 75);
    game_save_unlock_all_parts((s32)base);
    game_save_unlock_all_weapons((s32)base);
    game_save_unlock_all_extras((s32)base);

    /* All 16 levels: 10 minikits + True Jedi = 176 bits (0x16 bytes). */
    memset(DS_PTR(u8, base + 0x34u), 0xFF, 0x16u);

    /* Unlock all 21 doors/rooms (0..20) and mark all 16 levels + all-True-Jedi complete. */
    for (s32 i = 0; i < 0x15; i++) {
        game_save_unlock_level(base, i);
    }
    for (s32 i = 0; i < 0x10; i++) {
        game_save_complete_level(base, i);
    }
    game_save_complete_level(base, 0x13);

    /* Max studs (9,999,999) on player 0 and active player record. */
    game_save_add_studs(DS_ADDR(data_02104d94), 0x98967F);
    u8 pidx = DS_FIELD_R(u8, DS_ADDR(data_021027f8), 0x2Au) & 3u;
    if (pidx != 0u) {
        game_save_add_studs(base + 4u + (u32)pidx * 12u, 0x98967F);
    }

    game_save_update_completion_percent(base);

    if (CARD_IsAvailable() != 0 && DS_FIELD_R(ds_ptr, DS_ADDR(data_02104364), 0x20u) != 0u) {
        u8 slot = DS_FIELD_R(u8, DS_ADDR(data_02104364), 0x4Eu);
        if (slot < 3u) {
            game_save_store_slot((s32)base, slot);
        }
    }
    return true;
}

static void usage(const char *name) {
    fprintf(stderr,
            "Usage: %s [rom.nds] [--frames N] [--boot-only] [--savedir DIR] %s\n"
            "Set LSW2_ROM to supply the USA (AL7E) ROM through the environment.\n",
            name, platform_options);
}

static int run_game(bool boot_only, u32 frame_limit) {
    const DsBootHooks hooks = {
        .on_autoload_callback = AutoloadCallback,
        .on_sdk_init = func_0200138c,
        .on_main = boot_only ? NULL : ds_main
    };
    if (setjmp(stop_target) == 0) {
        ds_platform_hardware_init(frame_limit);
        if (ds_boot_run(&hooks) == DS_BOOT_MAIN_RETURNED) {
            fprintf(stderr, "lsw2-native: ds_main returned unexpectedly\n");
            return 1;
        }
        if (boot_only) fprintf(stderr, "lsw2-native: reached Checkpoint B1\n");
    }
    return exit_status;
}

static bool parse_u32(const char *number, u32 min_val, u32 max_val, u32 *out) {
    char *end;
    uintmax_t value = strtoumax(number, &end, 10);
    if (number[0] < '0' || number[0] > '9' || *end || value < min_val || value > max_val) {
        return false;
    }
    *out = (u32)value;
    return true;
}

int main(int argc, char **argv) {
    const char *rom = NULL;
#ifdef LSW2_DESKTOP
    const char *pref_override = NULL;
#endif
    PlatformConfig config = {.warp_slot = -1, .warp_from = -1, .dump_every = 1u};
    u32 frame_limit = 0;
    bool boot_only = false;
    for (int i = 1; i < argc; i++) {
        const char *arg = argv[i];
        u32 parsed;
        if (strcmp(arg, "--help") == 0) {
            usage(argv[0]);
            return 0;
        }
        if (strcmp(arg, "--boot-only") == 0) {
            boot_only = true;
        } else if (strcmp(arg, "--mute") == 0) {
            config.mute = true;
        } else if (strcmp(arg, "--state-log") == 0) {
            config.state_log = true;
        } else if (strcmp(arg, "--frames") == 0 && i + 1 < argc) {
            const char *number = argv[++i];
            if (!parse_u32(number, 1u, UINT32_MAX, &frame_limit)) {
                fprintf(stderr, "lsw2-native: invalid frame count '%s'\n", number);
                return 2;
            }
        } else if (strcmp(arg, "--warp") == 0 && i + 1 < argc) {
            const char *number = argv[++i];
            if (!parse_u32(number, 0u, 73u, &parsed)) {
                fprintf(stderr, "lsw2-native: invalid --warp slot '%s' (expected 0..73)\n", number);
                return 2;
            }
            config.warp_slot = (int)parsed;
            config.state_log = true;
        } else if (strcmp(arg, "--warp-from") == 0 && i + 1 < argc) {
            const char *number = argv[++i];
            if (!parse_u32(number, 0u, 73u, &parsed)) {
                fprintf(stderr, "lsw2-native: invalid --warp-from slot '%s' (expected 0..73)\n", number);
                return 2;
            }
            config.warp_from = (int)parsed;
        } else if (strcmp(arg, "--dumpfrom") == 0 && i + 1 < argc) {
            const char *number = argv[++i];
            if (!parse_u32(number, 0u, UINT32_MAX, &config.dump_from)) {
                fprintf(stderr, "lsw2-native: invalid --dumpfrom frame '%s'\n", number);
                return 2;
            }
        } else if (strcmp(arg, "--every") == 0 && i + 1 < argc) {
            const char *number = argv[++i];
            if (!parse_u32(number, 1u, UINT32_MAX, &config.dump_every)) {
                fprintf(stderr, "lsw2-native: invalid --every stride '%s'\n", number);
                return 2;
            }
        } else if (strcmp(arg, "--savedir") == 0 && i + 1 < argc) {
            config.save_dir = argv[++i];
#ifdef LSW2_DESKTOP
        } else if (strcmp(arg, "--configdir") == 0 && i + 1 < argc) {
            pref_override = argv[++i];
#endif
        } else if (strcmp(arg, "--keys") == 0 && i + 1 < argc) {
            config.keys = argv[++i];
        } else if (strcmp(arg, "--dump") == 0 && i + 1 < argc) {
            config.dump_dir = argv[++i];
        } else if (strcmp(arg, "--parity") == 0 && i + 1 < argc) {
            config.parity_dir = argv[++i];
        } else if (strcmp(arg, "--replay") == 0 && i + 1 < argc) {
            config.replay_path = argv[++i];
        } else if (arg[0] != '-' && !rom) {
            rom = arg;
        } else {
            usage(argv[0]);
            return 2;
        }
    }
    if (config.warp_from >= 0 && config.warp_slot < 0) {
        fprintf(stderr, "lsw2-native: --warp-from requires --warp\n");
        return 2;
    }
    if (config.parity_dir && (boot_only || frame_limit || config.keys)) {
        fprintf(stderr, "lsw2-native: --parity sets its own update limit and input schedule\n");
        return 2;
    }
    if (config.replay_path && (boot_only || config.parity_dir || config.keys || config.warp_slot >= 0)) {
        fprintf(stderr, "lsw2-native: --replay cannot be combined with --boot-only, --parity, --keys, or --warp\n");
        return 2;
    }
    config.frame_limit = frame_limit;
    if (!rom) rom = getenv("LSW2_ROM");
#ifdef LSW2_DESKTOP
    int setup_status = desktop_load_rom(rom, &config, pref_override);
    if (setup_status || !ds_rom_is_loaded()) {
        platform_shutdown();
        return setup_status;
    }
#else
    if (!rom || !*rom) {
        usage(argv[0]);
        return 2;
    }
    if (!ds_rom_load_file(rom)) {
        fprintf(stderr, "lsw2-native: could not load ROM '%s'\n", rom);
        return 1;
    }
    const DsRomHeader *header = ds_rom_header();
    if (strcmp(header->game_code, "AL7E") != 0 || header->arm9_entry_addr != 0x02000800u ||
        header->arm9_ram_addr != DS_MAIN_RAM_BASE) {
        fprintf(stderr, "lsw2-native: expected the USA (AL7E) ROM\n");
        ds_rom_unload();
        return 1;
    }
#endif

    ds_arena_init();
    ds_os_reset();
    ds_card_reset();
    ds_debug_reset();
    ds_debug_set_warp_executor(execute_debug_warp);
    ds_debug_set_char_swap_executor(execute_debug_char_swap);
    ds_debug_set_char_name_resolver(resolve_debug_char_name);
    ds_debug_set_unlock_100_executor(execute_debug_unlock_100);
    if (config.save_dir) ds_card_set_save_dir(config.save_dir);
    ds_fn_table_init();

    int status = 1;
    if (ds_rom_stage_arena() && platform_init(&config)) {
        ds_os_set_terminate_hook(on_terminate);
        status = run_game(boot_only, frame_limit);
    }
    ds_crash_log_finish(status);
    ds_debug_set_unlock_100_executor(NULL);
    ds_debug_set_char_name_resolver(NULL);
    ds_debug_set_char_swap_executor(NULL);
    ds_debug_set_warp_executor(NULL);
    ds_debug_reset();
    ds_os_set_clock_hook(NULL);
    ds_os_set_terminate_hook(NULL);
    ds_mmio_set_write_observer(NULL);
    platform_shutdown();
    ds_card_reset();
    ds_rom_unload();
    ds_arena_shutdown();
    return status;
}
