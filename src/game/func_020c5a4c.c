/* Converted from lsw2-cpp (func_020c5a4c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

enum {
    GE_OP_MTX_MODE           = 0x10u,
    GE_OP_MTX_STORE          = 0x13u,
    GE_OP_MTX_RESTORE        = 0x14u,
    GE_OP_MTX_LOAD_4x4       = 0x16u,
    GE_OP_MTX_MULT_4x4       = 0x18u,
    GE_OP_MTX_MULT_4x3       = 0x19u,
    GE_OP_MTX_MULT_3x3       = 0x1Au,
    GE_OP_MTX_TRANS          = 0x1Cu,
    GE_OP_TEXCOORD           = 0x22u,
    MTX_MODE_PROJECTION      = 0u,
    MTX_MODE_POSITION_VECTOR = 2u,
    MTX_MODE_TEXTURE         = 3u,
    MTX_STACK_SAVE_SLOT      = 0x1Eu,
    TEXGEN_MASK              = 0xC0000000u,
    TEXGEN_VERTEX            = 0xC0000000u,
    SBC_CMD_INDEX            = 13u,
    RS_FLAG_SKIP             = 0x40u,
    RS_C                     = 0x00u,
    RS_FLAG                  = 0x08u,
    RS_CB_BASE               = 0x0Cu,
    RS_TIMING_BASE           = 0x8Cu,
    RS_MAT_ANM               = 0xB0u,
    RS_RES_MAT               = 0xD8u
};

static inline u32 call_back_check(ds_ptr rs_va, u32 *p_timing, u32 when) {
    if (*p_timing == when) {
        DS_FIELD_W(u32, rs_va, RS_FLAG, DS_FIELD_R(u32, rs_va, RS_FLAG) & ~RS_FLAG_SKIP);
        ds_ptr cb_va = DS_FIELD_R(ds_ptr, rs_va, RS_CB_BASE + SBC_CMD_INDEX * 4u);
        DS_ICALL(cb_va, void (*)(ds_ptr), rs_va);
        cb_va     = DS_FIELD_R(ds_ptr, rs_va, RS_CB_BASE + SBC_CMD_INDEX * 4u);
        *p_timing = (cb_va != 0u) ? DS_FIELD_R(u8, rs_va, RS_TIMING_BASE + SBC_CMD_INDEX) : 0u;
        return DS_FIELD_R(u32, rs_va, RS_FLAG) & RS_FLAG_SKIP;
    }
    return 0u;
}

static inline u32 pack_texcoord(s32 s, s32 t) {
    return (u32)(u16)(s16)(s >> 8) | ((u32)(u16)(s16)(t >> 8) << 16);
}

void func_020c5a4c(ds_ptr rs_va, u32 opt) {
    (void)opt;
    ds_ptr mark       = ds_stack_mark();
    ds_ptr cur_mtx_va = ds_stack_alloc(48u);
    ds_ptr clip_va    = ds_stack_alloc(64u);
    ds_ptr arg_va     = ds_stack_alloc(4u);
    u32 flag          = DS_FIELD_R(u32, rs_va, RS_FLAG);

    if ((flag & 0x200u) == 0u && (flag & 1u) != 0u) {
        NNS_G3dGetCurrentMtx((s32)cur_mtx_va, 0);
        DS_FIELD_W(u32, arg_va, 0u, MTX_STACK_SAVE_SLOT);
        NNS_G3dGeBufferOP_N(GE_OP_MTX_STORE, arg_va, 1u);

        ds_ptr mat_anm = DS_FIELD_R(ds_ptr, rs_va, RS_MAT_ANM);
        u32 prm        = DS_FIELD_R(u32, mat_anm, 0x10u);
        if ((prm & TEXGEN_MASK) != TEXGEN_VERTEX) {
            prm = (prm & ~TEXGEN_MASK) | TEXGEN_VERTEX;
            DS_FIELD_W(u32, mat_anm, 0x10u, prm);
            DS_FIELD_W(u32, DS_ADDR(data_02101398), 12u, prm);
            NNS_G3dGeBufferOP_N(DS_FIELD_R(u32, DS_ADDR(data_02101398), 8u),
                                DS_ADDR(data_02101398) + 12u, 1u);
        }

        ds_ptr cb_va = DS_FIELD_R(ds_ptr, rs_va, RS_CB_BASE + SBC_CMD_INDEX * 4u);
        u32 timing   = (cb_va != 0u) ? DS_FIELD_R(u8, rs_va, RS_TIMING_BASE + SBC_CMD_INDEX) : 0u;

        if (call_back_check(rs_va, &timing, 1u) == 0u) {
            s32 w = DS_FIELD_R(u16, mat_anm, 0x2Cu);
            s32 h = DS_FIELD_R(u16, mat_anm, 0x2Eu);
            DS_FIELD_W(s32, DS_ADDR(data_02101398), 12u * 4u, w << 15);
            DS_FIELD_W(s32, DS_ADDR(data_02101398), 17u * 4u, -(h << 15));
            DS_FIELD_W(s32, DS_ADDR(data_02101398), 24u * 4u, w << 15);
            DS_FIELD_W(s32, DS_ADDR(data_02101398), 25u * 4u, h << 15);
            NNS_G3dGeBufferOP_N(GE_OP_MTX_LOAD_4x4, DS_ADDR(data_02101398) + 12u * 4u, 0x10u);
        }

        if (call_back_check(rs_va, &timing, 2u) == 0u) {
            ds_ptr res_mat  = DS_FIELD_R(ds_ptr, rs_va, RS_RES_MAT);
            u16 ofs_entry   = DS_FIELD_R(u16, res_mat, 0x0Au);
            ds_ptr entries  = res_mat + 4u + (u32)ofs_entry;
            u16 size_unit   = DS_FIELD_R(u16, entries, 0u);
            u8 mat_idx      = DS_FIELD_R(u8, DS_FIELD_R(ds_ptr, rs_va, RS_C), 1u);
            u32 data_off    = DS_FIELD_R(u32, entries + (u32)size_unit * (u32)mat_idx, 4u);
            ds_ptr mat_data = res_mat + data_off;
            u16 mflag       = DS_FIELD_R(u16, mat_data, 0x1Eu);
            if ((mflag & 0x2000u) != 0u) {
                ds_ptr eff_va = mat_data + 0x2Cu;
                if ((mflag & 2u) == 0u) eff_va += 8u;
                if ((mflag & 4u) == 0u) eff_va += 4u;
                if ((mflag & 8u) == 0u) eff_va += 8u;
                NNS_G3dGeBufferOP_N(GE_OP_MTX_MULT_4x4, eff_va, 0x10u);
            }
        }

        if (call_back_check(rs_va, &timing, 3u) == 0u) {
            u32 glb_fc = DS_FIELD_R(u32, DS_ADDR(NNS_G3dGlb), 0xFCu);
            if ((glb_fc & 1u) != 0u) {
                NNS_G3dGeBufferOP_N(GE_OP_MTX_TRANS, DS_ADDR(data_027e0cf4), 3u);
                NNS_G3dGeBufferOP_N(GE_OP_MTX_MULT_3x3, DS_ADDR(data_027e0cd0), 9u);
                NNS_G3dGeBufferOP_N(GE_OP_MTX_MULT_4x3, cur_mtx_va, 12u);
            } else if ((glb_fc & 2u) != 0u) {
                NNS_G3dGeBufferOP_N(GE_OP_MTX_MULT_4x3, cur_mtx_va, 12u);
            } else {
                NNS_G3dGeBufferOP_N(GE_OP_MTX_MULT_4x3, NNS_G3dGlbGetInvV(), 12u);
                NNS_G3dGeBufferOP_N(GE_OP_MTX_MULT_4x3, cur_mtx_va, 12u);
            }

            NNS_G3dGeFlushBuffer();
            DS_MMIO_W32(DS_REG_MTX_MODE, MTX_MODE_PROJECTION);
            DS_MMIO_W32(DS_REG_MTX_PUSH, 0u);
            DS_MMIO_W32(DS_REG_MTX_IDENTITY, 0u);
            while (G3X_GetClipMtx(clip_va) != 0) {
            }
            DS_MMIO_W32(DS_REG_MTX_POP, 1u);
            DS_MMIO_W32(DS_REG_MTX_MODE, MTX_MODE_TEXTURE);
            NNS_G3dGeBufferOP_N(GE_OP_MTX_LOAD_4x4, clip_va, 0x10u);

            const s32 *clip = DS_PTR(const s32, clip_va);
            DS_FIELD_W(u32, arg_va, 0u, pack_texcoord(clip[12] >> 4, clip[13] >> 4));
            NNS_G3dGeBufferOP_N(GE_OP_TEXCOORD, arg_va, 1u);
        }

        DS_FIELD_W(u32, arg_va, 0u, MTX_MODE_POSITION_VECTOR);
        NNS_G3dGeBufferOP_N(GE_OP_MTX_MODE, arg_va, 1u);
        DS_FIELD_W(u32, arg_va, 0u, MTX_STACK_SAVE_SLOT);
        NNS_G3dGeBufferOP_N(GE_OP_MTX_RESTORE, arg_va, 1u);
    }

    DS_FIELD_W(ds_ptr, rs_va, RS_C, DS_FIELD_R(ds_ptr, rs_va, RS_C) + 3u);
    ds_stack_restore(mark);
}
