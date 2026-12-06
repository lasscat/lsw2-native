/*
 * lsw2-native: Pure C11 NitroSDK Core OS, IRQ, Tick, Alarm, Cache, CP, RTC & PM HLE (M4.3a).
 *
 * Verified against USA ARM9 objects and ../lsw2-cpp/src/auto/:
 *   - OS_* (16) + 3 unnamed (func_020cdf48, func_020cdf5c, func_020ce878)
 *   - DC_* (3), CP_SaveContext / CPi_RestoreContext (2)
 *   - RTC_* (4) + func_020d4480 (1)
 *   - PM_ForceToPowerOff (1) + func_020d403c (1)
 */
#include "ds_compat.h"
#include "ds_net.h"
#include "ds_os.h"
#include "game_protos.h"

#include <stdlib.h>
#include <string.h>
#include <time.h>

enum {
    DS_SYS_VBLANK_COUNT   = 0x027FFC3Cu,
    DS_SYS_NVRAM_USERINFO = 0x027FFC80u,
    DS_SYS_ARENA_LO_TABLE = 0x027FFDA0u,
    DS_SYS_ARENA_HI_TABLE = 0x027FFDC4u,
    DS_SYS_SPINLOCK_LO    = 0x027FFFB0u,
    DS_SYS_SPINLOCK_HI    = 0x027FFFB4u,

    DS_REG_TM0CNT_L = 0x04000100u,
    DS_REG_TM0CNT_H = 0x04000102u,

    /* Hardware tick frequency on NDS: 33513982 Hz / 64 = 523655.96875 Hz */
    DS_TICK_PER_SEC_NUM = 523656ull,
    DS_NSEC_PER_SEC     = 1000000000ull
};

static u32                  g_cpsr_irq_dis       = 0u;
static ds_vblank_hook_fn    g_vblank_hook        = NULL;
static ds_terminate_hook_fn g_terminate_hook     = NULL;
static int                  g_tick_started       = 0;
static struct timespec      g_tick_start;
static u64                  g_tick_offset        = 0ull;
static int                  g_fixed_tick_enabled = 0;
static u64                  g_fixed_tick_val     = 0ull;
static int                  g_poweroff_requested = 0;

static int g_fixed_rtc_enabled = 0;
static s32 g_fixed_rtc_year    = 0;
static s32 g_fixed_rtc_month   = 1;
static s32 g_fixed_rtc_day     = 1;
static s32 g_fixed_rtc_week    = 0;
static s32 g_fixed_rtc_hour    = 0;
static s32 g_fixed_rtc_minute  = 0;
static s32 g_fixed_rtc_second  = 0;

void ds_os_reset(void) {
    g_cpsr_irq_dis       = 0u;
    g_vblank_hook        = NULL;
    ds_os_set_clock_hook(NULL);
    g_terminate_hook     = NULL;
    g_tick_started       = 0;
    memset(&g_tick_start, 0, sizeof(g_tick_start));
    g_tick_offset        = 0ull;
    g_fixed_tick_enabled = 0;
    g_fixed_tick_val     = 0ull;
    g_poweroff_requested = 0;
    g_fixed_rtc_enabled  = 0;
    g_fixed_rtc_year     = 0;
    g_fixed_rtc_month    = 1;
    g_fixed_rtc_day      = 1;
    g_fixed_rtc_week     = 0;
    g_fixed_rtc_hour     = 0;
    g_fixed_rtc_minute   = 0;
    g_fixed_rtc_second   = 0;
}

void ds_os_set_vblank_hook(ds_vblank_hook_fn fn) {
    g_vblank_hook = fn;
}

void ds_os_set_terminate_hook(ds_terminate_hook_fn fn) {
    g_terminate_hook = fn;
}

void ds_os_set_fixed_tick(int enabled, u64 tick_val) {
    g_fixed_tick_enabled = enabled ? 1 : 0;
    g_fixed_tick_val     = tick_val;
}

