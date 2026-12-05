/* Converted from lsw2-cpp (NNSi_G3dFuncSbc_NODE) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

enum {
    NNS_G3D_RSFLAG_NODE_VISIBLE       = 0x00000001,
    NNS_G3D_RSFLAG_CURRENT_NODE_VALID = 0x00000004,
    NNS_G3D_RSFLAG_SKIP               = 0x00000040,
    NNS_G3D_RSFLAG_OPT_SKIP_SBCDRAW   = 0x00000200,
    NNS_G3D_SBC_NODE                  = 2,
    NNS_G3D_SBC_CALLBACK_TIMING_NONE  = 0,
    NNS_G3D_SBC_CALLBACK_TIMING_A     = 1,
    NNS_G3D_SBC_CALLBACK_TIMING_B     = 2,
    NNS_G3D_SBC_CALLBACK_TIMING_C     = 3
};

/* RS layout: c +0x00, pRenderObj +0x04, flag +0x08, cbVecFunc +0x0C,
   cbVecTiming +0x8C, currentNode +0xAC, pVisAnmResult +0xB8,
   tmpVisAnmResult +0x184. RenderObj: anmVis +0x18, funcBlendVis +0x1C,
   anmVisMask +0x4C. */

/*
 * SBC NODE command handler, 3 bytes: [op, nodeIdx, visFlag].
 * Unless drawing is skipped (flag 0x200): records the current node, points the
 * visibility result at the render state's scratch result, then
 *  - timing-A callback (may set SKIP to suppress the default work),
 *  - default: blend visibility from the bound animation when its mask bit for
 *    this node is set, otherwise take bit 0 of the command's visFlag byte,
 *  - timing-B callback, then copy the visibility into NODE_VISIBLE in rs->flag,
 *  - timing-C callback.
 * Always advances the command pointer past the 3-byte command; opt is unused.
 * All four callback checks are inlined directly inside this function body.
 */
