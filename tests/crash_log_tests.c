#include "crash_log.h"
#include "ds_compat.h"
#include "ds_host_file.h"
#include "ds_mem.h"
#include "ds_rom.h"
#include "game_protos.h"

#include <dirent.h>
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <sys/wait.h>
#include <unistd.h>

/* Minimal platform stubs so lsw2platform's hardware.c resolves without sdl3/headless. */
_Noreturn void ds_platform_stop(int status) { _exit(status); }
bool platform_poll(u32 frame, PlatformInput *input) { (void)frame; (void)input; return true; }
bool platform_wants_frame(void) { return false; }
void platform_present(u32 frame, const u32 *top, const u32 *bottom) { (void)frame; (void)top; (void)bottom; }
void platform_audio_queue(const s16 *samples, u32 frames) { (void)samples; (void)frames; }

#define CHECK(cond) do { \
    if (!(cond)) { \
        fprintf(stderr, "%s:%d: %s failed\n", __FILE__, __LINE__, #cond); \
        return false; \
    } \
} while (0)

static bool remove_tree(const char *path) {
    DIR *dir = opendir(path);
    if (!dir) return true;
    struct dirent *ent;
    bool ok = true;
    while ((ent = readdir(dir)) != NULL) {
        if (strcmp(ent->d_name, ".") == 0 || strcmp(ent->d_name, "..") == 0) continue;
        char *child = ds_host_join_path(path, ent->d_name);
        if (!child) {
            ok = false;
            break;
        }
        struct stat st;
        if (lstat(child, &st) == 0 && S_ISDIR(st.st_mode)) {
            if (!remove_tree(child)) ok = false;
        } else if (unlink(child) != 0) {
            ok = false;
        }
        free(child);
    }
    closedir(dir);
    if (rmdir(path) != 0) ok = false;
    return ok;
}

static bool count_files(const char *dir_path, const char *prefix, int *out_count) {
    *out_count = 0;
    DIR *dir = opendir(dir_path);
    if (!dir) return false;
    struct dirent *ent;
    size_t plen = strlen(prefix);
    while ((ent = readdir(dir)) != NULL) {
        if (strncmp(ent->d_name, prefix, plen) == 0) (*out_count)++;
    }
    closedir(dir);
    return true;
}

static bool read_whole_file(const char *path, char **out_buf, size_t *out_len) {
    FILE *fp = fopen(path, "rb");
    if (!fp) return false;
    if (fseek(fp, 0, SEEK_END) != 0) {
        fclose(fp);
        return false;
    }
    long len = ftell(fp);
    if (len < 0 || fseek(fp, 0, SEEK_SET) != 0) {
        fclose(fp);
        return false;
    }
    char *buf = malloc((size_t)len + 1u);
    if (!buf) {
        fclose(fp);
        return false;
    }
    size_t got = fread(buf, 1u, (size_t)len, fp);
    fclose(fp);
    buf[got] = '\0';
    *out_buf = buf;
    *out_len = got;
    return true;
}

