/* Converted from lsw2-cpp (NNSi_G3dFuncSbc_BBY) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

enum {
    RS_C      = 0x00u,
    RS_FLAG   = 0x08u,
    RS_CB     = 0x2Cu,
    RS_TIMING = 0x94u
};

void NNSi_G3dFuncSbc_BBY(ds_ptr rs_va, u32 opt) {
    ds_ptr mark    = ds_stack_mark();
    ds_ptr sp4_va  = ds_stack_alloc(4u);
    ds_ptr sp0_va  = ds_stack_alloc(4u);
    ds_ptr clip_va = ds_stack_alloc(64u);
    ds_ptr wv_va   = ds_stack_alloc(64u);
    ds_ptr iv_va   = ds_stack_alloc(64u);
    s32 *clip      = DS_PTR(s32, clip_va);
    s32 *m         = DS_PTR(s32, DS_ADDR(data_0210145c));
    u32 flag       = DS_FIELD_R(u32, rs_va, RS_FLAG);
    ds_ptr c_va    = DS_FIELD_R(ds_ptr, rs_va, RS_C);
    s32 n          = 2;

    if ((flag & 0x200u) != 0u) {
        if (opt == 0x40u || opt == 0x60u) {
            n++;
        }
        if (opt == 0x20u || opt == 0x60u) {
            n++;
        }
        DS_FIELD_W(ds_ptr, rs_va, RS_C, c_va + (u32)n);
        ds_stack_restore(mark);
        return;
    }

    if (opt == 0x40u || opt == 0x60u) {
        n++;
        if ((flag & 0x100u) == 0u) {
            u32 slot = (opt == 0x40u) ? DS_FIELD_R(u8, c_va, 2u) : DS_FIELD_R(u8, c_va, 3u);
            DS_FIELD_W(u32, sp4_va, 0u, slot);
            NNS_G3dGeBufferOP_N(0x14u, sp4_va, 1u);
        }
    }

    ds_ptr cb_va = DS_FIELD_R(ds_ptr, rs_va, RS_CB);
    u8 st        = (cb_va != 0u) ? DS_FIELD_R(u8, rs_va, RS_TIMING) : 0u;
    u32 skip     = 0u;
    if (st == 1u) {
        DS_FIELD_W(u32, rs_va, RS_FLAG, DS_FIELD_R(u32, rs_va, RS_FLAG) & ~0x40u);
        DS_ICALL(cb_va, void (*)(ds_ptr), rs_va);
        cb_va = DS_FIELD_R(ds_ptr, rs_va, RS_CB);
        st    = (cb_va != 0u) ? DS_FIELD_R(u8, rs_va, RS_TIMING) : 0u;
        skip  = DS_FIELD_R(u32, rs_va, RS_FLAG) & 0x40u;
    }

    flag = DS_FIELD_R(u32, rs_va, RS_FLAG);
    if ((flag & 0x100u) == 0u && skip == 0u) {
        NNS_G3dGeFlushBuffer();
        DS_MMIO_W32(DS_REG_GXFIFO, 0x151110u);
        DS_MMIO_W32(DS_REG_GXFIFO, 0u);
        DS_MMIO_W32(DS_REG_GXFIFO, 0u);
        while (G3X_GetClipMtx(clip_va) != 0) {
        }

        u32 glb_fc = DS_FIELD_R(u32, DS_ADDR(NNS_G3dGlb), 0xFCu);
        if ((glb_fc & 1u) != 0u) {
            MTX_Copy43To44_(NNS_G3dGlbGetWV(), wv_va);
            MTX_Concat44(clip_va, wv_va, clip_va);
        } else if ((glb_fc & 2u) != 0u) {
            MTX_Copy43To44_(DS_ADDR(data_027e0c60), iv_va);
            MTX_Concat44(clip_va, iv_va, clip_va);
        }

        DS_FIELD_W(s32, DS_ADDR(data_02101480), 0u, clip[12]);
        DS_FIELD_W(s32, DS_ADDR(data_02101480), 4u, clip[13]);
        DS_FIELD_W(s32, DS_ADDR(data_02101480), 8u, clip[14]);
        DS_FIELD_W(s32, DS_ADDR(data_0210148c), 0u, VEC_Mag(clip_va + 0u));
        DS_FIELD_W(s32, DS_ADDR(data_0210148c), 4u, VEC_Mag(clip_va + 16u));
        DS_FIELD_W(s32, DS_ADDR(data_0210148c), 8u, VEC_Mag(clip_va + 32u));

        if (clip[5] != 0 || clip[6] != 0) {
            VEC_Normalize(clip_va + 16u, DS_ADDR(data_0210145c) + 12u);
            m[7] = -m[5];
            m[8] = m[4];
        } else {
            VEC_Normalize(clip_va + 32u, DS_ADDR(data_0210145c) + 24u);
            m[5] = -m[7];
            m[4] = m[8];
        }

        glb_fc = DS_FIELD_R(u32, DS_ADDR(NNS_G3dGlb), 0xFCu);
        if ((glb_fc & 1u) != 0u) {
            DS_MMIO_W32(DS_REG_GXFIFO, 0x171012u);
            MIi_CpuSend32(DS_ADDR(data_02101454), DS_REG_GXFIFO, 8u);
            MIi_CpuSend32(NNS_G3dGlbGetInvWV(), DS_REG_GXFIFO, 0x30u);
            DS_MMIO_W32(DS_REG_GXFIFO, 0x1B19u);
            MIi_CpuSend32(DS_ADDR(data_0210145c), DS_REG_GXFIFO, 0x3Cu);
        } else if ((glb_fc & 2u) != 0u) {
            DS_MMIO_W32(DS_REG_GXFIFO, 0x171012u);
            MIi_CpuSend32(DS_ADDR(data_02101454), DS_REG_GXFIFO, 8u);
            MIi_CpuSend32(NNS_G3dGlbGetInvV(), DS_REG_GXFIFO, 0x30u);
            DS_MMIO_W32(DS_REG_GXFIFO, 0x1B19u);
            MIi_CpuSend32(DS_ADDR(data_0210145c), DS_REG_GXFIFO, 0x3Cu);
        } else {
            MIi_CpuSend32(DS_ADDR(data_02101450), DS_REG_GXFIFO, 0x48u);
        }
    }

    if (st == 3u) {
        DS_FIELD_W(u32, rs_va, RS_FLAG, DS_FIELD_R(u32, rs_va, RS_FLAG) & ~0x40u);
        cb_va = DS_FIELD_R(ds_ptr, rs_va, RS_CB);
        DS_ICALL(cb_va, void (*)(ds_ptr), rs_va);
        skip = DS_FIELD_R(u32, rs_va, RS_FLAG) & 0x40u;
    } else {
        skip = 0u;
    }

    if (opt == 0x20u || opt == 0x60u) {
        n++;
        if (skip == 0u && (DS_FIELD_R(u32, rs_va, RS_FLAG) & 0x100u) == 0u) {
            DS_FIELD_W(u32, sp0_va, 0u, DS_FIELD_R(u8, c_va, 2u));
            NNS_G3dGeBufferOP_N(0x13u, sp0_va, 1u);
        }
    }

    DS_FIELD_W(ds_ptr, rs_va, RS_C, DS_FIELD_R(ds_ptr, rs_va, RS_C) + (u32)n);
    ds_stack_restore(mark);
}