void ds_os_advance_tick(u64 delta) {
    if (g_fixed_tick_enabled) {
        g_fixed_tick_val += delta;
    } else {
        g_tick_offset += delta;
    }
}

void ds_os_set_fixed_rtc(int enabled,
                         s32 year,
                         s32 month,
                         s32 day,
                         s32 week,
                         s32 hour,
                         s32 minute,
                         s32 second) {
    g_fixed_rtc_enabled = enabled ? 1 : 0;
    g_fixed_rtc_year    = year;
    g_fixed_rtc_month   = month;
    g_fixed_rtc_day     = day;
    g_fixed_rtc_week    = week;
    g_fixed_rtc_hour    = hour;
    g_fixed_rtc_minute  = minute;
    g_fixed_rtc_second  = second;
}

int ds_os_poweroff_requested(void) {
    return g_poweroff_requested;
}

/* --------------------------------------------------------------------------
 * CPSR Interrupt Flag & IRQ Controller
 * -------------------------------------------------------------------------- */

u32 OS_EnableInterrupts(void) {
    u32 prev       = g_cpsr_irq_dis;
    g_cpsr_irq_dis = 0u;
    return prev;
}

u32 OS_DisableInterrupts(void) {
    u32 prev       = g_cpsr_irq_dis;
    g_cpsr_irq_dis = 0x80u;
    return prev;
}

u32 OS_RestoreInterrupts(u32 state) {
    u32 prev       = g_cpsr_irq_dis;
    g_cpsr_irq_dis = state & 0x80u;
    return prev;
}

u32 OS_EnableIrqMask(u32 mask) {
    u16 ime = DS_MMIO_R16(DS_REG_IME);
    DS_MMIO_W16(DS_REG_IME, 0u);
    u32 prev = DS_MMIO_R32(DS_REG_IE);
    DS_MMIO_W32(DS_REG_IE, prev | mask);
    DS_MMIO_W16(DS_REG_IME, ime);
    return prev;
}

u32 OS_DisableIrqMask(u32 mask) {
    u16 ime = DS_MMIO_R16(DS_REG_IME);
    DS_MMIO_W16(DS_REG_IME, 0u);
    u32 prev = DS_MMIO_R32(DS_REG_IE);
    DS_MMIO_W32(DS_REG_IE, prev & ~mask);
    DS_MMIO_W16(DS_REG_IME, ime);
    return prev;
}

void OS_SetIrqFunction(u32 irq_bit, ds_ptr fn_va) {
    ds_ptr irq_table = DS_ADDR(OS_IRQTable);
    ds_ptr cb_base   = DS_ADDR(OSi_IrqCallbackInfo);

    for (u32 i = 0u; i < 22u; i++, irq_bit >>= 1) {
        if ((irq_bit & 1u) == 0u) {
            continue;
        }
        ds_ptr info_va = 0u;
        if (i >= 8u && i <= 11u) {
            info_va = cb_base + (i - 8u) * 12u;
        } else if (i >= 3u && i <= 6u) {
            info_va = cb_base + (i + 1u) * 12u;
        } else {
            DS_PTR(ds_ptr, irq_table)[i] = fn_va;
        }
        if (info_va != 0u) {
            DS_FIELD_W(ds_ptr, info_va, 0u, fn_va);
            DS_FIELD_W(u32, info_va, 4u, 1u);
            DS_FIELD_W(ds_ptr, info_va, 8u, 0u);
        }
    }
}

/* --------------------------------------------------------------------------
 * OS Initialization & Arena Bounds
 * -------------------------------------------------------------------------- */

