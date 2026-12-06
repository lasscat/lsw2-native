#include "crash_log.h"
#include "ds_crash.h"
#include "ds_host_file.h"
#include "ds_mem.h"
#include "ds_rom.h"

#include <ctype.h>
#include <errno.h>
#include <fcntl.h>
#include <inttypes.h>
#include <signal.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>
#if defined(__APPLE__)
#include <execinfo.h>
#endif

#ifndef LSW2_VERSION
#define LSW2_VERSION "0.6.0"
#endif

#ifdef LSW2_HAS_GIT_COMMIT_H
#include "lsw2_git_commit.h"
#endif

#ifndef LSW2_GIT_COMMIT
#define LSW2_GIT_COMMIT "unknown"
#endif

enum {
    CRASH_BUF_SIZE = 4096,
    MAX_SAVE_BYTES = 16u * 1024u * 1024u,
    STATE_MGR_BASE = 0x02102900u,
    STATE_MGR_OVER = 0x02102904u,
    CUT_FLAG_ADDR = 0x02104D90u,
    PLAYER_INDEX_ADDR = 0x02102822u,
    PLAYER_TABLE_ADDR = 0x02109358u,
    SYS_VBLANK_COUNT = 0x027FFC3Cu,
    UPDATE_COUNTER = 0x02102988u,
    LEVEL_STATE = 4u
};

static int g_fd = -1;
static bool g_active;
static bool g_full_replay;
static char g_crashes_dir[1024];
static char g_active_path[1024];
static char g_final_path[1024];
static char g_marker_path[1024];
static char g_buf[CRASH_BUF_SIZE];
static size_t g_buf_len;

static PlatformInput g_last_input;
static u64 g_last_poll;
static u32 g_status_updates;
static u32 g_last_status[7] = {0xFFFFFFFFu};

static bool write_all_fd(int fd, const char *data, size_t len) {
    size_t off = 0u;
    while (off < len) {
        ssize_t wrote = write(fd, data + off, len - off);
        if (wrote < 0) {
            if (errno == EINTR) continue;
            return false;
        }
        off += (size_t)wrote;
    }
    return true;
}

static bool flush_buf_fd(int fd) {
    if (fd < 0 || g_buf_len == 0u) return true;
    size_t len = g_buf_len;
    g_buf_len = 0u;
    return write_all_fd(fd, g_buf, len);
}

static bool append_raw(const char *data, size_t len) {
    if (g_fd < 0) return false;
    if (g_buf_len + len > sizeof(g_buf)) {
        if (!flush_buf_fd(g_fd)) return false;
    }
    if (len >= sizeof(g_buf)) {
        return write_all_fd(g_fd, data, len);
    }
    memcpy(g_buf + g_buf_len, data, len);
    g_buf_len += len;
    return true;
}

static bool append_fmt(const char *fmt, ...) {
    char tmp[1024];
    va_list args;
    va_start(args, fmt);
    int n = vsnprintf(tmp, sizeof(tmp), fmt, args);
    va_end(args);
    if (n <= 0) return n == 0;
    size_t len = (size_t)n < sizeof(tmp) ? (size_t)n : sizeof(tmp) - 1u;
    return append_raw(tmp, len);
}

static bool read_main32_safe(ds_ptr va, u32 *out) {
    if (!g_ds_mem.main_ram || va < DS_MAIN_RAM_BASE ||
        va > DS_MAIN_RAM_BASE + DS_MAIN_RAM_SIZE - 4u) {
        return false;
    }
    const u8 *p = g_ds_mem.main_ram + (va - DS_MAIN_RAM_BASE);
    *out = (u32)p[0] | ((u32)p[1] << 8) | ((u32)p[2] << 16) | ((u32)p[3] << 24);
    return true;
}

static bool read_main8_safe(ds_ptr va, u8 *out) {
    if (!g_ds_mem.main_ram || va < DS_MAIN_RAM_BASE ||
        va >= DS_MAIN_RAM_BASE + DS_MAIN_RAM_SIZE) {
        return false;
    }
    *out = g_ds_mem.main_ram[va - DS_MAIN_RAM_BASE];
    return true;
}

static bool read_sys32_safe(ds_ptr va, u32 *out) {
    if (!g_ds_mem.sys_ram || va < DS_SYS_RAM_BASE ||
        va > DS_SYS_RAM_BASE + DS_SYS_RAM_SIZE - 4u) {
        return false;
    }
    const u8 *p = g_ds_mem.sys_ram + (va - DS_SYS_RAM_BASE);
    *out = (u32)p[0] | ((u32)p[1] << 8) | ((u32)p[2] << 16) | ((u32)p[3] << 24);
    return true;
}

