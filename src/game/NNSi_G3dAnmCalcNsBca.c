/* Converted from lsw2-cpp (NNSi_G3dAnmCalcNsBca) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

enum {
    FX32_SHIFT = 12
};

/*
 * Joint (.nsbca) animation calc entry from the NNS_G3dFuncAnmJntNsBcaDefault
 * table: clamps the animation object's fx32 frame to [0, numFrame - 1/4096]
 * (frame count shifted to fx32) and fetches the SRT result for joint dataIdx.
 */
void NNSi_G3dAnmCalcNsBca(ds_ptr pResult, ds_ptr pAnmObj_va, u32 dataIdx) {
    s32 frame = DS_FIELD_R(s32, pAnmObj_va, 0);       /* ldr ip, [r1] */
    ds_ptr anm = DS_FIELD_R(ds_ptr, pAnmObj_va, 8);   /* ldr r0, [r1, #8] */
    s32 num_frame = (s32)DS_FIELD_R(u16, anm, 4);     /* ldrh r1, [r0, #4] */

    if (frame >= (num_frame << FX32_SHIFT)) {
        frame = (num_frame << FX32_SHIFT) - 1;        /* subge ip, r1, #1 */
    } else if (frame < 0) {
        frame = 0;                                     /* movlt ip, #0 */
    }
    getJntSRTAnmResult_(anm, dataIdx, frame, pResult);
}
