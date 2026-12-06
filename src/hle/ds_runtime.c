/*
 * lsw2-native: Core 32-bit NDS Virtual Arena, MMIO, Hardware Math & Dispatch Runtime (M1).
 *
 * Pure C11 implementation (zero ARM-to-C static lifting).
 */
#include "ds_compat.h"
#include "ds_crash.h"
#include "ds_net.h"
#include "ds_os.h"
#include "ds_snd.h"
#include "ds_tp.h"
#include "game_protos.h"

#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#if defined(__APPLE__) || defined(__unix__)
#include <signal.h>
#include <unistd.h>
#endif
#if defined(__APPLE__)
#include <execinfo.h>
#endif

static ds_crash_signal_hook_fn g_crash_hook = NULL;
static char g_last_fatal[512];
#if defined(__APPLE__) || defined(__unix__)
static volatile sig_atomic_t g_in_crash_handler = 0;
#endif

void ds_runtime_set_crash_hook(ds_crash_signal_hook_fn fn) {
    g_crash_hook = fn;
}

void ds_runtime_record_fatal(const char *msg) {
    if (!msg) {
        g_last_fatal[0] = '\0';
        return;
    }
    size_t len = strlen(msg);
    if (len >= sizeof(g_last_fatal)) {
        len = sizeof(g_last_fatal) - 1u;
    }
    memcpy(g_last_fatal, msg, len);
    while (len > 0u && (g_last_fatal[len - 1u] == '\n' || g_last_fatal[len - 1u] == '\r')) {
        len--;
    }
    g_last_fatal[len] = '\0';
}

const char *ds_runtime_last_fatal(void) {
    return g_last_fatal[0] ? g_last_fatal : NULL;
}

static void ds_print_backtrace(void) {
#if defined(__APPLE__)
    void *frames[32];
    int   n = backtrace(frames, 32);
    backtrace_symbols_fd(frames, n, STDERR_FILENO);
#endif
}

#if defined(__APPLE__) || defined(__unix__)
static size_t fmt_append_str(char *buf, size_t cap, size_t pos, const char *s) {
    while (*s && pos + 1u < cap) {
        buf[pos++] = *s++;
    }
    return pos;
}

static size_t fmt_append_dec(char *buf, size_t cap, size_t pos, int v) {
    char tmp[16];
    int n = 0;
    unsigned int u = (v < 0) ? (0u - (unsigned int)v) : (unsigned int)v;
    if (v < 0 && pos + 1u < cap) {
        buf[pos++] = '-';
    }
    do {
        tmp[n++] = (char)('0' + (u % 10u));
        u /= 10u;
    } while (u != 0u && n < (int)sizeof(tmp));
    while (n > 0 && pos + 1u < cap) {
        buf[pos++] = tmp[--n];
    }
    return pos;
}

static size_t fmt_append_ptr_hex(char *buf, size_t cap, size_t pos, const void *ptr) {
    static const char hex[] = "0123456789abcdef";
    uintptr_t v = (uintptr_t)ptr;
    char tmp[24];
    int n = 0;
    pos = fmt_append_str(buf, cap, pos, "0x");
    do {
        tmp[n++] = hex[v & 0xfu];
        v >>= 4;
    } while (v != 0u && n < (int)sizeof(tmp));
    while (n > 0 && pos + 1u < cap) {
        buf[pos++] = tmp[--n];
    }
    return pos;
}

static void ds_crash_handler(int sig, siginfo_t *info, void *uctx) {
    (void)uctx;
    if (g_in_crash_handler) {
        _exit(128 + sig);
    }
    g_in_crash_handler = 1;

    char msg[128];
    size_t n = 0u;
    n = fmt_append_str(msg, sizeof(msg), n, "[lsw2-native] fatal: signal ");
    n = fmt_append_dec(msg, sizeof(msg), n, sig);
    n = fmt_append_str(msg, sizeof(msg), n, " at fault addr ");
    n = fmt_append_ptr_hex(msg, sizeof(msg), n, info ? info->si_addr : NULL);
    n = fmt_append_str(msg, sizeof(msg), n, "\n");
    (void)write(STDERR_FILENO, msg, n);

    ds_print_backtrace();
    if (g_crash_hook != NULL) {
        g_crash_hook(sig, info ? info->si_addr : NULL, g_last_fatal[0] ? g_last_fatal : NULL);
    }
    _exit(128 + sig);
}
#endif