typedef struct GameLiveState {
    u32 vblank_count;
    u32 update_count;
    u32 base_state;
    u32 slot;
    u32 overlay;
    u32 cut;
    u32 player;
    u32 scripted;
} GameLiveState;

static GameLiveState snapshot_game_state(void) {
    GameLiveState st = {
        .base_state = 0xFFu,
        .slot = 0xFFu,
        .overlay = 0xFFu
    };
    (void)read_sys32_safe(SYS_VBLANK_COUNT, &st.vblank_count);
    (void)read_main32_safe(UPDATE_COUNTER, &st.update_count);

    u32 base = 0u, over = 0u, cut = 0u, player = 0u;
    u8 pidx = 0u, scripted = 0u;
    if (read_main32_safe(STATE_MGR_BASE, &base) && base != 0u) {
        u32 val = 0u;
        if (read_main32_safe(base + 4u, &val)) st.base_state = val;
        if (st.base_state == LEVEL_STATE && read_main32_safe(base + 0x0Cu, &val)) {
            st.slot = val;
        }
    }
    if (read_main32_safe(STATE_MGR_OVER, &over) && over != 0u) {
        u32 val = 0u;
        if (read_main32_safe(over + 4u, &val)) st.overlay = val;
    }
    if (read_main32_safe(CUT_FLAG_ADDR, &cut)) {
        st.cut = cut & 1u;
    }
    if (read_main8_safe(PLAYER_INDEX_ADDR, &pidx) &&
        read_main32_safe(PLAYER_TABLE_ADDR + 4u * (u32)(pidx & 3u), &player) &&
        player != 0u) {
        st.player = 1u;
        if (read_main8_safe(player + 0x5D6u, &scripted)) {
            st.scripted = scripted;
        }
    }
    return st;
}

/* Pure C async-signal-safe formatting helpers for crash footer writing. */
typedef struct SafeWriter {
    char *buf;
    size_t cap;
    size_t len;
} SafeWriter;

static void sw_str(SafeWriter *w, const char *s) {
    if (!s) return;
    while (*s && w->len < w->cap) {
        w->buf[w->len++] = *s++;
    }
}

static void sw_char(SafeWriter *w, char c) {
    if (w->len < w->cap) w->buf[w->len++] = c;
}

static void sw_u64(SafeWriter *w, u64 v) {
    char tmp[32];
    int n = 0;
    do {
        tmp[n++] = (char)('0' + (v % 10ull));
        v /= 10ull;
    } while (v != 0ull && n < (int)sizeof(tmp));
    while (n > 0) sw_char(w, tmp[--n]);
}

static void sw_s32(SafeWriter *w, s32 v) {
    if (v < 0) {
        sw_char(w, '-');
        sw_u64(w, (u64)(0u - (u32)v));
    } else {
        sw_u64(w, (u64)(u32)v);
    }
}

static void sw_hex(SafeWriter *w, uintptr_t v, int min_digits) {
    static const char hex[] = "0123456789abcdef";
    char tmp[24];
    int n = 0;
    sw_str(w, "0x");
    do {
        tmp[n++] = hex[v & 0xfu];
        v >>= 4;
    } while ((v != 0u || n < min_digits) && n < (int)sizeof(tmp));
    while (n > 0) sw_char(w, tmp[--n]);
}

static const char *signal_name(int sig) {
    switch (sig) {
    case SIGSEGV: return "SIGSEGV";
    case SIGBUS:  return "SIGBUS";
    case SIGABRT: return "SIGABRT";
    case SIGILL:  return "SIGILL";
    case SIGFPE:  return "SIGFPE";
    case SIGTRAP: return "SIGTRAP";
    default:      return "UNKNOWN";
    }
}