void OS_Init(void) {
    static const u32 k_arena_lo[9] = {
        0x0211EFA0u, /* 0: Main ARM9 */
        0x00000000u, /* 1: Main Sub */
        0x00000000u, /* 2: Main Ex (retail) */
        0x01FFD5C0u, /* 3: ITCM */
        0x027E0EA0u, /* 4: DTCM */
        0x027FF000u, /* 5: Shared */
        0x037F8000u, /* 6: WRAM Main */
        0x00000000u,
        0x00000000u
    };
    static const u32 k_arena_hi[9] = {
        0x023E0000u, /* 0: Main ARM9 */
        0x00000000u, /* 1: Main Sub */
        0x00000000u, /* 2: Main Ex (retail) */
        0x02000000u, /* 3: ITCM */
        0x027E2780u, /* 4: DTCM (0x027E3F80 - 0x800 irq - 0x1000 sys stack) */
        0x027FF680u, /* 5: Shared */
        0x037F8000u, /* 6: WRAM Main */
        0x00000000u,
        0x00000000u
    };

    for (u32 i = 0u; i < 9u; i++) {
        *DS_PTR(u32, DS_SYS_ARENA_LO_TABLE + i * 4u) = k_arena_lo[i];
        *DS_PTR(u32, DS_SYS_ARENA_HI_TABLE + i * 4u) = k_arena_hi[i];
    }

    DS_FIELD_W(s32, DS_ADDR(OSi_Initialized), 0u, 1);

    /* OS_InitException calls OS_GetConsoleType, which stores this at 0x020CD8C8,
     * and sets the hardware/DTCM exception vector at 0x027FFD9C. */
    DS_GLOBAL(u32, data_02101550) = 0x82000001u;
    *DS_PTR(ds_ptr, 0x027FFD9Cu)  = 0x020CE458u;

    DS_FIELD_W(ds_ptr, DS_ADDR(OSi_IrqThreadQueue), 0u, 0u);
    DS_FIELD_W(ds_ptr, DS_ADDR(OSi_IrqThreadQueue), 4u, 0u);

    /* OS_InitThread (0x020CD140): launcher + idle threads and thread list. */
    ds_ptr sw_cb = DS_ADDR(OSi_SystemCallbackInSwitchThread);
    if (DS_FIELD_R(u32, sw_cb, 0x0Cu) == 0u) {
        ds_ptr thread_info = DS_ADDR(OSi_ThreadInfo);
        ds_ptr launcher    = DS_ADDR(OSi_LauncherThread);
        ds_ptr idle        = DS_ADDR(OSi_IdleThread);

        DS_FIELD_W(ds_ptr, sw_cb, 0x08u, thread_info + 4u);
        DS_FIELD_W(u32, sw_cb, 0x0Cu, 1u);
        DS_FIELD_W(u32, sw_cb, 0x20u, 1u);

        DS_FIELD_W(u16, thread_info, 0x00u, 0u);
        DS_FIELD_W(u16, thread_info, 0x02u, 0u);
        DS_FIELD_W(ds_ptr, thread_info, 0x04u, launcher);
        DS_FIELD_W(ds_ptr, thread_info, 0x08u, launcher);
        DS_FIELD_W(ds_ptr, thread_info, 0x0Cu, 0u);
        *DS_PTR(ds_ptr, 0x027FFFA0u) = thread_info;

        DS_FIELD_W(u32, launcher, 0x64u, 1u);
        DS_FIELD_W(ds_ptr, launcher, 0x68u, idle);
        DS_FIELD_W(u32, launcher, 0x6Cu, 0u);
        DS_FIELD_W(u32, launcher, 0x70u, 16u);
        DS_FIELD_W(ds_ptr, launcher, 0x74u, 0u);
        DS_FIELD_W(ds_ptr, launcher, 0x90u, 0x027E2780u);
        DS_FIELD_W(ds_ptr, launcher, 0x94u, 0x027E3780u);
        DS_FIELD_W(u32, launcher, 0x98u, 0u);
        DS_FIELD_W(u32, launcher, 0x9Cu, 0u);
        DS_FIELD_W(u32, launcher, 0xA0u, 0u);
        *DS_PTR(u32, 0x027E377Cu) = 0xFDDB597Du;
        *DS_PTR(u32, 0x027E2780u) = 0x7BF9DD5Bu;

        memset(DS_PTR(u8, idle), 0, 0xB8u);
        DS_FIELD_W(u32, idle, 0x00u, 0x1Fu);
        DS_FIELD_W(ds_ptr, idle, 0x38u, 0x02115658u);
        DS_FIELD_W(ds_ptr, idle, 0x3Cu, 0x020CD384u);
        DS_FIELD_W(ds_ptr, idle, 0x40u, 0x020CD740u);
        DS_FIELD_W(ds_ptr, idle, 0x44u, 0x0211569Cu);
        DS_FIELD_W(u32, idle, 0x64u, 1u);
        DS_FIELD_W(ds_ptr, idle, 0x68u, 0u);
        DS_FIELD_W(u32, idle, 0x6Cu, 1u);
        DS_FIELD_W(u32, idle, 0x70u, 32u);
        DS_FIELD_W(ds_ptr, idle, 0x90u, 0x021155D8u);
        DS_FIELD_W(ds_ptr, idle, 0x94u, 0x021156A0u);
        *DS_PTR(u32, 0x0211569Cu) = 0xFDDB597Du;
        *DS_PTR(u32, 0x021155D8u) = 0x7BF9DD5Bu;
    }

    /* OS_InitVAlarm, OS_InitReset, and PXI_InitFifo static initialization flags. */
    DS_FIELD_W(u16, DS_ADDR(OSi_UseVAlarm), 0u, 1u);
    DS_FIELD_W(u16, DS_ADDR(OSi_IsResetOccurred), 2u, 1u);
    DS_GLOBAL(u16, FifoCtrlInit) = 1u;
    DS_PTR(ds_ptr, DS_ADDR(OS_IRQTable))[18] = 0x020D1338u;

    if (DS_GLOBAL(u32, data_02115420) == 0u) {
        /* OS_InitLock initializes the ARM9 allocation bitmap at 0x020CCC1C. */
        DS_GLOBAL(u32, data_02115420) = 1u;
        *DS_PTR(u32, DS_SYS_SPINLOCK_LO) = 0xFFFFFFFFu;
        *DS_PTR(u32, DS_SYS_SPINLOCK_HI) = 0xFFFF0000u;
        MIi_CpuClear32(0u, DS_SYS_SPINLOCK_LO + 0x10u, 0x28u);
        DS_MMIO_W16(0x04000204u, DS_MMIO_R16(0x04000204u) | 0x0880u);
        *DS_PTR(u32, 0x027FFFF0u) = 0x7Fu;
        *DS_PTR(u16, 0x027FFFF4u) = 0x7Fu;
    }
    /* CTRDGi_InitCommon reserves the cartridge-interface lock during OS_Init. */
    if (DS_FIELD_R(u16, DS_ADDR(CTRDGi_EnableFlag), 6u) == 0u) {
        DS_FIELD_W(u16, DS_ADDR(CTRDGi_EnableFlag), 6u, (u16)func_020ccec8());
    }
}