static bool test_roundtrip_and_abnormal_exit(const char *root) {
    char *dir = ds_host_join_path(root, "roundtrip");
    CHECK(dir != NULL);

    u8 initial_save[512];
    for (u32 i = 0; i < sizeof(initial_save); i++) {
        initial_save[i] = (u8)((i * 73u + 19u) & 0xFFu);
    }

    CrashSessionMeta meta = {
        .crashes_dir = dir,
        .owner = "Tester",
        .texture_pack = "/tmp/packs/hd",
        .resolution_scale = 3,
        .widescreen = true,
        .gpu_3d = true,
        .present_60 = false,
        .skip_intro = true,
        .analog_stick = true,
        .replay_complete = true,
        .start_frame = 0u,
        .has_rtc = true,
        .rtc_year = 26,
        .rtc_month = 12,
        .rtc_day = 6,
        .rtc_week = 0,
        .rtc_hour = 14,
        .rtc_minute = 30,
        .rtc_second = 45,
        .initial_save = initial_save,
        .initial_save_size = sizeof(initial_save)
    };
    CHECK(ds_crash_log_start(&meta));
    CHECK(ds_crash_log_active());
    CHECK(ds_crash_log_is_full_replay());

    PlatformInput p0 = {0};
    ds_crash_log_record_input(0, &p0); /* suppressed because unchanged from initial zero */
    ds_crash_log_record_input(1, &p0);

    PlatformInput p2 = {.buttons = BUTTON_A | BUTTON_START, .touch_down = true, .touch_x = 120, .touch_y = 85};
    ds_crash_log_record_input(2, &p2);
    ds_crash_log_record_input(3, &p2); /* unchanged, ignored */

    PlatformInput p4 = {.analog_move = true, .analog_angle = 0x4000u};
    ds_crash_log_record_input(4, &p4);

    ds_crash_log_record_config(5, 2, false, false);
    ds_crash_log_record_debug(5, DS_DEBUG_EV_MOVE_SPEED, 3);
    ds_crash_log_record_debug(6, DS_DEBUG_EV_GOD_MODE, 1);
    ds_crash_log_record_debug(6, DS_DEBUG_EV_MOON_JUMP, 1);
    ds_crash_log_record_debug(7, DS_DEBUG_EV_NOCLIP, 1);
    ds_crash_log_record_debug(8, DS_DEBUG_EV_WARP, 47);
    ds_crash_log_note_fatal("simulated fatal failure");
    ds_crash_log_finish(1);
    CHECK(!ds_crash_log_active());

    char last_path[1024] = {0};
    CHECK(ds_crash_log_take_last_crash(dir, last_path, sizeof(last_path)));
    CHECK(!ds_crash_log_take_last_crash(dir, last_path, sizeof(last_path)));

    char *text = NULL;
    size_t text_len = 0;
    CHECK(read_whole_file(last_path, &text, &text_len));
    CHECK(strstr(text, "reason=abnormal_exit\n") != NULL);
    CHECK(strstr(text, "fatal_msg=simulated fatal failure\n") != NULL);
    CHECK(strstr(text, "[backtrace]\n") != NULL);
    free(text);

    CrashReplay replay;
    char err[256] = {0};
    CHECK(ds_crash_replay_load(last_path, &replay, err, sizeof(err)));
    CHECK(replay.replay_complete);
    CHECK(strcmp(replay.owner, "Tester") == 0);
    CHECK(replay.has_rtc && replay.rtc_year == 26 && replay.rtc_month == 12 && replay.rtc_day == 6);
    CHECK(replay.rtc_hour == 14 && replay.rtc_minute == 30 && replay.rtc_second == 45);
    CHECK(replay.resolution_scale == 3 && replay.widescreen && replay.gpu_3d);
    CHECK(replay.save_size == sizeof(initial_save) && replay.save_data != NULL);
    CHECK(memcmp(replay.save_data, initial_save, sizeof(initial_save)) == 0);
    CHECK(replay.input_count == 2);
    CHECK(replay.inputs[0].poll_index == 2 &&
          replay.inputs[0].input.buttons == (BUTTON_A | BUTTON_START) &&
          replay.inputs[0].input.touch_down &&
          replay.inputs[0].input.touch_x == 120 &&
          replay.inputs[0].input.touch_y == 85);
    CHECK(replay.inputs[1].poll_index == 4 &&
          replay.inputs[1].input.analog_move &&
          replay.inputs[1].input.analog_angle == 0x4000u);
    CHECK(replay.config_count == 1 &&
          replay.configs[0].poll_index == 5 &&
          replay.configs[0].scale == 2 &&
          !replay.configs[0].wide &&
          !replay.configs[0].gpu_3d);
    CHECK(replay.debug_count == 5);
    CHECK(replay.debug_events[0].poll_index == 5 &&
          replay.debug_events[0].kind == DS_DEBUG_EV_MOVE_SPEED &&
          replay.debug_events[0].value == 3);
    CHECK(replay.debug_events[1].poll_index == 6 &&
          replay.debug_events[1].kind == DS_DEBUG_EV_GOD_MODE &&
          replay.debug_events[1].value == 1);
    CHECK(replay.debug_events[2].poll_index == 6 &&
          replay.debug_events[2].kind == DS_DEBUG_EV_MOON_JUMP &&
          replay.debug_events[2].value == 1);
    CHECK(replay.debug_events[3].poll_index == 7 &&
          replay.debug_events[3].kind == DS_DEBUG_EV_NOCLIP &&
          replay.debug_events[3].value == 1);
    CHECK(replay.debug_events[4].poll_index == 8 &&
          replay.debug_events[4].kind == DS_DEBUG_EV_WARP &&
          replay.debug_events[4].value == 47);
    ds_crash_replay_free(&replay);

    free(dir);
    return true;
}