static void write_crash_footer_and_finalize(bool by_signal, int code, const void *fault_addr,
                                            const char *fatal_msg) {
    if (g_fd < 0) return;

    (void)flush_buf_fd(g_fd);

    char out[2048];
    SafeWriter w = {.buf = out, .cap = sizeof(out), .len = 0u};
    GameLiveState st = snapshot_game_state();

    sw_str(&w, "\n[crash]\n");
    if (by_signal) {
        sw_str(&w, "reason=signal\nsignal=");
        sw_s32(&w, code);
        sw_str(&w, " (");
        sw_str(&w, signal_name(code));
        sw_str(&w, ")\nfault_addr=");
        sw_hex(&w, (uintptr_t)fault_addr, 1);
        sw_char(&w, '\n');
    } else {
        sw_str(&w, "reason=abnormal_exit\nexit_status=");
        sw_s32(&w, code);
        sw_char(&w, '\n');
    }
    if (fatal_msg && fatal_msg[0]) {
        sw_str(&w, "fatal_msg=");
        for (const char *p = fatal_msg; *p; p++) {
            sw_char(&w, (*p == '\n' || *p == '\r') ? ' ' : *p);
        }
        sw_char(&w, '\n');
    }

    sw_str(&w, "frame=");
    sw_u64(&w, ds_platform_frame());
    sw_str(&w, "\npoll_count=");
    sw_u64(&w, g_last_poll);
    sw_str(&w, "\nvblank_count=");
    sw_u64(&w, st.vblank_count);
    sw_str(&w, "\nupdate_count=");
    sw_u64(&w, st.update_count);
    sw_str(&w, "\nscratch_sp=");
    sw_hex(&w, g_ds_mem.scratch_sp, 8);
    sw_str(&w, "\ngame_base_state=");
    sw_hex(&w, st.base_state, 1);
    sw_str(&w, "\ngame_slot=");
    sw_u64(&w, st.slot);
    sw_str(&w, "\ngame_overlay=");
    sw_hex(&w, st.overlay, 1);
    sw_str(&w, "\ngame_cutscene=");
    sw_u64(&w, st.cut);
    sw_str(&w, "\ngame_player=");
    sw_u64(&w, st.player);
    sw_str(&w, "\ngame_scripted=");
    sw_u64(&w, st.scripted);
    sw_str(&w, "\n[backtrace]\n");
    (void)write_all_fd(g_fd, w.buf, w.len);

#if defined(__APPLE__)
    {
        void *frames[48];
        int n = backtrace(frames, 48);
        if (n > 0) backtrace_symbols_fd(frames, n, g_fd);
    }
#endif

    w.len = 0u;
    sw_str(&w, "# Reproduce: lsw2-native-headless <rom.nds> --replay \"");
    sw_str(&w, g_final_path);
    sw_str(&w, "\"\n");
    (void)write_all_fd(g_fd, w.buf, w.len);

    (void)fsync(g_fd);
    close(g_fd);
    g_fd = -1;
    g_active = false;
    g_full_replay = false;

    if (rename(g_active_path, g_final_path) == 0) {
        int mfd = open(g_marker_path, O_WRONLY | O_CREAT | O_TRUNC, 0644);
        if (mfd >= 0) {
            size_t plen = strlen(g_final_path);
            (void)write_all_fd(mfd, g_final_path, plen);
            (void)write_all_fd(mfd, "\n", 1u);
            close(mfd);
        }
    }
}

static void crash_signal_callback(int sig, const void *fault_addr, const char *fatal_msg) {
    write_crash_footer_and_finalize(true, sig, fault_addr, fatal_msg);
}

static void append_sanitized_line(const char *key, const char *val) {
    append_fmt("%s=", key);
    if (val) {
        for (const char *p = val; *p; p++) {
            char c = (*p == '\n' || *p == '\r') ? ' ' : *p;
            append_raw(&c, 1u);
        }
    }
    append_raw("\n", 1u);
}