s32 func_020cdf48(s32 id) {
    return *DS_PTR(s32, DS_SYS_ARENA_HI_TABLE + (u32)id * 4u);
}

s32 func_020cdf5c(s32 id) {
    return *DS_PTR(s32, DS_SYS_ARENA_LO_TABLE + (u32)id * 4u);
}

/* --------------------------------------------------------------------------
 * Tick, Alarm, SpinWait, Halt, VBlank & Terminate
 * -------------------------------------------------------------------------- */

void OS_InitTick(void) {
    if (DS_FIELD_R(u16, DS_ADDR(OSi_UseTick), 0u) != 0u) {
        return;
    }
    DS_FIELD_W(u16, DS_ADDR(OSi_UseTick), 0u, 1u);
    DS_FIELD_W(u16, DS_ADDR(OSi_UseTick), 2u, 0u);
    DS_FIELD_W(s32, DS_ADDR(OSi_UseTick), 4u, 0);
    DS_FIELD_W(u64, DS_ADDR(OSi_UseTick), 8u, 0ull);

    DS_MMIO_W16(DS_REG_TM0CNT_H, 0u);
    DS_MMIO_W16(DS_REG_TM0CNT_L, 0u);
    DS_MMIO_W16(DS_REG_TM0CNT_H, 0x00C1u);

    OS_SetIrqFunction(8u, DS_ADDR(OSi_CountUpTick));
    OS_EnableIrqMask(8u);

    timespec_get(&g_tick_start, TIME_UTC);
    g_tick_started = 1;
}