static bool test_clean_exit_deletes_active_log(const char *root) {
    char *dir = ds_host_join_path(root, "clean");
    CHECK(dir != NULL);

    CrashSessionMeta meta = {
        .crashes_dir = dir,
        .owner = "Player",
        .resolution_scale = 1,
        .replay_complete = true
    };
    CHECK(ds_crash_log_start(&meta));
    ds_crash_log_finish(0);

    int active_count = -1, crash_count = -1;
    CHECK(count_files(dir, "active-", &active_count));
    CHECK(count_files(dir, "crash-", &crash_count));
    CHECK(active_count == 0 && crash_count == 0);

    char unused[256];
    CHECK(!ds_crash_log_take_last_crash(dir, unused, sizeof(unused)));
    free(dir);
    return true;
}

static bool test_signal_crash_handler_in_child(const char *root) {
    char *dir = ds_host_join_path(root, "sigcrash");
    CHECK(dir != NULL);
    CHECK(ds_host_ensure_dir(dir));

    pid_t pid = fork();
    CHECK(pid >= 0);
    if (pid == 0) {
        ds_arena_init();
        CrashSessionMeta meta = {
            .crashes_dir = dir,
            .owner = "Child",
            .resolution_scale = 2,
            .replay_complete = true,
            .has_rtc = true,
            .rtc_year = 26,
            .rtc_month = 1,
            .rtc_day = 2,
            .rtc_week = 5,
            .rtc_hour = 3,
            .rtc_minute = 4,
            .rtc_second = 5
        };
        if (!ds_crash_log_start(&meta)) _exit(99);
        PlatformInput btn = {.buttons = BUTTON_B};
        ds_crash_log_record_input(12, &btn);
        (void)ds_va_to_host(0xDEADBEEFu);
        _exit(98);
    }

    int status = 0;
    CHECK(waitpid(pid, &status, 0) == pid);
    CHECK(WIFEXITED(status) && WEXITSTATUS(status) == 128 + SIGABRT);

    char last_path[1024] = {0};
    CHECK(ds_crash_log_take_last_crash(dir, last_path, sizeof(last_path)));

    char *text = NULL;
    size_t len = 0;
    CHECK(read_whole_file(last_path, &text, &len));
    CHECK(strstr(text, "reason=signal\n") != NULL);
    CHECK(strstr(text, "signal=6 (SIGABRT)\n") != NULL);
    CHECK(strstr(text, "0xdeadbeef") != NULL);
    CHECK(strstr(text, "[backtrace]\n") != NULL);
    CHECK(strstr(text, "--replay \"") != NULL);
    free(text);

    CrashReplay replay;
    char err[256] = {0};
    CHECK(ds_crash_replay_load(last_path, &replay, err, sizeof(err)));
    CHECK(replay.input_count == 1 &&
          replay.inputs[0].poll_index == 12 &&
          replay.inputs[0].input.buttons == BUTTON_B);
    ds_crash_replay_free(&replay);

    free(dir);
    return true;
}

static bool test_memory_save_isolation(const char *root) {
    char *dir = ds_host_join_path(root, "memsave");
    CHECK(dir != NULL);
    CHECK(ds_host_ensure_dir(dir));
    char *disk_save = ds_host_join_path(dir, "LSW2.sav");
    CHECK(disk_save != NULL);

    ds_arena_init();
    ds_card_reset();
    ds_card_set_save_dir(dir);

    u8 snap[512];
    for (u32 i = 0; i < sizeof(snap); i++) snap[i] = (u8)(0xA5u ^ i);
    CHECK(ds_card_set_memory_save(snap, sizeof(snap)));

    /* Type 0x0901 => dev=1 (EEPROM), shift=9 => 512 bytes */
    CHECK(CARD_IdentifyBackup(0x0901) == 1);
    u32 sz = 0;
    const u8 *buf = ds_card_backup_data(&sz);
    CHECK(sz == 512 && buf != NULL && memcmp(buf, snap, sizeof(snap)) == 0);

    /* Modify DS RAM and write via CARDi_RequestStreamCommand (cmd 7 = write backup) */
    ds_ptr src = DS_MAIN_RAM_BASE + 0x1000u;
    for (u32 i = 0; i < 64u; i++) {
        *DS_PTR(u8, src + i) = (u8)(0x5Au + i);
    }
    CHECK(CARDi_RequestStreamCommand(src, 0u, 64u, 0, 0u, 0, 7u, 0u, 0u) == 1);
    buf = ds_card_backup_data(&sz);
    CHECK(buf[0] == 0x5Au && buf[63] == (u8)(0x5Au + 63u));

    /* Verify memory-save mode did NOT write LSW2.sav to disk */
    CHECK(access(disk_save, F_OK) != 0);

    ds_card_reset();
    ds_arena_shutdown();
    free(disk_save);
    free(dir);
    return true;
}