bool ds_crash_log_start(const CrashSessionMeta *meta) {
    if (!meta || !meta->crashes_dir || !*meta->crashes_dir) return false;
    if (g_active) ds_crash_log_stop_discard();
    if (!ds_host_ensure_dir(meta->crashes_dir)) return false;

    time_t now = time(NULL);
    struct tm *lt_ptr = localtime(&now);
    struct tm local_tm = lt_ptr ? *lt_ptr : (struct tm){0};
    struct tm *utc = gmtime(&now);
    int year = lt_ptr ? local_tm.tm_year + 1900 : 1970;
    int mon = lt_ptr ? local_tm.tm_mon + 1 : 1;
    int day = lt_ptr ? local_tm.tm_mday : 1;
    int hour = lt_ptr ? local_tm.tm_hour : 0;
    int min = lt_ptr ? local_tm.tm_min : 0;
    int sec = lt_ptr ? local_tm.tm_sec : 0;
    unsigned long pid = (unsigned long)getpid();

    int n1 = snprintf(g_active_path, sizeof(g_active_path),
                      "%s/active-%04d%02d%02d-%02d%02d%02d-%lu.log",
                      meta->crashes_dir, year, mon, day, hour, min, sec, pid);
    int n2 = snprintf(g_final_path, sizeof(g_final_path),
                      "%s/crash-%04d%02d%02d-%02d%02d%02d-%lu.log",
                      meta->crashes_dir, year, mon, day, hour, min, sec, pid);
    int n3 = snprintf(g_marker_path, sizeof(g_marker_path), "%s/.last_crash", meta->crashes_dir);
    if (n1 < 0 || (size_t)n1 >= sizeof(g_active_path) ||
        n2 < 0 || (size_t)n2 >= sizeof(g_final_path) ||
        n3 < 0 || (size_t)n3 >= sizeof(g_marker_path)) {
        return false;
    }

    int fd = open(g_active_path, O_WRONLY | O_CREAT | O_TRUNC, 0644);
    if (fd < 0) return false;

    g_fd = fd;
    g_buf_len = 0u;
    g_last_input = (PlatformInput){0};
    g_last_poll = 0u;
    g_status_updates = 0u;
    g_last_status[0] = 0xFFFFFFFFu;
    snprintf(g_crashes_dir, sizeof(g_crashes_dir), "%s", meta->crashes_dir);

    const DsRomHeader *hdr = ds_rom_header();
    const char *rom_code = (hdr && hdr->game_code[0]) ? hdr->game_code : "";
    u32 rom_size = ds_rom_size();
    u16 hcrc = hdr ? hdr->header_crc : 0u;
    u16 scrc = hdr ? hdr->secure_crc : 0u;

    char started_utc[32] = "1970-01-01T00:00:00Z";
    if (utc) {
        snprintf(started_utc, sizeof(started_utc), "%04d-%02d-%02dT%02d:%02d:%02dZ",
                 utc->tm_year + 1900, utc->tm_mon + 1, utc->tm_mday,
                 utc->tm_hour, utc->tm_min, utc->tm_sec);
    }

    append_fmt("# LSW2 Native Crash Debug Log\n"
               "format=1\n"
               "version=%s\n"
               "git_commit=%s\n"
               "started_utc=%s\n"
               "replay_complete=%d\n"
               "start_frame=%u\n"
               "rom_code=%s\n"
               "rom_size=%u\n"
               "rom_header_crc=0x%04x\n"
               "rom_secure_crc=0x%04x\n",
               LSW2_VERSION, LSW2_GIT_COMMIT, started_utc,
               meta->replay_complete ? 1 : 0, meta->start_frame,
               rom_code, rom_size, hcrc, scrc);
    append_sanitized_line("owner", meta->owner ? meta->owner : "Player");
    if (meta->has_rtc) {
        append_fmt("rtc=%d %d %d %d %d %d %d\n",
                   meta->rtc_year, meta->rtc_month, meta->rtc_day, meta->rtc_week,
                   meta->rtc_hour, meta->rtc_minute, meta->rtc_second);
    }
    append_fmt("resolution_scale=%d\n"
               "widescreen=%d\n"
               "gpu_3d=%d\n"
               "present_60=%d\n"
               "skip_intro=%d\n"
               "analog_stick=%d\n",
               meta->resolution_scale, meta->widescreen ? 1 : 0, meta->gpu_3d ? 1 : 0,
               meta->present_60 ? 1 : 0, meta->skip_intro ? 1 : 0, meta->analog_stick ? 1 : 0);
    append_sanitized_line("texture_pack", meta->texture_pack ? meta->texture_pack : "");
    append_fmt("save_size=%u\n", meta->initial_save ? meta->initial_save_size : 0u);
    if (meta->initial_save && meta->initial_save_size > 0u) {
        static const char hex[] = "0123456789abcdef";
        append_raw("save_hex=", 9u);
        for (u32 i = 0u; i < meta->initial_save_size; i++) {
            u8 b = meta->initial_save[i];
            char pair[2] = {hex[b >> 4], hex[b & 0xfu]};
            append_raw(pair, 2u);
        }
        append_raw("\n", 1u);
    }
    bool ok = append_raw("[events]\n", 9u) && flush_buf_fd(g_fd);
    if (!ok) {
        close(g_fd);
        g_fd = -1;
        unlink(g_active_path);
        return false;
    }

    g_active = true;
    g_full_replay = meta->replay_complete;
    ds_runtime_set_crash_hook(crash_signal_callback);
    return true;
}

bool ds_crash_log_active(void) {
    return g_active;
}