u64 OS_GetTick(void) {
    u64 tick;
    if (g_fixed_tick_enabled) {
        tick = g_fixed_tick_val;
    } else {
        struct timespec now;
        if (!g_tick_started) {
            timespec_get(&g_tick_start, TIME_UTC);
            g_tick_started = 1;
        }
        timespec_get(&now, TIME_UTC);
        s64 dsec  = (s64)now.tv_sec - (s64)g_tick_start.tv_sec;
        s64 dnsec = (s64)now.tv_nsec - (s64)g_tick_start.tv_nsec;
        if (dnsec < 0) {
            dsec -= 1;
            dnsec += (s64)DS_NSEC_PER_SEC;
        }
        if (dsec < 0) {
            dsec  = 0;
            dnsec = 0;
        }
        u64 elapsed = (u64)dsec * DS_TICK_PER_SEC_NUM +
                      ((u64)dnsec * DS_TICK_PER_SEC_NUM) / DS_NSEC_PER_SEC;
        tick = elapsed + g_tick_offset;
    }

    DS_MMIO_W16(DS_REG_TM0CNT_L, (u16)(tick & 0xFFFFu));
    DS_FIELD_W(u64, DS_ADDR(OSi_UseTick), 8u, (tick >> 16) & 0xFFFFFFFFFFFFull);
    return tick;
}

void OS_InitAlarm(void) {
    if (DS_FIELD_R(u16, DS_ADDR(OSi_UseAlarm), 0u) != 0u) {
        return;
    }
    DS_FIELD_W(u16, DS_ADDR(OSi_UseAlarm), 0u, 1u);
    DS_FIELD_W(ds_ptr, DS_ADDR(OSi_UseAlarm), 4u, 0u);
    DS_FIELD_W(ds_ptr, DS_ADDR(OSi_UseAlarm), 8u, 0u);
    OS_DisableIrqMask(0x10u);
}

void OS_SpinWait(u32 cycles) {
    ds_os_advance_clock(cycles);
    if (!g_fixed_tick_enabled) {
        g_tick_offset += (u64)(cycles >> 6);
    }
    ds_net_poll();
}

s32 OS_Halt(void) {
    ds_clock_hook_fn clock_hook = ds_os_get_clock_hook();
    ds_net_poll();
    if (clock_hook != NULL) {
        clock_hook(0);
    }
    if (g_vblank_hook != NULL) {
        g_vblank_hook();
    }
    return 0;
}

void func_020ce878(void) {
    ds_clock_hook_fn clock_hook = ds_os_get_clock_hook();
    if (clock_hook == NULL) {
        u32 vcount = *DS_PTR(u32, DS_SYS_VBLANK_COUNT);
        *DS_PTR(u32, DS_SYS_VBLANK_COUNT) = vcount + 1u;
    }
    ds_net_poll();
    if (clock_hook != NULL) {
        clock_hook(0);
    }
    if (g_vblank_hook != NULL) {
        g_vblank_hook();
    }
}

void OS_Terminate(void) {
    if (g_terminate_hook != NULL) {
        g_terminate_hook();
        return;
    }
    exit(0);
}

/* --------------------------------------------------------------------------
 * Owner Info (NVRAM Personal Data)
 * -------------------------------------------------------------------------- */