/* --------------------------------------------------------------------------
 * 32-bit NDS Virtual Arena
 * -------------------------------------------------------------------------- */

DsArena  g_ds_mem;
uint8_t *g_ds_main_ram = NULL;
uint8_t *g_ds_itcm     = NULL;
uint8_t *g_ds_dtcm     = NULL;

static int g_arena_initialized = 0;

void ds_arena_init(void) {
    if (g_arena_initialized) {
        return;
    }
    g_ds_mem.main_ram   = (uint8_t *)calloc(1, DS_MAIN_RAM_SIZE);
    g_ds_mem.itcm       = (uint8_t *)calloc(1, DS_ITCM_SIZE);
    g_ds_mem.dtcm       = (uint8_t *)calloc(1, DS_DTCM_SIZE);
    g_ds_mem.sys_ram    = (uint8_t *)calloc(1, DS_SYS_RAM_SIZE);
    g_ds_mem.scratch    = (uint8_t *)calloc(1, DS_SCRATCH_SIZE);
    g_ds_mem.palette    = (uint8_t *)calloc(1, DS_PAL_SIZE);
    g_ds_mem.vram       = (uint8_t *)calloc(1, DS_VRAM_SIZE);
    g_ds_mem.oam        = (uint8_t *)calloc(1, DS_OAM_SIZE);
    g_ds_mem.scratch_sp = DS_SCRATCH_BASE;

    if (!g_ds_mem.main_ram || !g_ds_mem.itcm || !g_ds_mem.dtcm || !g_ds_mem.sys_ram ||
        !g_ds_mem.scratch || !g_ds_mem.palette || !g_ds_mem.vram || !g_ds_mem.oam) {
        const char msg[] = "[lsw2-native] fatal: out of memory initializing NDS arena";
        fprintf(stderr, "%s\n", msg);
        ds_runtime_record_fatal(msg);
        abort();
    }

    g_last_fatal[0]     = '\0';
    g_ds_main_ram       = g_ds_mem.main_ram;
    g_ds_itcm           = g_ds_mem.itcm;
    g_ds_dtcm           = g_ds_mem.dtcm;
    g_arena_initialized = 1;

#if defined(__APPLE__) || defined(__unix__)
    {
        static int handlers_installed = 0;
        if (!handlers_installed) {
            struct sigaction sa;
            memset(&sa, 0, sizeof(sa));
            sa.sa_sigaction = ds_crash_handler;
            sigemptyset(&sa.sa_mask);
            sa.sa_flags = SA_SIGINFO;
            sigaction(SIGSEGV, &sa, NULL);
            sigaction(SIGBUS, &sa, NULL);
            sigaction(SIGABRT, &sa, NULL);
            sigaction(SIGILL, &sa, NULL);
            sigaction(SIGFPE, &sa, NULL);
            sigaction(SIGTRAP, &sa, NULL);
            handlers_installed = 1;
        }
    }
#endif

    ds_mmio_reset();
    ds_fn_table_reset();
    ds_snd_reset();
    ds_tp_reset();
    ds_net_reset();
}

void ds_arena_reset(void) {
    if (!g_arena_initialized) {
        ds_arena_init();
        return;
    }
    g_last_fatal[0] = '\0';
    memset(g_ds_mem.main_ram, 0, DS_MAIN_RAM_SIZE);
    memset(g_ds_mem.itcm, 0, DS_ITCM_SIZE);
    memset(g_ds_mem.dtcm, 0, DS_DTCM_SIZE);
    memset(g_ds_mem.sys_ram, 0, DS_SYS_RAM_SIZE);
    memset(g_ds_mem.scratch, 0, DS_SCRATCH_SIZE);
    memset(g_ds_mem.palette, 0, DS_PAL_SIZE);
    memset(g_ds_mem.vram, 0, DS_VRAM_SIZE);
    memset(g_ds_mem.oam, 0, DS_OAM_SIZE);
    g_ds_mem.scratch_sp = DS_SCRATCH_BASE;
    ds_mmio_reset();
    ds_fn_table_reset();
    ds_snd_reset();
    ds_tp_reset();
    ds_net_reset();
}

