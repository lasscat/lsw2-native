/*
 * lsw2-native: Core NitroSDK OS, IRQ, Tick, Context, RTC & PM Host Hooks (M4.3a).
 *
 * Host/test configuration APIs for deterministic tick, RTC, VBlank, and
 * termination hooks alongside the pure C11 OS_* / CP_* / RTC_* / PM_* HLE.
 */
#ifndef LSW2_DS_OS_H
#define LSW2_DS_OS_H

#include "ds_types.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef void (*ds_vblank_hook_fn)(void);
typedef void (*ds_terminate_hook_fn)(void);
typedef void (*ds_clock_hook_fn)(u32 cycles);

void ds_os_reset(void);
void ds_os_set_vblank_hook(ds_vblank_hook_fn fn);
/* A platform clock advances by cycles, or waits for the next VBlank at zero. */
void ds_os_set_clock_hook(ds_clock_hook_fn fn);
ds_clock_hook_fn ds_os_get_clock_hook(void);
void ds_os_advance_clock(u32 cycles);
void ds_os_set_terminate_hook(ds_terminate_hook_fn fn);
void ds_os_set_fixed_tick(int enabled, u64 tick_val);
void ds_os_advance_tick(u64 delta);
void ds_os_set_fixed_rtc(int enabled,
                         s32 year,
                         s32 month,
                         s32 day,
                         s32 week,
                         s32 hour,
                         s32 minute,
                         s32 second);
int ds_os_poweroff_requested(void);

#ifdef __cplusplus
}
#endif

#endif /* LSW2_DS_OS_H */