void OS_GetOwnerInfo(ds_ptr info_va) {
    const u8 *ncd = DS_PTR(const u8, DS_SYS_NVRAM_USERINFO);
    u8       *out = DS_PTR(u8, info_va);

    u16 option = 0u;
    memcpy(&option, ncd + 0x64u, 2u);

    out[0x00u] = (u8)(option & 7u);      /* language */
    out[0x01u] = (u8)(ncd[0x02u] & 0xFu); /* favoriteColour */
    out[0x02u] = ncd[0x03u];              /* birthday.month */
    out[0x03u] = ncd[0x04u];              /* birthday.day */

    memcpy(out + 0x04u, ncd + 0x06u, 10u * 2u); /* nickName[10] */
    u16 nick_len = (u16)ncd[0x1Au];
    memcpy(out + 0x18u, &nick_len, 2u);

    memcpy(out + 0x1Au, ncd + 0x1Cu, 26u * 2u); /* comment[26] */
    u16 comment_len = (u16)ncd[0x50u];
    memcpy(out + 0x4Eu, &comment_len, 2u);
}

/* --------------------------------------------------------------------------
 * Coprocessor Context, Thread Context & Data Cache
 * -------------------------------------------------------------------------- */

void CP_SaveContext(ds_ptr ctx_va) {
    DS_FIELD_W(u64, ctx_va, 0x00u, DS_MMIO_R64(DS_REG_DIV_NUMER));
    DS_FIELD_W(u64, ctx_va, 0x08u, DS_MMIO_R64(DS_REG_DIV_DENOM));
    DS_FIELD_W(u64, ctx_va, 0x10u, DS_MMIO_R64(DS_REG_SQRT_PARAM));
    DS_FIELD_W(u16, ctx_va, 0x18u, (u16)(DS_MMIO_R16(DS_REG_DIVCNT) & 3u));
    DS_FIELD_W(u16, ctx_va, 0x1Au, (u16)(DS_MMIO_R16(DS_REG_SQRTCNT) & 1u));
}

void CPi_RestoreContext(ds_ptr ctx_va) {
    u64 div_num  = DS_FIELD_R(u64, ctx_va, 0x00u);
    u64 div_den  = DS_FIELD_R(u64, ctx_va, 0x08u);
    u64 sqrt_par = DS_FIELD_R(u64, ctx_va, 0x10u);
    u16 div_mode = DS_FIELD_R(u16, ctx_va, 0x18u);
    u16 sq_mode  = DS_FIELD_R(u16, ctx_va, 0x1Au);

    DS_MMIO_W32(DS_REG_DIV_NUMER + 0u, (u32)div_num);
    DS_MMIO_W32(DS_REG_DIV_NUMER + 4u, (u32)(div_num >> 32));
    DS_MMIO_W32(DS_REG_DIV_DENOM + 0u, (u32)div_den);
    DS_MMIO_W32(DS_REG_DIV_DENOM + 4u, (u32)(div_den >> 32));
    DS_MMIO_W16(DS_REG_DIVCNT, div_mode);

    DS_MMIO_W32(DS_REG_SQRT_PARAM + 0u, (u32)sqrt_par);
    DS_MMIO_W32(DS_REG_SQRT_PARAM + 4u, (u32)(sqrt_par >> 32));
    DS_MMIO_W16(DS_REG_SQRTCNT, sq_mode);
}

s32 OS_SaveContext(ds_ptr ctx_va) {
    if (ctx_va != 0u) {
        DS_FIELD_W(u32, ctx_va, 0u, g_cpsr_irq_dis);
    }
    return 0;
}

void OS_LoadContext(ds_ptr ctx_va) {
    if (ctx_va != 0u) {
        g_cpsr_irq_dis = DS_FIELD_R(u32, ctx_va, 0u) & 0x80u;
    }
}

void DC_InvalidateRange(ds_ptr start, u32 size) {
    DS_UNUSED(start);
    DS_UNUSED(size);
}

void DC_StoreRange(ds_ptr start, u32 size) {
    DS_UNUSED(start);
    DS_UNUSED(size);
}

void DC_FlushRange(ds_ptr start, u32 size) {
    DS_UNUSED(start);
    if (size >= 256u) {
        ds_os_advance_clock(size);
    }
}