void ds_arena_shutdown(void) {
    if (!g_arena_initialized) {
        return;
    }
    free(g_ds_mem.main_ram);
    free(g_ds_mem.itcm);
    free(g_ds_mem.dtcm);
    free(g_ds_mem.sys_ram);
    free(g_ds_mem.scratch);
    free(g_ds_mem.palette);
    free(g_ds_mem.vram);
    free(g_ds_mem.oam);
    memset(&g_ds_mem, 0, sizeof(g_ds_mem));
    g_ds_main_ram       = NULL;
    g_ds_itcm           = NULL;
    g_ds_dtcm           = NULL;
    g_arena_initialized = 0;
}

void *ds_va_to_host(ds_ptr va) {
    if (!g_arena_initialized) {
        ds_arena_init();
    }
    /* Fast path: Main RAM (0x02000000..0x023FFFFF) */
    if (va >= DS_MAIN_RAM_BASE && va < DS_MAIN_RAM_BASE + DS_MAIN_RAM_SIZE) {
        return g_ds_mem.main_ram + (va - DS_MAIN_RAM_BASE);
    }
    /* DTCM (0x027E0000..0x027E3FFF) */
    if (va >= DS_DTCM_BASE && va < DS_DTCM_BASE + DS_DTCM_SIZE) {
        return g_ds_mem.dtcm + (va - DS_DTCM_BASE);
    }
    /* System / Boot shared page (0x027FF000..0x027FFFFF) */
    if (va >= DS_SYS_RAM_BASE && va < DS_SYS_RAM_BASE + DS_SYS_RAM_SIZE) {
        return g_ds_mem.sys_ram + (va - DS_SYS_RAM_BASE);
    }
    /* Native scratch stack (0x03000000..0x0300FFFF) */
    if (va >= DS_SCRATCH_BASE && va < DS_SCRATCH_BASE + DS_SCRATCH_SIZE) {
        return g_ds_mem.scratch + (va - DS_SCRATCH_BASE);
    }
    /* ITCM (0x01FF8000..0x01FFFFFF) and ARM9 low-address ITCM mirror (0x00000000..0x00FFFFFF) */
    if (va >= DS_ITCM_BASE && va < DS_ITCM_BASE + DS_ITCM_SIZE) {
        return g_ds_mem.itcm + (va - DS_ITCM_BASE);
    }
    if (va < 0x01000000u) {
        return g_ds_mem.itcm + (va & (DS_ITCM_SIZE - 1u));
    }
    /* Main RAM mirror (0x02400000..0x027DFFFF -> 4 MiB wrap) */
    if (va >= 0x02400000u && va < DS_DTCM_BASE) {
        return g_ds_mem.main_ram + ((va - DS_MAIN_RAM_BASE) & (DS_MAIN_RAM_SIZE - 1u));
    }
    /* Palette, VRAM, OAM */
    if (va >= DS_PAL_BASE && va < DS_PAL_BASE + DS_PAL_SIZE) {
        return g_ds_mem.palette + (va - DS_PAL_BASE);
    }
    if (va >= DS_VRAM_BASE && va < DS_VRAM_BASE + DS_VRAM_SIZE) {
        return g_ds_mem.vram + (va - DS_VRAM_BASE);
    }
    if (va >= DS_OAM_BASE && va < DS_OAM_BASE + DS_OAM_SIZE) {
        return g_ds_mem.oam + (va - DS_OAM_BASE);
    }

    {
        char msg[128];
        snprintf(msg, sizeof(msg), "[lsw2-native] fatal: ds_va_to_host unmapped address 0x%08x", va);
        fprintf(stderr, "%s\n", msg);
        ds_runtime_record_fatal(msg);
    }
    ds_print_backtrace();
    abort();
}