bool ds_crash_log_is_full_replay(void) {
    return g_active && g_full_replay;
}

const char *ds_crash_log_dir(void) {
    return g_crashes_dir[0] ? g_crashes_dir : NULL;
}

void ds_crash_log_record_input(u64 poll_index, const PlatformInput *input) {
    if (!g_active || !input) return;
    g_last_poll = poll_index;
    bool changed = input->buttons != g_last_input.buttons ||
                   input->touch_down != g_last_input.touch_down ||
                   input->touch_x != g_last_input.touch_x ||
                   input->touch_y != g_last_input.touch_y ||
                   input->analog_move != g_last_input.analog_move ||
                   input->analog_angle != g_last_input.analog_angle;
    if (!changed) return;
    g_last_input = *input;
    append_fmt("I %llu %03x %d %u %u %d %04x\n",
               (unsigned long long)poll_index, (unsigned)input->buttons,
               input->touch_down ? 1 : 0, (unsigned)input->touch_x, (unsigned)input->touch_y,
               input->analog_move ? 1 : 0, (unsigned)input->analog_angle);
}

void ds_crash_log_record_config(u64 poll_index, int scale, bool wide, bool gpu_3d) {
    if (!g_active) return;
    append_fmt("C %llu %d %d %d\n",
               (unsigned long long)poll_index, scale, wide ? 1 : 0, gpu_3d ? 1 : 0);
}

void ds_crash_log_record_debug(u64 poll_index, DsDebugEventKind kind, int value) {
    if (!g_active) return;
    append_fmt("D %llu %d %d\n", (unsigned long long)poll_index, (int)kind, value);
}

void ds_crash_log_record_update(void) {
    if (!g_active) return;
    GameLiveState st = snapshot_game_state();
    u32 s[7] = {
        st.base_state, st.slot, st.overlay, st.cut, st.player, st.scripted,
        g_status_updates / 250u
    };
    bool changed = false;
    for (int k = 0; k < 7; k++) {
        if (s[k] != g_last_status[k]) changed = true;
    }
    if (changed) {
        append_fmt("S %u %u %x %u %x %u %u %u\n",
                   ds_platform_frame(), g_status_updates,
                   s[0], s[1], s[2], s[3], s[4], s[5]);
        for (int k = 0; k < 7; k++) g_last_status[k] = s[k];
    }
    g_status_updates++;
}

void ds_crash_log_record_state(u32 type, s32 a2, s32 a3, s32 a4) {
    if (!g_active) return;
    u32 when = g_status_updates ? g_status_updates - 1u : 0u;
    append_fmt("F %u %u %x %x %x %x\n",
               ds_platform_frame(), when, type, (u32)a2, (u32)a3, (u32)a4);
}

void ds_crash_log_note_fatal(const char *msg) {
    ds_runtime_record_fatal(msg);
}

void ds_crash_log_finish(int exit_status) {
    if (!g_active) return;
    ds_runtime_set_crash_hook(NULL);
    if (exit_status == 0) {
        ds_crash_log_stop_discard();
        return;
    }
    write_crash_footer_and_finalize(false, exit_status, NULL, ds_runtime_last_fatal());
}

void ds_crash_log_stop_discard(void) {
    ds_runtime_set_crash_hook(NULL);
    if (!g_active && g_fd < 0) return;
    if (g_fd >= 0) {
        close(g_fd);
        g_fd = -1;
    }
    if (g_active_path[0]) unlink(g_active_path);
    g_buf_len = 0u;
    g_active = false;
    g_full_replay = false;
}

bool ds_crash_log_take_last_crash(const char *crashes_dir, char *out_path, size_t out_cap) {
    if (!crashes_dir || !*crashes_dir || !out_path || out_cap == 0u) return false;
    char *marker = ds_host_join_path(crashes_dir, ".last_crash");
    if (!marker) return false;
    FILE *fp = fopen(marker, "rb");
    if (!fp) {
        free(marker);
        return false;
    }
    char line[1024];
    bool found = fgets(line, (int)sizeof(line), fp) != NULL;
    fclose(fp);
    unlink(marker);
    free(marker);
    if (!found) return false;
    size_t len = strlen(line);
    while (len > 0u && (line[len - 1u] == '\n' || line[len - 1u] == '\r')) {
        line[--len] = '\0';
    }
    if (len == 0u || len >= out_cap) return false;
    memcpy(out_path, line, len + 1u);
    return access(out_path, F_OK) == 0;
}

