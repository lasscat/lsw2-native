/* Converted from lsw2-cpp (getRotData_) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef s32 fx32;
typedef s32 BOOL;

/* MtxFx33 is a 3x3 fx32 matrix in DS memory at byte offsets 0..0x20:
 * _00 @0x00, _01 @0x04, _02 @0x08, _10 @0x0c, _11 @0x10, _12 @0x14,
 * _20 @0x18, _21 @0x1c, _22 @0x20.  VecFx32 rows are at +0x00/+0x0c/+0x18. */

enum {
    SRTINFO_STEP_MASK         = 0xc0000000, /* 0: one record per frame */
    SRTINFO_STEP_2            = 0x40000000, /* set: one record per 2 frames, else per 4 */
    SRTINFO_LAST_INTERP_MASK  = 0x1fff0000, /* last frame that may still blend two records */
    SRTINFO_LAST_INTERP_SHIFT = 16,
    FX32_SHIFT                = 12, /* 20.12 fixed point */
};

/* axb = a x b in 20.12 fixed point (32-bit products), all operands ds_ptr. */
static inline void vecCross_(ds_ptr a, ds_ptr b, ds_ptr axb) {
    fx32 ax = DS_FIELD_R(fx32, a, 0x00);
    fx32 ay = DS_FIELD_R(fx32, a, 0x04);
    fx32 az = DS_FIELD_R(fx32, a, 0x08);
    fx32 bx = DS_FIELD_R(fx32, b, 0x00);
    fx32 by = DS_FIELD_R(fx32, b, 0x04);
    fx32 bz = DS_FIELD_R(fx32, b, 0x08);

    DS_FIELD_W(fx32, axb, 0x00, (ay * bz - az * by) >> FX32_SHIFT);
    DS_FIELD_W(fx32, axb, 0x04, (az * bx - ax * bz) >> FX32_SHIFT);
    DS_FIELD_W(fx32, axb, 0x08, (ax * by - ay * bx) >> FX32_SHIFT);
}

/*
 * Rotation track of a joint animation at time Frame (20.12, whole frames used).
 * pData[0] is the track info word, pData[1] the offset (from pJntAnm) of its
 * u16 record-index array; records are decoded by getRotDataByIdx_.
 * pJntAnm fields: ofsRot3 @0x0c, ofsRot5 @0x10.
 *
 * Step 1 uses index = frame. Step 2/4 store one index per 2/4 frames:
 * frames on a step use it directly; frames past the last-interp frame read
 * the tail entries directly; otherwise two neighbouring records are summed
 * 1:1 (half step) or 3:1 toward the nearer one (quarter steps, step 4), and
 * rows 0 and 1 are renormalized. Row 2 is blended the same way unless a
 * record came from the packed form (which leaves row 2 unset); then, as for
 * a single packed record, it is rebuilt as row0 x row1.
 */