ds_ptr ds_host_to_va(const void *ptr) {
    if (!ptr || !g_arena_initialized) {
        return 0u;
    }
    const uint8_t *p = (const uint8_t *)ptr;
    if (p >= g_ds_mem.main_ram && p < g_ds_mem.main_ram + DS_MAIN_RAM_SIZE) {
        return DS_MAIN_RAM_BASE + (ds_ptr)(p - g_ds_mem.main_ram);
    }
    if (p >= g_ds_mem.dtcm && p < g_ds_mem.dtcm + DS_DTCM_SIZE) {
        return DS_DTCM_BASE + (ds_ptr)(p - g_ds_mem.dtcm);
    }
    if (p >= g_ds_mem.scratch && p < g_ds_mem.scratch + DS_SCRATCH_SIZE) {
        return DS_SCRATCH_BASE + (ds_ptr)(p - g_ds_mem.scratch);
    }
    if (p >= g_ds_mem.itcm && p < g_ds_mem.itcm + DS_ITCM_SIZE) {
        return DS_ITCM_BASE + (ds_ptr)(p - g_ds_mem.itcm);
    }
    if (p >= g_ds_mem.sys_ram && p < g_ds_mem.sys_ram + DS_SYS_RAM_SIZE) {
        return DS_SYS_RAM_BASE + (ds_ptr)(p - g_ds_mem.sys_ram);
    }
    if (p >= g_ds_mem.palette && p < g_ds_mem.palette + DS_PAL_SIZE) {
        return DS_PAL_BASE + (ds_ptr)(p - g_ds_mem.palette);
    }
    if (p >= g_ds_mem.vram && p < g_ds_mem.vram + DS_VRAM_SIZE) {
        return DS_VRAM_BASE + (ds_ptr)(p - g_ds_mem.vram);
    }
    if (p >= g_ds_mem.oam && p < g_ds_mem.oam + DS_OAM_SIZE) {
        return DS_OAM_BASE + (ds_ptr)(p - g_ds_mem.oam);
    }
    {
        char msg[128];
        snprintf(msg, sizeof(msg), "[lsw2-native] fatal: ds_host_to_va pointer %p outside NDS arena", ptr);
        fprintf(stderr, "%s\n", msg);
        ds_runtime_record_fatal(msg);
    }
    ds_print_backtrace();
    abort();
}

ds_ptr ds_stack_mark(void) {
    if (!g_arena_initialized) {
        ds_arena_init();
    }
    return g_ds_mem.scratch_sp;
}

ds_ptr ds_stack_alloc(u32 size) {
    if (!g_arena_initialized) {
        ds_arena_init();
    }
    u32 aligned = (size + 7u) & ~7u;
    if (aligned == 0u) {
        aligned = 8u;
    }
    if (g_ds_mem.scratch_sp + aligned > DS_SCRATCH_BASE + DS_SCRATCH_SIZE) {
        char msg[128];
        snprintf(msg, sizeof(msg), "[lsw2-native] fatal: DS scratch stack overflow (req=%u)", size);
        fprintf(stderr, "%s\n", msg);
        ds_runtime_record_fatal(msg);
        ds_print_backtrace();
        abort();
    }
    ds_ptr va = g_ds_mem.scratch_sp;
    g_ds_mem.scratch_sp += aligned;
    memset(g_ds_mem.scratch + (va - DS_SCRATCH_BASE), 0, aligned);
    return va;
}

void ds_stack_restore(ds_ptr mark) {
    if (mark < DS_SCRATCH_BASE || mark > DS_SCRATCH_BASE + DS_SCRATCH_SIZE) {
        char msg[128];
        snprintf(msg, sizeof(msg), "[lsw2-native] fatal: invalid ds_stack_restore mark 0x%08x", mark);
        fprintf(stderr, "%s\n", msg);
        ds_runtime_record_fatal(msg);
        ds_print_backtrace();
        abort();
    }
    g_ds_mem.scratch_sp = mark;
}