static u32 g_test_warped_slot = 0xFFFFFFFFu;
static bool test_warp_exec(u32 slot) {
    g_test_warped_slot = slot;
    return true;
}

static u32 g_test_swapped_char = 0xFFFFFFFFu;
static bool test_char_swap_exec(u32 char_id) {
    g_test_swapped_char = char_id;
    return true;
}

static bool g_test_unlocked_100 = false;
static bool test_unlock_100_exec(void) {
    g_test_unlocked_100 = true;
    return true;
}

static bool test_debug_runtime_state(void) {
    ds_arena_init();
    ds_debug_reset();
    CHECK(ds_debug_move_speed() == 1);
    CHECK(!ds_debug_god_mode() && !ds_debug_moon_jump() && !ds_debug_noclip());
    CHECK(!ds_debug_freeze_game() && !ds_debug_is_world_frozen());
    CHECK(ds_debug_freecam_mode() == DS_FREECAM_OFF);
    CHECK(!ds_debug_any_gameplay_mod());

    ds_debug_set_move_speed(99);
    CHECK(ds_debug_move_speed() == DS_DEBUG_MAX_MOVE_SPEED);
    CHECK(ds_debug_any_gameplay_mod());
    ds_debug_set_move_speed(0);
    CHECK(ds_debug_move_speed() == 1);
    CHECK(!ds_debug_any_gameplay_mod());

    for (u32 i = 0; i < DS_DEBUG_SLOT_COUNT; i++) {
        CHECK(strcmp(ds_debug_slot_name(i), "Unknown") != 0);
        CHECK(strcmp(ds_debug_slot_kind(i), "unknown") != 0);
    }
    CHECK(strcmp(ds_debug_slot_name(DS_DEBUG_CANTINA_SLOT), "Cantina Main") == 0);
    CHECK(!ds_debug_request_warp(DS_DEBUG_SLOT_COUNT));
    CHECK(!ds_debug_request_char_swap(DS_DEBUG_CHAR_COUNT));

    /* Set up synthetic Main RAM state: base=4 (level), slot=6, overlay=0x30, active player. */
    ds_ptr base_obj = DS_MAIN_RAM_BASE + 0x200000u;
    ds_ptr over_obj = DS_MAIN_RAM_BASE + 0x200100u;
    ds_ptr player_obj = DS_MAIN_RAM_BASE + 0x200200u;
    *DS_PTR(u32, 0x02102900u) = base_obj;
    *DS_PTR(u32, 0x02102904u) = over_obj;
    *DS_PTR(u32, base_obj + 4u) = 4u;
    *DS_PTR(u32, base_obj + 0x0Cu) = 6u;
    *DS_PTR(u32, over_obj + 4u) = 0x1Eu; /* loading overlay => busy */
    *DS_PTR(u8, 0x02102822u) = 1u;
    *DS_PTR(u32, 0x02109358u + 4u) = player_obj;
    *DS_PTR(s32, player_obj + 0xB0u) = 0x2800; /* 2.5 */
    *DS_PTR(u8, player_obj + 0x6BBu) = 35u;
    *DS_PTR(u8, 0x02109C88u + 0x208u + 1u) = 1u; /* camera mode 1 */

    CHECK(ds_debug_is_active_player(player_obj));
    CHECK(!ds_debug_is_active_player(base_obj));

    /* Freeze is suppressed while loading overlay 0x1e is active. */
    ds_debug_set_freeze_game(true);
    CHECK(ds_debug_freeze_game());
    CHECK(!ds_debug_is_world_frozen());

    g_test_warped_slot = 0xFFFFFFFFu;
    ds_debug_set_warp_executor(test_warp_exec);
    CHECK(ds_debug_request_warp(47u));
    CHECK(!ds_debug_tick_warp()); /* blocked while loading overlay 0x1e */
    CHECK(ds_debug_pending_warp() == 47);

    *DS_PTR(u32, over_obj + 4u) = 0x30u; /* normal HUD => ready */
    CHECK(!ds_debug_is_world_frozen()); /* pending warp defers freeze */
    CHECK(ds_debug_tick_warp());
    CHECK(g_test_warped_slot == 47u);
    CHECK(!ds_debug_has_pending_warp());
    CHECK(ds_debug_is_world_frozen());

    /* Freeze step temporarily allows world update ticks. */
    ds_debug_request_freeze_step();
    CHECK(!ds_debug_is_world_frozen());
    ds_debug_consume_freeze_step();
    ds_debug_consume_freeze_step();
    CHECK(ds_debug_is_world_frozen());
    ds_debug_set_freeze_game(false);

    /* Source freecam toggles DS camera mode byte to 2 and restores on exit. */
    ds_debug_set_freecam_mode(DS_FREECAM_SOURCE);
    CHECK(ds_debug_freecam_mode() == DS_FREECAM_SOURCE);
    CHECK(*DS_PTR(u8, 0x02109C88u + 0x208u + 1u) == 2u);
    ds_debug_set_freecam_mode(DS_FREECAM_OFF);
    CHECK(*DS_PTR(u8, 0x02109C88u + 0x208u + 1u) == 1u);

    /* Regular freecam updates camera pos/rot directly from live camera pose. */
    *DS_PTR(s32, 0x02109C88u + 0x28u) = 0x10000;
    *DS_PTR(s32, 0x02109C88u + 0x2Cu) = 0x20000;
    *DS_PTR(s32, 0x02109C88u + 0x30u) = 0x30000;
    *DS_PTR(u16, 0x02109C88u + 0x40u) = 0u;
    *DS_PTR(u16, 0x02109C88u + 0x42u) = 0u;
    ds_debug_set_freecam_mode(DS_FREECAM_REGULAR);
    ds_debug_freecam_set_input(4096.0f, 8192.0f, 2048.0f, 0.0f, 0.0f);
    ds_debug_freecam_apply(0x02109C88u, 1u);
    /* rx=0, ry=0: forward=-Z, right=+X, up=+Y */
    CHECK(*DS_PTR(s32, 0x02109C88u + 0x28u) == 0x10000 + 8192);
    CHECK(*DS_PTR(s32, 0x02109C88u + 0x2Cu) == 0x20000 + 2048);
    CHECK(*DS_PTR(s32, 0x02109C88u + 0x30u) == 0x30000 - 4096);
    ds_debug_set_freecam_mode(DS_FREECAM_OFF);

    /* Character swap & 100% unlock queues. */
    g_test_swapped_char = 0xFFFFFFFFu;
    ds_debug_set_char_swap_executor(test_char_swap_exec);
    CHECK(ds_debug_request_char_swap(14u));
    CHECK(ds_debug_tick_char_swap());
    CHECK(g_test_swapped_char == 14u);

    g_test_unlocked_100 = false;
    ds_debug_set_unlock_100_executor(test_unlock_100_exec);
    CHECK(ds_debug_request_unlock_100());
    CHECK(ds_debug_tick_unlock_100());
    CHECK(g_test_unlocked_100);

    DsDebugStatus st;
    ds_debug_read_status(&st);
    CHECK(st.in_level && st.level_slot == 6u && st.pos_x == 0x2800 &&
          st.player_va == player_obj && st.char_id == 35u);

    ds_debug_set_unlock_100_executor(NULL);
    ds_debug_set_char_swap_executor(NULL);
    ds_debug_set_warp_executor(NULL);
    ds_debug_reset();
    ds_arena_shutdown();
    return true;
}

int main(void) {
    char tmpl[] = "m7-crash-log-tests-XXXXXX";
    char *root = mkdtemp(tmpl);
    if (!root) {
        fprintf(stderr, "mkdtemp failed\n");
        return 1;
    }

    bool ok = test_roundtrip_and_abnormal_exit(root) &&
              test_clean_exit_deletes_active_log(root) &&
              test_signal_crash_handler_in_child(root) &&
              test_memory_save_isolation(root) &&
              test_debug_runtime_state();

    if (!remove_tree(root)) {
        fprintf(stderr, "cleanup of %s failed\n", root);
        ok = false;
    }
    return ok ? 0 : 1;
}