/* --------------------------------------------------------------------------
 * Real-Time Clock & Power Management
 * -------------------------------------------------------------------------- */

static void rtc_fill(ds_ptr date_va, ds_ptr time_va) {
    s32 year, month, day, week, hour, minute, second;

    if (g_fixed_rtc_enabled) {
        year   = g_fixed_rtc_year;
        month  = g_fixed_rtc_month;
        day    = g_fixed_rtc_day;
        week   = g_fixed_rtc_week;
        hour   = g_fixed_rtc_hour;
        minute = g_fixed_rtc_minute;
        second = g_fixed_rtc_second;
    } else {
        time_t     now = time(NULL);
        struct tm *lt  = localtime(&now);
        if (lt != NULL) {
            s32 y  = (lt->tm_year >= 100) ? (lt->tm_year - 100) : 0;
            year   = (y > 99) ? 99 : y;
            month  = lt->tm_mon + 1;
            day    = lt->tm_mday;
            week   = lt->tm_wday;
            hour   = lt->tm_hour;
            minute = lt->tm_min;
            second = lt->tm_sec;
        } else {
            year   = 0;
            month  = 1;
            day    = 1;
            week   = 0;
            hour   = 0;
            minute = 0;
            second = 0;
        }
    }

    if (date_va != 0u) {
        DS_FIELD_W(s32, date_va, 0x00u, year);
        DS_FIELD_W(s32, date_va, 0x04u, month);
        DS_FIELD_W(s32, date_va, 0x08u, day);
        DS_FIELD_W(s32, date_va, 0x0Cu, week);
    }
    if (time_va != 0u) {
        DS_FIELD_W(s32, time_va, 0x00u, hour);
        DS_FIELD_W(s32, time_va, 0x04u, minute);
        DS_FIELD_W(s32, time_va, 0x08u, second);
    }
}

void RTC_Init(void) {
    ds_ptr bss = DS_ADDR(RTCi_Bss);
    DS_FIELD_W(u16, bss, 0x00u, 1u);
    DS_FIELD_W(s32, bss, 0x04u, 0);
    DS_FIELD_W(s32, bss, 0x08u, 0);
    DS_FIELD_W(s32, bss, 0x0Cu, 0);
    DS_FIELD_W(s32, bss, 0x10u, 0);
    DS_FIELD_W(s32, bss, 0x20u, 0);
    DS_FIELD_W(s32, bss, 0x24u, 0);
}

s32 RTC_GetTime(s32 time_va) {
    rtc_fill(0u, (ds_ptr)time_va);
    DS_FIELD_W(s32, DS_ADDR(RTCi_Bss), 0x24u, 0);
    return 0;
}

s32 func_020d4480(s32 date_va) {
    rtc_fill((ds_ptr)date_va, 0u);
    DS_FIELD_W(s32, DS_ADDR(RTCi_Bss), 0x24u, 0);
    return 0;
}

s32 RTC_GetDateTime(s32 date_va, s32 time_va) {
    rtc_fill((ds_ptr)date_va, (ds_ptr)time_va);
    DS_FIELD_W(s32, DS_ADDR(RTCi_Bss), 0x24u, 0);
    return 0;
}

s32 RTC_GetDateTimeAsync(s32 date_va, s32 time_va, s32 cb_va, s32 arg) {
    rtc_fill((ds_ptr)date_va, (ds_ptr)time_va);
    DS_FIELD_W(s32, DS_ADDR(RTCi_Bss), 0x24u, 0);
    if (cb_va != 0) {
        DS_ICALL((ds_ptr)cb_va, void (*)(s32, ds_ptr), 0, (ds_ptr)arg);
    }
    return 0;
}

s32 PM_ForceToPowerOff(void) {
    g_poweroff_requested = 1;
    return 0;
}

void func_020d403c(u32 trigger, u16 logic, u16 keys) {
    DS_UNUSED(trigger);
    DS_UNUSED(logic);
    DS_UNUSED(keys);
}