static void set_err(char *err, size_t err_cap, const char *fmt, ...) {
    if (!err || err_cap == 0u) return;
    va_list args;
    va_start(args, fmt);
    vsnprintf(err, err_cap, fmt, args);
    va_end(args);
}

static int hex_nibble(char c) {
    if (c >= '0' && c <= '9') return c - '0';
    if (c >= 'a' && c <= 'f') return 10 + (c - 'a');
    if (c >= 'A' && c <= 'F') return 10 + (c - 'A');
    return -1;
}

static bool parse_bool_val(const char *v, bool *out) {
    if (strcmp(v, "1") == 0 || strcmp(v, "true") == 0) {
        *out = true;
        return true;
    }
    if (strcmp(v, "0") == 0 || strcmp(v, "false") == 0) {
        *out = false;
        return true;
    }
    return false;
}

static bool parse_u64_dec(const char *v, u64 *out) {
    if (!v || !isdigit((unsigned char)v[0])) return false;
    char *end = NULL;
    errno = 0;
    unsigned long long val = strtoull(v, &end, 10);
    if (errno || !end || *end) return false;
    *out = (u64)val;
    return true;
}

static bool parse_u32_range(const char *v, u32 min_v, u32 max_v, u32 *out) {
    u64 tmp = 0u;
    if (!parse_u64_dec(v, &tmp) || tmp < min_v || tmp > max_v) return false;
    *out = (u32)tmp;
    return true;
}