void getRotData_(ds_ptr pRot_va, s32 Frame, ds_ptr pData_va, ds_ptr pJntAnm_va) {
    u32 info        = DS_FIELD_R(u32, pData_va, 0x00); /* ldr r9,[r2] */
    u32 data_ofs    = DS_FIELD_R(u32, pData_va, 0x04); /* ldr r2,[r2,#4] */
    u32 frame       = (u32)(Frame >> FX32_SHIFT);     /* asr r3,r1,#12 */
    ds_ptr pDataRot = pJntAnm_va + data_ofs;           /* add r8,r4,r2 */
    ds_ptr pArray3  = pJntAnm_va + DS_FIELD_R(u32, pJntAnm_va, 0x0c); /* ldr r7,[r4,#12] */
    ds_ptr pArray5  = pJntAnm_va + DS_FIELD_R(u32, pJntAnm_va, 0x10); /* ldr r6,[r4,#16] */
    ds_ptr mark     = ds_stack_mark();
    ds_ptr r_va     = ds_stack_alloc(36); /* 9 fx32 words: ARM sp frame temp */
    u32 idx;
    u32 idx_sub;
    u32 last_interp;

    if (!(info & SRTINFO_STEP_MASK)) {
        idx = frame;
        goto getrot_nointerp;
    }

    last_interp = (info & SRTINFO_LAST_INTERP_MASK) >> SRTINFO_LAST_INTERP_SHIFT;

    if (info & SRTINFO_STEP_2) {
        if (frame & 1) {
            if (frame > last_interp) {
                idx = (last_interp >> 1) + 1;
                goto getrot_nointerp;
            } else {
                idx = frame >> 1;
                goto getrot_interp_50;
            }
        } else {
            idx = frame >> 1;
            goto getrot_nointerp;
        }
    } else {
        if (frame & 3) {
            if (frame > last_interp) {
                idx = (last_interp >> 2) + (frame & 3);
                goto getrot_nointerp;
            }

            if (frame & 1) {
                BOOL doCross = 0;

                if (frame & 2) {
                    idx_sub = frame >> 2;
                    idx     = idx_sub + 1;
                } else {
                    idx     = frame >> 2;
                    idx_sub = idx + 1;
                }

                doCross |= getRotDataByIdx_(pRot_va, pArray3, pArray5,
                            (u16)DS_FIELD_R(u16, pDataRot, (u32)idx * 2u));
                doCross |= getRotDataByIdx_(r_va, pArray3, pArray5,
                            (u16)DS_FIELD_R(u16, pDataRot, (u32)idx_sub * 2u));

                /* 3:1 toward the first record; scale is dropped by normalization:
                 * add r1,r1,r1,lsl #1; add r1,r2,r1 (r2 = second record). */
                DS_FIELD_W(fx32, pRot_va, 0x00, DS_FIELD_R(fx32, pRot_va, 0x00) * 3 + DS_FIELD_R(fx32, r_va, 0x00));
                DS_FIELD_W(fx32, pRot_va, 0x04, DS_FIELD_R(fx32, pRot_va, 0x04) * 3 + DS_FIELD_R(fx32, r_va, 0x04));
                DS_FIELD_W(fx32, pRot_va, 0x08, DS_FIELD_R(fx32, pRot_va, 0x08) * 3 + DS_FIELD_R(fx32, r_va, 0x08));
                DS_FIELD_W(fx32, pRot_va, 0x0c, DS_FIELD_R(fx32, pRot_va, 0x0c) * 3 + DS_FIELD_R(fx32, r_va, 0x0c));
                DS_FIELD_W(fx32, pRot_va, 0x10, DS_FIELD_R(fx32, pRot_va, 0x10) * 3 + DS_FIELD_R(fx32, r_va, 0x10));
                DS_FIELD_W(fx32, pRot_va, 0x14, DS_FIELD_R(fx32, pRot_va, 0x14) * 3 + DS_FIELD_R(fx32, r_va, 0x14));

                VEC_Normalize(pRot_va, pRot_va);
                VEC_Normalize(pRot_va + 0x0cu, pRot_va + 0x0cu);

                if (!doCross) {
                    DS_FIELD_W(fx32, pRot_va, 0x18, DS_FIELD_R(fx32, pRot_va, 0x18) * 3 + DS_FIELD_R(fx32, r_va, 0x18));
                    DS_FIELD_W(fx32, pRot_va, 0x1c, DS_FIELD_R(fx32, pRot_va, 0x1c) * 3 + DS_FIELD_R(fx32, r_va, 0x1c));
                    DS_FIELD_W(fx32, pRot_va, 0x20, DS_FIELD_R(fx32, pRot_va, 0x20) * 3 + DS_FIELD_R(fx32, r_va, 0x20));
                    VEC_Normalize(pRot_va + 0x18u, pRot_va + 0x18u);
                } else {
                    vecCross_(pRot_va, pRot_va + 0x0cu, pRot_va + 0x18u);
                }
                ds_stack_restore(mark);
                return;
            } else {
                idx = frame >> 2;
                goto getrot_interp_50;
            }
        } else {
            idx = frame >> 2;
            goto getrot_nointerp;
        }
    }

getrot_interp_50: {
    BOOL doCross = 0;

    doCross |= getRotDataByIdx_(pRot_va, pArray3, pArray5,
                (u16)DS_FIELD_R(u16, pDataRot, (u32)idx * 2u));
    doCross |= getRotDataByIdx_(r_va, pArray3, pArray5,
                (u16)DS_FIELD_R(u16, pDataRot, ((u32)idx + 1u) * 2u));

    DS_FIELD_W(fx32, pRot_va, 0x00, DS_FIELD_R(fx32, pRot_va, 0x00) + DS_FIELD_R(fx32, r_va, 0x00));
    DS_FIELD_W(fx32, pRot_va, 0x04, DS_FIELD_R(fx32, pRot_va, 0x04) + DS_FIELD_R(fx32, r_va, 0x04));
    DS_FIELD_W(fx32, pRot_va, 0x08, DS_FIELD_R(fx32, pRot_va, 0x08) + DS_FIELD_R(fx32, r_va, 0x08));
    DS_FIELD_W(fx32, pRot_va, 0x0c, DS_FIELD_R(fx32, pRot_va, 0x0c) + DS_FIELD_R(fx32, r_va, 0x0c));
    DS_FIELD_W(fx32, pRot_va, 0x10, DS_FIELD_R(fx32, pRot_va, 0x10) + DS_FIELD_R(fx32, r_va, 0x10));
    DS_FIELD_W(fx32, pRot_va, 0x14, DS_FIELD_R(fx32, pRot_va, 0x14) + DS_FIELD_R(fx32, r_va, 0x14));

    VEC_Normalize(pRot_va, pRot_va);
    VEC_Normalize(pRot_va + 0x0cu, pRot_va + 0x0cu);

    if (!doCross) {
        DS_FIELD_W(fx32, pRot_va, 0x18, DS_FIELD_R(fx32, pRot_va, 0x18) + DS_FIELD_R(fx32, r_va, 0x18));
        DS_FIELD_W(fx32, pRot_va, 0x1c, DS_FIELD_R(fx32, pRot_va, 0x1c) + DS_FIELD_R(fx32, r_va, 0x1c));
        DS_FIELD_W(fx32, pRot_va, 0x20, DS_FIELD_R(fx32, pRot_va, 0x20) + DS_FIELD_R(fx32, r_va, 0x20));
        VEC_Normalize(pRot_va + 0x18u, pRot_va + 0x18u);
    } else {
        vecCross_(pRot_va, pRot_va + 0x0cu, pRot_va + 0x18u);
    }
    ds_stack_restore(mark);
    return;
}

getrot_nointerp:
    if (getRotDataByIdx_(pRot_va, pArray3, pArray5,
                         (u16)DS_FIELD_R(u16, pDataRot, (u32)idx * 2u))) {
        vecCross_(pRot_va, pRot_va + 0x0cu, pRot_va + 0x18u);
    }
    ds_stack_restore(mark);
}
