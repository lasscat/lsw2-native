/* Converted from lsw2-cpp (func_0209cf60) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    u8 pad0[0x64];
    s32 min[4];   /* 0x64 */
    s32 max[4];   /* 0x74 */
    s32 avg[4];   /* 0x84 */
    u16 count[4]; /* 0x94 */
    s32 last[4];  /* 0x9c */} Stats;

static inline ds_ptr clock_ptr(void) {
    return DS_ADDR(data_02109258);
}

/* Per-slot timing statistics: the time since the slot's previous sample
 * (64-bit difference) updates the minimum, maximum and running mean,
 * then the sample count is bumped and the current time stored. */
void func_0209cf60(ds_ptr s_va, u8 i) {
    Stats *s = (s_va != 0u) ? DS_PTR(Stats, s_va) : NULL;
    // FAKE: global address held in a local; keeps DS_ADDR(data_02109258) in r4 across the _ll_sdiv call, so the
    // final *clock re-read is ldr r0,[r4] (forms without the local judge 17-20)
    ds_ptr clock = clock_ptr();
    s32 now      = *DS_PTR(s32, clock);
    s64 elapsed;
    s32 total;

    elapsed = (s64) now - s->last[i];
    if (elapsed < s->min[i]) {
        s->min[i] = elapsed;
    }
    elapsed = (s64) now - s->last[i];
    if (s->max[i] < elapsed) {
        s->max[i] = elapsed;
    }
    total     = s->avg[i] * s->count[i];
    elapsed   = (s64) now - s->last[i];
    s->avg[i] = (total + elapsed) / (s->count[i] + 1);
    s->count[i]++;
    s->last[i] = *DS_PTR(s32, clock);
}
