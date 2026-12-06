/* Converted from lsw2-cpp (func_020c565c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

enum {
    RS_C      = 0x00u,
    RS_FLAG   = 0x08u,
    RS_CB     = 0x34u,
    RS_TIMING = 0x96u
};

static inline u32 read_le_u32_unaligned(ds_ptr va, u32 off) {
    u32 b0 = DS_FIELD_R(u8, va, off + 0u);
    u32 b1 = DS_FIELD_R(u8, va, off + 1u);
    u32 b2 = DS_FIELD_R(u8, va, off + 2u);
    u32 b3 = DS_FIELD_R(u8, va, off + 3u);
    return b0 | (b1 << 8) | (b2 << 16) | (b3 << 24);
}

void func_020c565c(ds_ptr rs_va, u32 opt) {
    (void)opt;
    ds_ptr cb_va = DS_FIELD_R(ds_ptr, rs_va, RS_CB);
    u8 cb_mode   = (cb_va != 0u) ? DS_FIELD_R(u8, rs_va, RS_TIMING) : 0u;
    u32 cb_flag  = 0u;

    if (cb_mode == 1u) {
        DS_FIELD_W(u32, rs_va, RS_FLAG, DS_FIELD_R(u32, rs_va, RS_FLAG) & ~0x40u);
        DS_ICALL(cb_va, void (*)(ds_ptr), rs_va);
        cb_va   = DS_FIELD_R(ds_ptr, rs_va, RS_CB);
        cb_mode = (cb_va != 0u) ? DS_FIELD_R(u8, rs_va, RS_TIMING) : 0u;
        cb_flag = DS_FIELD_R(u32, rs_va, RS_FLAG) & 0x40u;
    }

    if ((DS_FIELD_R(u32, rs_va, RS_FLAG) & 0x100u) == 0u && cb_flag == 0u) {
        ds_ptr dl_rec = DS_FIELD_R(ds_ptr, rs_va, RS_C);
        u32 dl_off    = read_le_u32_unaligned(dl_rec, 1u);
        u32 dl_sz     = read_le_u32_unaligned(dl_rec, 5u);
        NNS_G3dGeSendDL(dl_rec + dl_off, dl_sz);
    }

    if (cb_mode == 3u) {
        DS_FIELD_W(u32, rs_va, RS_FLAG, DS_FIELD_R(u32, rs_va, RS_FLAG) & ~0x40u);
        cb_va = DS_FIELD_R(ds_ptr, rs_va, RS_CB);
        DS_ICALL(cb_va, void (*)(ds_ptr), rs_va);
    }

    DS_FIELD_W(ds_ptr, rs_va, RS_C, DS_FIELD_R(ds_ptr, rs_va, RS_C) + 9u);
}