void NNSi_G3dFuncSbc_NODE(ds_ptr rs_va, u32 opt) {
    DS_UNUSED(opt);
    if ((DS_FIELD_R(u32, rs_va, 0x08u) & (u32)NNS_G3D_RSFLAG_OPT_SKIP_SBCDRAW) == 0u) {
        u32 cbTiming;
        u8 cmd = (u8)NNS_G3D_SBC_NODE;
        ds_ptr c_va = DS_FIELD_R(ds_ptr, rs_va, 0x00u);
        u32 curNode = (u32)DS_FIELD_R(u8, c_va, 1u);
        ds_ptr cb_fn;
        s32 skip;

        DS_FIELD_W(u8, rs_va, 0xacu, (u8)curNode);
        DS_FIELD_W(u32, rs_va, 0x08u,
                   DS_FIELD_R(u32, rs_va, 0x08u) |
                   (u32)NNS_G3D_RSFLAG_CURRENT_NODE_VALID);
        DS_FIELD_W(ds_ptr, rs_va, 0xb8u, rs_va + 0x184u);

        cb_fn = DS_FIELD_R(ds_ptr, rs_va, 0x0cu + (u32)cmd * 4u);
        if (cb_fn == 0u) {
            cbTiming = NNS_G3D_SBC_CALLBACK_TIMING_NONE;
        } else {
            cbTiming = (u32)DS_FIELD_R(u8, rs_va, 0x8cu + (u32)cmd);
        }
        skip = 0;
        if (cbTiming == NNS_G3D_SBC_CALLBACK_TIMING_A) {
            DS_FIELD_W(u32, rs_va, 0x08u,
                       DS_FIELD_R(u32, rs_va, 0x08u) & ~(u32)NNS_G3D_RSFLAG_SKIP);
            DS_ICALL(DS_FIELD_R(ds_ptr, rs_va, 0x0cu + (u32)cmd * 4u),
                     void (*)(ds_ptr), rs_va);
            cb_fn = DS_FIELD_R(ds_ptr, rs_va, 0x0cu + (u32)cmd * 4u);
            if (cb_fn == 0u) {
                cbTiming = NNS_G3D_SBC_CALLBACK_TIMING_NONE;
            } else {
                cbTiming = (u32)DS_FIELD_R(u8, rs_va, 0x8cu + (u32)cmd);
            }
            skip = (s32)(DS_FIELD_R(u32, rs_va, 0x08u) &
                         (u32)NNS_G3D_RSFLAG_SKIP);
        }
        if (skip == 0) {
            ds_ptr ro_va = DS_FIELD_R(ds_ptr, rs_va, 0x04u);
            ds_ptr anmVis = DS_FIELD_R(ds_ptr, ro_va, 0x18u);
            s32 blended = 0;
            if (anmVis != 0u) {
                u32 anmVisMask = DS_FIELD_R(u32, ro_va,
                                            0x4cu + ((curNode >> 5u) << 2u));
                if ((anmVisMask & (1u << (curNode & 31u))) != 0u) {
                    blended = DS_ICALL(DS_FIELD_R(ds_ptr, ro_va, 0x1cu),
                                       s32 (*)(ds_ptr, ds_ptr, u32),
                                       DS_FIELD_R(ds_ptr, rs_va, 0xb8u), anmVis, curNode);
                }
            }
            if (blended == 0) {
                DS_FIELD_W(s32, DS_FIELD_R(ds_ptr, rs_va, 0xb8u), 0,
                           (s32)(DS_FIELD_R(u8, c_va, 2u) & 1u));
            }
        }

        skip = 0;
        if (cbTiming == NNS_G3D_SBC_CALLBACK_TIMING_B) {
            DS_FIELD_W(u32, rs_va, 0x08u,
                       DS_FIELD_R(u32, rs_va, 0x08u) & ~(u32)NNS_G3D_RSFLAG_SKIP);
            DS_ICALL(DS_FIELD_R(ds_ptr, rs_va, 0x0cu + (u32)cmd * 4u),
                     void (*)(ds_ptr), rs_va);
            cb_fn = DS_FIELD_R(ds_ptr, rs_va, 0x0cu + (u32)cmd * 4u);
            if (cb_fn == 0u) {
                cbTiming = NNS_G3D_SBC_CALLBACK_TIMING_NONE;
            } else {
                cbTiming = (u32)DS_FIELD_R(u8, rs_va, 0x8cu + (u32)cmd);
            }
            skip = (s32)(DS_FIELD_R(u32, rs_va, 0x08u) &
                         (u32)NNS_G3D_RSFLAG_SKIP);
        }
        if (skip == 0) {
            if (DS_FIELD_R(s32, DS_FIELD_R(ds_ptr, rs_va, 0xb8u), 0) != 0) {
                DS_FIELD_W(u32, rs_va, 0x08u,
                           DS_FIELD_R(u32, rs_va, 0x08u) |
                           (u32)NNS_G3D_RSFLAG_NODE_VISIBLE);
            } else {
                DS_FIELD_W(u32, rs_va, 0x08u,
                           DS_FIELD_R(u32, rs_va, 0x08u) &
                           ~(u32)NNS_G3D_RSFLAG_NODE_VISIBLE);
            }
        }

        if (cbTiming == NNS_G3D_SBC_CALLBACK_TIMING_C) {
            DS_FIELD_W(u32, rs_va, 0x08u,
                       DS_FIELD_R(u32, rs_va, 0x08u) & ~(u32)NNS_G3D_RSFLAG_SKIP);
            DS_ICALL(DS_FIELD_R(ds_ptr, rs_va, 0x0cu + (u32)cmd * 4u),
                     void (*)(ds_ptr), rs_va);
        }
    }
    DS_FIELD_W(ds_ptr, rs_va, 0x00u,
               (ds_ptr)((u32)DS_FIELD_R(ds_ptr, rs_va, 0x00u) + 3u));
}