/* --------------------------------------------------------------------------
 * Bit-Exact NDS Hardware Math Coprocessor (DIV & SQRT)
 * -------------------------------------------------------------------------- */

static void ds_div_compute(s64 num, s64 den, s64 *out_q, s64 *out_r, int *out_div0) {
    if (den == 0) {
        *out_q    = (num < 0) ? 1 : -1;
        *out_r    = num;
        *out_div0 = 1;
        return;
    }
    *out_div0 = 0;
    if (num == INT64_MIN && den == -1) {
        *out_q = INT64_MIN;
        *out_r = 0;
        return;
    }
    *out_q = num / den;
    *out_r = num % den;
}

s32 ds_hw_div32(s32 num, s32 den) {
    s64 q, r;
    int div0;
    ds_div_compute((s64)num, (s64)den, &q, &r, &div0);
    return (s32)q;
}

s32 ds_hw_rem32(s32 num, s32 den) {
    s64 q, r;
    int div0;
    ds_div_compute((s64)num, (s64)den, &q, &r, &div0);
    return (s32)r;
}

s64 ds_hw_div64(s64 num, s64 den) {
    s64 q, r;
    int div0;
    ds_div_compute(num, den, &q, &r, &div0);
    return q;
}

s64 ds_hw_rem64(s64 num, s64 den) {
    s64 q, r;
    int div0;
    ds_div_compute(num, den, &q, &r, &div0);
    return r;
}

u32 ds_hw_sqrt64(u64 x) {
    u64 res = 0;
    u64 bit = 1ull << 62;
    while (bit > x) {
        bit >>= 2;
    }
    while (bit != 0) {
        if (x >= res + bit) {
            x -= res + bit;
            res = (res >> 1) + bit;
        } else {
            res >>= 1;
        }
        bit >>= 2;
    }
    return (u32)res;
}

u32 ds_hw_sqrt32(u32 x) {
    return ds_hw_sqrt64((u64)x);
}

/* --------------------------------------------------------------------------
 * Hardware MMIO Register Window (0x04000000..0x04001FFF)
 * -------------------------------------------------------------------------- */

enum {
    DS_MMIO_BASE = 0x04000000u,
    DS_MMIO_SIZE = 0x00002000u
};

static uint8_t g_mmio_regs[DS_MMIO_SIZE];
static ds_mmio_write_observer_fn g_mmio_write_observer = NULL;

void ds_mmio_set_write_observer(ds_mmio_write_observer_fn fn) {
    g_mmio_write_observer = fn;
}

static u32 mmio_load32_raw(u32 off) {
    u32 v = 0;
    if (off + 4u <= DS_MMIO_SIZE) {
        memcpy(&v, g_mmio_regs + off, 4);
    }
    return v;
}

static void mmio_store32_raw(u32 off, u32 v) {
    if (off + 4u <= DS_MMIO_SIZE) {
        memcpy(g_mmio_regs + off, &v, 4);
    }
}

static void mmio_run_divider(void) {
    u32 cnt  = mmio_load32_raw(0x280u);
    u32 mode = cnt & 3u;
    s64 num;
    s64 den;
    if (mode == 0u) {
        num = (s64)(s32)mmio_load32_raw(0x290u);
    } else {
        u64 lo = (u64)mmio_load32_raw(0x290u);
        u64 hi = (u64)mmio_load32_raw(0x294u);
        num    = (s64)((hi << 32) | lo);
    }
    if (mode >= 2u) {
        u64 lo = (u64)mmio_load32_raw(0x298u);
        u64 hi = (u64)mmio_load32_raw(0x29Cu);
        den    = (s64)((hi << 32) | lo);
    } else {
        den = (s64)(s32)mmio_load32_raw(0x298u);
    }

    s64 q, r;
    int div0;
    ds_div_compute(num, den, &q, &r, &div0);
    if (div0) {
        cnt |= 0x4000u;
    } else {
        cnt &= ~0x4000u;
    }
    cnt &= ~0x8000u; /* not busy */
    mmio_store32_raw(0x280u, cnt);
    mmio_store32_raw(0x2A0u, (u32)(u64)q);
    mmio_store32_raw(0x2A4u, (u32)((u64)q >> 32));
    mmio_store32_raw(0x2A8u, (u32)(u64)r);
    mmio_store32_raw(0x2ACu, (u32)((u64)r >> 32));
}