bool ds_crash_replay_load(const char *path, CrashReplay *out, char *err, size_t err_cap) {
    if (!path || !out) {
        set_err(err, err_cap, "missing replay path");
        return false;
    }
    memset(out, 0, sizeof(*out));
    out->resolution_scale = 1;
    snprintf(out->owner, sizeof(out->owner), "Player");

    FILE *fp = fopen(path, "rb");
    if (!fp) {
        set_err(err, err_cap, "could not open '%s'", path);
        return false;
    }

    size_t line_cap = 65536u;
    char *line = malloc(line_cap);
    if (!line) {
        fclose(fp);
        set_err(err, err_cap, "out of memory reading replay");
        return false;
    }

    enum { SEC_HEADER, SEC_EVENTS, SEC_CRASH, SEC_OTHER } section = SEC_HEADER;
    size_t input_cap = 0u, config_cap = 0u, debug_cap = 0u;
    u64 prev_input_poll = 0u, prev_config_poll = 0u, prev_debug_poll = 0u;
    u32 expected_save_size = 0u;
    bool have_save_hex = false;
    bool ok = true;
    size_t lineno = 0u;

    while (ok) {
        size_t pos = 0u;
        int ch = EOF;
        for (;;) {
            ch = fgetc(fp);
            if (ch == EOF || ch == '\n') break;
            if (pos + 2u >= line_cap) {
                if (line_cap >= MAX_SAVE_BYTES * 2u + 1024u) {
                    set_err(err, err_cap, "line %zu too long", lineno + 1u);
                    ok = false;
                    break;
                }
                size_t next_cap = line_cap * 2u;
                char *grown = realloc(line, next_cap);
                if (!grown) {
                    set_err(err, err_cap, "out of memory reading line %zu", lineno + 1u);
                    ok = false;
                    break;
                }
                line = grown;
                line_cap = next_cap;
            }
            line[pos++] = (char)ch;
        }
        if (!ok) break;
        if (pos == 0u && ch == EOF) break;
        lineno++;
        while (pos > 0u && line[pos - 1u] == '\r') pos--;
        line[pos] = '\0';

        if (pos == 0u || line[0] == '#') continue;
        if (line[0] == '[') {
            if (strcmp(line, "[events]") == 0) section = SEC_EVENTS;
            else if (strcmp(line, "[crash]") == 0) section = SEC_CRASH;
            else section = SEC_OTHER;
            continue;
        }

        if (section == SEC_HEADER) {
            char *eq = strchr(line, '=');
            if (!eq) continue;
            *eq++ = '\0';
            if (strcmp(line, "replay_complete") == 0) {
                ok = parse_bool_val(eq, &out->replay_complete);
                if (!ok) set_err(err, err_cap, "invalid replay_complete on line %zu", lineno);
            } else if (strcmp(line, "owner") == 0) {
                snprintf(out->owner, sizeof(out->owner), "%s", eq);
            } else if (strcmp(line, "resolution_scale") == 0) {
                u32 v = 0u;
                ok = parse_u32_range(eq, 1u, DS_MAX_RENDER_SCALE, &v);
                if (ok) out->resolution_scale = (int)v;
                else set_err(err, err_cap, "invalid resolution_scale on line %zu", lineno);
            } else if (strcmp(line, "widescreen") == 0) {
                ok = parse_bool_val(eq, &out->widescreen);
                if (!ok) set_err(err, err_cap, "invalid widescreen on line %zu", lineno);
            } else if (strcmp(line, "gpu_3d") == 0) {
                ok = parse_bool_val(eq, &out->gpu_3d);
                if (!ok) set_err(err, err_cap, "invalid gpu_3d on line %zu", lineno);
            } else if (strcmp(line, "rtc") == 0) {
                s32 y, m, d, w, h, mi, s;
                if (sscanf(eq, "%d %d %d %d %d %d %d", &y, &m, &d, &w, &h, &mi, &s) == 7) {
                    out->has_rtc = true;
                    out->rtc_year = y;
                    out->rtc_month = m;
                    out->rtc_day = d;
                    out->rtc_week = w;
                    out->rtc_hour = h;
                    out->rtc_minute = mi;
                    out->rtc_second = s;
                } else {
                    set_err(err, err_cap, "invalid rtc on line %zu", lineno);
                    ok = false;
                }
            } else if (strcmp(line, "save_size") == 0) {
                ok = parse_u32_range(eq, 0u, MAX_SAVE_BYTES, &expected_save_size);
                if (!ok) set_err(err, err_cap, "invalid save_size on line %zu", lineno);
            } else if (strcmp(line, "save_hex") == 0) {
                size_t hex_len = strlen(eq);
                if ((hex_len & 1u) != 0u || hex_len / 2u > MAX_SAVE_BYTES) {
                    set_err(err, err_cap, "invalid save_hex length on line %zu", lineno);
                    ok = false;
                } else if (hex_len > 0u) {
                    u32 byte_len = (u32)(hex_len / 2u);
                    u8 *buf = malloc((size_t)byte_len);
                    if (!buf) {
                        set_err(err, err_cap, "out of memory decoding save");
                        ok = false;
                    } else {
                        for (u32 i = 0u; i < byte_len; i++) {
                            int hi = hex_nibble(eq[2u * i]);
                            int lo = hex_nibble(eq[2u * i + 1u]);
                            if (hi < 0 || lo < 0) {
                                set_err(err, err_cap, "invalid save_hex byte on line %zu", lineno);
                                free(buf);
                                buf = NULL;
                                ok = false;
                                break;
                            }
                            buf[i] = (u8)((hi << 4) | lo);
                        }
                        if (buf) {
                            free(out->save_data);
                            out->save_data = buf;
                            out->save_size = byte_len;
                            have_save_hex = true;
                        }
                    }
                }
            }
        } else if (section == SEC_EVENTS) {
            if (line[0] == 'I' && line[1] == ' ') {
                unsigned long long poll = 0ull;
                unsigned buttons = 0u, tx = 0u, ty = 0u, angle = 0u;
                int tdown = 0, amove = 0;
                if (sscanf(line + 2, "%llu %x %d %u %u %d %x",
                           &poll, &buttons, &tdown, &tx, &ty, &amove, &angle) != 7 ||
                    buttons > BUTTON_ALL || tx >= DS_SCREEN_WIDTH || ty >= DS_SCREEN_HEIGHT ||
                    (tdown != 0 && tdown != 1) || (amove != 0 && amove != 1) ||
                    angle > 0xFFFFu || poll < prev_input_poll) {
                    set_err(err, err_cap, "invalid input event on line %zu", lineno);
                    ok = false;
                    break;
                }
                prev_input_poll = poll;
                if (out->input_count == input_cap) {
                    size_t next_cap = input_cap ? input_cap * 2u : 64u;
                    CrashReplayInput *grown = realloc(out->inputs, next_cap * sizeof(*grown));
                    if (!grown) {
                        set_err(err, err_cap, "out of memory storing inputs");
                        ok = false;
                        break;
                    }
                    out->inputs = grown;
                    input_cap = next_cap;
                }
                out->inputs[out->input_count++] = (CrashReplayInput){
                    .poll_index = (u64)poll,
                    .input = {
                        .buttons = (u16)buttons,
                        .touch_x = (u16)tx,
                        .touch_y = (u16)ty,
                        .touch_down = tdown != 0,
                        .analog_angle = (u16)angle,
                        .analog_move = amove != 0
                    }
                };
            } else if (line[0] == 'C' && line[1] == ' ') {
                unsigned long long poll = 0ull;
                int scale = 1, wide = 0, gpu_3d = 0;
                if (sscanf(line + 2, "%llu %d %d %d", &poll, &scale, &wide, &gpu_3d) != 4 ||
                    scale < 1 || scale > DS_MAX_RENDER_SCALE ||
                    (wide != 0 && wide != 1) || (gpu_3d != 0 && gpu_3d != 1) ||
                    poll < prev_config_poll) {
                    set_err(err, err_cap, "invalid config event on line %zu", lineno);
                    ok = false;
                    break;
                }
                prev_config_poll = poll;
                if (out->config_count == config_cap) {
                    size_t next_cap = config_cap ? config_cap * 2u : 16u;
                    CrashReplayConfig *grown = realloc(out->configs, next_cap * sizeof(*grown));
                    if (!grown) {
                        set_err(err, err_cap, "out of memory storing configs");
                        ok = false;
                        break;
                    }
                    out->configs = grown;
                    config_cap = next_cap;
                }
                out->configs[out->config_count++] = (CrashReplayConfig){
                    .poll_index = (u64)poll,
                    .scale = scale,
                    .wide = wide != 0,
                    .gpu_3d = gpu_3d != 0
                };
            } else if (line[0] == 'D' && line[1] == ' ') {
                unsigned long long poll = 0ull;
                int kind = -1, val = 0;
                bool valid = sscanf(line + 2, "%llu %d %d", &poll, &kind, &val) == 3 &&
                             poll >= prev_debug_poll;
                if (valid) {
                    switch ((DsDebugEventKind)kind) {
                    case DS_DEBUG_EV_MOVE_SPEED:
                        valid = val >= 1 && val <= DS_DEBUG_MAX_MOVE_SPEED;
                        break;
                    case DS_DEBUG_EV_GOD_MODE:
                    case DS_DEBUG_EV_MOON_JUMP:
                    case DS_DEBUG_EV_NOCLIP:
                    case DS_DEBUG_EV_FREEZE_GAME:
                    case DS_DEBUG_EV_UNLOCK_100:
                        valid = val == 0 || val == 1;
                        break;
                    case DS_DEBUG_EV_FREECAM:
                        valid = val >= DS_FREECAM_OFF && val <= DS_FREECAM_REGULAR;
                        break;
                    case DS_DEBUG_EV_CHAR_SWAP:
                        valid = val >= 0 && val < DS_DEBUG_CHAR_COUNT;
                        break;
                    case DS_DEBUG_EV_WARP:
                        valid = val >= 0 && val < DS_DEBUG_SLOT_COUNT;
                        break;
                    default:
                        valid = false;
                        break;
                    }
                }
                if (!valid) {
                    set_err(err, err_cap, "invalid debug event on line %zu", lineno);
                    ok = false;
                    break;
                }
                prev_debug_poll = poll;
                if (out->debug_count == debug_cap) {
                    size_t next_cap = debug_cap ? debug_cap * 2u : 16u;
                    CrashReplayDebug *grown = realloc(out->debug_events, next_cap * sizeof(*grown));
                    if (!grown) {
                        set_err(err, err_cap, "out of memory storing debug events");
                        ok = false;
                        break;
                    }
                    out->debug_events = grown;
                    debug_cap = next_cap;
                }
                out->debug_events[out->debug_count++] = (CrashReplayDebug){
                    .poll_index = (u64)poll,
                    .kind = (DsDebugEventKind)kind,
                    .value = val
                };
            }
        } else if (section == SEC_CRASH) {
            if (strncmp(line, "frame=", 6) == 0) {
                u32 f = 0u;
                if (!parse_u32_range(line + 6, 0u, UINT32_MAX, &f)) {
                    set_err(err, err_cap, "invalid crash frame on line %zu", lineno);
                    ok = false;
                } else {
                    out->crash_frame = f;
                }
            }
        }
    }

    if (ok && expected_save_size != 0u && (!have_save_hex || out->save_size != expected_save_size)) {
        set_err(err, err_cap, "save_size (%u) does not match save_hex (%u)",
                expected_save_size, out->save_size);
        ok = false;
    }

    free(line);
    fclose(fp);
    if (!ok) ds_crash_replay_free(out);
    return ok;
}

void ds_crash_replay_free(CrashReplay *replay) {
    if (!replay) return;
    free(replay->save_data);
    free(replay->inputs);
    free(replay->configs);
    free(replay->debug_events);
    memset(replay, 0, sizeof(*replay));
}
