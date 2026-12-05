/* Pure native C11 implementation of func_02001084 (0x02001084, 16-tap s8 FIR filter). */
#include "ds_compat.h"
#include "game_protos.h"

static inline s32 fir8_qadd(s32 rm, s32 rn) {
    s64 sum = (s64)rm + (s64)rn;
    if (sum > (s64)INT32_MAX) {
        return INT32_MAX;
    }
    if (sum < (s64)INT32_MIN) {
        return INT32_MIN;
    }
    return (s32)sum;
}

static inline s32 fir8_qdadd(s32 rm, s32 rn) {
    s64 d = (s64)rn * 2;
    s32 sat_rn = (d > (s64)INT32_MAX) ? INT32_MAX
               : ((d < (s64)INT32_MIN) ? INT32_MIN : (s32)d);
    return fir8_qadd(rm, sat_rn);
}

/* Note: ABI arg0 (r0) is input source pointer, arg1 (r1) is output destination pointer. */
void func_02001084(ds_ptr src_va, ds_ptr dst_va, u32 len, ds_ptr coeff_va, ds_ptr hist_va) {
    const s8 *src = DS_PTR(const s8, src_va);
    s8 *dst = DS_PTR(s8, dst_va);
    const s16 *coeff = DS_PTR(const s16, coeff_va);
    const s8 *hist = (hist_va != 0u) ? DS_PTR(const s8, hist_va) : NULL;
    s8 buf[32];
    u32 head_len;
    u32 rem;
    u32 k;
    s32 n;

    if (len == 0u) {
        return;
    }

    for (k = 0u; k < 16u; k++) {
        buf[k] = (hist != NULL) ? hist[k] : (s8)0;
    }
    head_len = (len < 16u) ? len : 16u;
    for (k = 0u; k < head_len; k++) {
        buf[16u + k] = src[k];
    }
    for (k = head_len; k < 16u; k++) {
        buf[16u + k] = (s8)0;
    }

    /* Tail samples while (rem & 3) != 0 matching L_020012e0. */
    rem = len;
    while ((rem & 3u) != 0u) {
        s32 idx = (s32)(rem - 1u);
        u32 acc = 0u;
        s32 val;
        for (k = 0u; k < 16u; k++) {
            s32 sample = (idx - (s32)k >= 16) ? (s32)src[idx - (s32)k]
                                             : (s32)buf[16 + idx - (s32)k];
            acc += (u32)(sample * (s32)coeff[k]);
        }
        val = (s32)acc >> 14;
        if (val > 127) {
            val = 127;
        } else if (val < -128) {
            val = -128;
        }
        dst[idx] = (s8)val;
        rem--;
    }

    /* Aligned 4-sample main body matching 0x020010f0..0x020012d4 (acc << 8, qdadd/qadd >> 24). */
    for (n = (s32)rem - 1; n >= 16; n--) {
        u32 acc = 0u;
        s32 acc_lsh8;
        s32 q;
        for (k = 0u; k < 16u; k++) {
            acc += (u32)(((s32)src[(u32)n - k] * 256) * (s32)coeff[k]);
        }
        acc_lsh8 = (s32)acc;
        q = fir8_qdadd(acc_lsh8, acc_lsh8);
        q = fir8_qadd(q, acc_lsh8);
        dst[n] = (s8)((u32)q >> 24);
    }

    n = ((s32)rem < 16) ? ((s32)rem - 1) : 15;
    for (; n >= 0; n--) {
        u32 acc = 0u;
        s32 acc_lsh8;
        s32 q;
        for (k = 0u; k < 16u; k++) {
            acc += (u32)(((s32)buf[16 + n - (s32)k] * 256) * (s32)coeff[k]);
        }
        acc_lsh8 = (s32)acc;
        q = fir8_qdadd(acc_lsh8, acc_lsh8);
        q = fir8_qadd(q, acc_lsh8);
        dst[n] = (s8)((u32)q >> 24);
    }
}
