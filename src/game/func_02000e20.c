/* Pure native C11 implementation of func_02000e20 (0x02000e20, 16-tap s16 FIR filter). */
#include "ds_compat.h"
#include "game_protos.h"

static inline s32 fir16_qadd(s32 rm, s32 rn) {
    s64 sum = (s64)rm + (s64)rn;
    if (sum > (s64)INT32_MAX) {
        return INT32_MAX;
    }
    if (sum < (s64)INT32_MIN) {
        return INT32_MIN;
    }
    return (s32)sum;
}

static inline s32 fir16_qdadd(s32 rm, s32 rn) {
    s64 d = (s64)rn * 2;
    s32 sat_rn = (d > (s64)INT32_MAX) ? INT32_MAX
               : ((d < (s64)INT32_MIN) ? INT32_MIN : (s32)d);
    return fir16_qadd(rm, sat_rn);
}

static inline s16 fir16_scale_sat(s32 acc) {
    s32 t = fir16_qdadd(acc, acc);
    t = fir16_qadd(t, acc);
    return (s16)((u32)t >> 16);
}

/* Note: ABI arg0 (r0) is input source pointer, arg1 (r1) is output destination pointer. */
void func_02000e20(ds_ptr src_va, ds_ptr dst_va, u32 len, ds_ptr coeff_va, ds_ptr hist_va) {
    const s16 *src = DS_PTR(const s16, src_va);
    s16 *dst = DS_PTR(s16, dst_va);
    const s16 *coeff = DS_PTR(const s16, coeff_va);
    const s16 *hist = (hist_va != 0u) ? DS_PTR(const s16, hist_va) : NULL;
    s16 buf[32];
    u32 head_len;
    u32 k;
    s32 n;

    if (len == 0u) {
        return;
    }

    for (k = 0u; k < 16u; k++) {
        buf[k] = (hist != NULL) ? hist[k] : (s16)0;
    }
    head_len = (len < 16u) ? len : 16u;
    for (k = 0u; k < head_len; k++) {
        buf[16u + k] = src[k];
    }
    for (k = head_len; k < 16u; k++) {
        buf[16u + k] = (s16)0;
    }

    /* Iterate backwards so src == dst in-place filtering never clobbers unread taps. */
    for (n = (s32)len - 1; n >= 16; n--) {
        u32 acc = 0u;
        for (k = 0u; k < 16u; k++) {
            acc += (u32)((s32)src[(u32)n - k] * (s32)coeff[k]);
        }
        dst[n] = fir16_scale_sat((s32)acc);
    }

    n = (s32)head_len - 1;
    for (; n >= 0; n--) {
        u32 acc = 0u;
        for (k = 0u; k < 16u; k++) {
            acc += (u32)((s32)buf[16 + n - (s32)k] * (s32)coeff[k]);
        }
        dst[n] = fir16_scale_sat((s32)acc);
    }
}