static void mmio_run_sqrt(void) {
    u32 cnt = mmio_load32_raw(0x2B0u);
    u64 lo  = (u64)mmio_load32_raw(0x2B8u);
    u64 hi  = (u64)mmio_load32_raw(0x2BCu);
    u64 val = (cnt & 1u) ? ((hi << 32) | lo) : lo;
    u32 res = ds_hw_sqrt64(val);
    cnt &= ~0x8000u; /* not busy */
    mmio_store32_raw(0x2B4u, res);
    mmio_store32_raw(0x2B0u, cnt);
}

static void mmio_after_write(u32 addr) {
    if (addr < DS_MMIO_BASE || addr >= DS_MMIO_BASE + DS_MMIO_SIZE) {
        return;
    }
    u32 off  = addr - DS_MMIO_BASE;
    u32 word = off & ~3u;
    if (word == 0x208u) {
        /* REG_IME (0x04000208): NDS hardware latches only bit 0; bits 1..31 read 0.
         * Preserves exact 32-bit writes (e.g. Entry's 0x04000000 store) while
         * ensuring 32-bit reads (func_01ffd2c8 / OS_IrqHandler) observe 0 or 1. */
        u32 ime = mmio_load32_raw(0x208u) & 1u;
        mmio_store32_raw(0x208u, ime);
    } else if (word == 0x280u || (off >= 0x290u && off < 0x2A0u)) {
        mmio_run_divider();
    } else if (word == 0x2B0u || (off >= 0x2B8u && off < 0x2C0u)) {
        mmio_run_sqrt();
    }
}

void ds_mmio_reset(void) {
    memset(g_mmio_regs, 0, sizeof(g_mmio_regs));
    g_mmio_write_observer = NULL;
    /* KEYINPUT default: all buttons released (active-low 0x03FF). */
    g_mmio_regs[0x130u] = 0xFFu;
    g_mmio_regs[0x131u] = 0x03u;
}

u8 ds_mmio_r8(u32 addr) {
    if (addr >= DS_MMIO_BASE && addr < DS_MMIO_BASE + DS_MMIO_SIZE) {
        return g_mmio_regs[addr - DS_MMIO_BASE];
    }
    return 0u;
}

u16 ds_mmio_r16(u32 addr) {
    u16 v = 0u;
    if (addr >= DS_MMIO_BASE && addr + 2u <= DS_MMIO_BASE + DS_MMIO_SIZE) {
        memcpy(&v, g_mmio_regs + (addr - DS_MMIO_BASE), 2);
    }
    return v;
}

u32 ds_mmio_r32(u32 addr) {
    u32 v = 0u;
    if (addr >= DS_MMIO_BASE && addr + 4u <= DS_MMIO_BASE + DS_MMIO_SIZE) {
        memcpy(&v, g_mmio_regs + (addr - DS_MMIO_BASE), 4);
    }
    return v;
}

u64 ds_mmio_r64(u32 addr) {
    u64 v = 0u;
    if (addr >= DS_MMIO_BASE && addr + 8u <= DS_MMIO_BASE + DS_MMIO_SIZE) {
        memcpy(&v, g_mmio_regs + (addr - DS_MMIO_BASE), 8);
    }
    return v;
}

void ds_mmio_w8(u32 addr, u8 val) {
    if (addr >= DS_MMIO_BASE && addr < DS_MMIO_BASE + DS_MMIO_SIZE) {
        g_mmio_regs[addr - DS_MMIO_BASE] = val;
        mmio_after_write(addr);
        if (g_mmio_write_observer != NULL) {
            g_mmio_write_observer(addr, 1u, (u32)val);
        }
    }
}

void ds_mmio_w16(u32 addr, u16 val) {
    if (addr >= DS_MMIO_BASE && addr + 2u <= DS_MMIO_BASE + DS_MMIO_SIZE) {
        memcpy(g_mmio_regs + (addr - DS_MMIO_BASE), &val, 2);
        mmio_after_write(addr);
        if (g_mmio_write_observer != NULL) {
            g_mmio_write_observer(addr, 2u, (u32)val);
        }
    }
}

void ds_mmio_w32(u32 addr, u32 val) {
    if (addr >= DS_MMIO_BASE && addr + 4u <= DS_MMIO_BASE + DS_MMIO_SIZE) {
        memcpy(g_mmio_regs + (addr - DS_MMIO_BASE), &val, 4);
        mmio_after_write(addr);
        if (g_mmio_write_observer != NULL) {
            g_mmio_write_observer(addr, 4u, val);
        }
    }
}

void ds_mmio_w64(u32 addr, u64 val) {
    if (addr >= DS_MMIO_BASE && addr + 8u <= DS_MMIO_BASE + DS_MMIO_SIZE) {
        memcpy(g_mmio_regs + (addr - DS_MMIO_BASE), &val, 8);
        mmio_after_write(addr);
    }
}

/* --------------------------------------------------------------------------
 * Native Function Dispatch Table (ds_ptr -> host fn ptr)
 * -------------------------------------------------------------------------- */

enum {
    DS_FN_TABLE_CAP = 16384u /* power of 2, holds all 4,762+ symbols at <30% load */
};

typedef struct DsFnEntry {
    ds_ptr va;
    void  *fn;
} DsFnEntry;

static DsFnEntry g_fn_table[DS_FN_TABLE_CAP];

static u32 fn_hash(ds_ptr va) {
    u32 x = va >> 1;
    x ^= x >> 16;
    x *= 0x7FEB352Du;
    x ^= x >> 15;
    return x & (DS_FN_TABLE_CAP - 1u);
}

void ds_fn_table_reset(void) {
    memset(g_fn_table, 0, sizeof(g_fn_table));
}

void ds_register_fn(ds_ptr fn_va, void *host_fn) {
    ds_ptr key = fn_va & ~1u;
    if (key == 0u) {
        return;
    }
    u32 idx = fn_hash(key);
    for (u32 probe = 0; probe < DS_FN_TABLE_CAP; probe++) {
        u32 slot = (idx + probe) & (DS_FN_TABLE_CAP - 1u);
        if (g_fn_table[slot].va == 0u || g_fn_table[slot].va == key) {
            g_fn_table[slot].va = key;
            g_fn_table[slot].fn = host_fn;
            return;
        }
    }
    {
        char msg[128];
        snprintf(msg, sizeof(msg), "[lsw2-native] fatal: ds_fn_table full while registering 0x%08x", key);
        fprintf(stderr, "%s\n", msg);
        ds_runtime_record_fatal(msg);
    }
    abort();
}

void *ds_lookup_fn(ds_ptr fn_va) {
    ds_ptr key = fn_va & ~1u;
    if (key != 0u) {
        u32 idx = fn_hash(key);
        for (u32 probe = 0; probe < DS_FN_TABLE_CAP; probe++) {
            u32 slot = (idx + probe) & (DS_FN_TABLE_CAP - 1u);
            if (g_fn_table[slot].va == key) {
                return g_fn_table[slot].fn;
            }
            if (g_fn_table[slot].va == 0u) {
                break;
            }
        }
    }
    {
        char msg[128];
        snprintf(msg, sizeof(msg), "[lsw2-native] fatal: ds_lookup_fn unregistered target 0x%08x", fn_va);
        fprintf(stderr, "%s\n", msg);
        ds_runtime_record_fatal(msg);
    }
    ds_print_backtrace();
    abort();
}

static ds_clock_hook_fn g_clock_hook = NULL;

void ds_os_set_clock_hook(ds_clock_hook_fn fn) {
    g_clock_hook = fn;
}

ds_clock_hook_fn ds_os_get_clock_hook(void) {
    return g_clock_hook;
}

void ds_os_advance_clock(u32 cycles) {
    if (g_clock_hook != NULL && cycles != 0u) {
        g_clock_hook(cycles);
    }
}
