/* Converted from lsw2-cpp (func_020ac6a8) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

u32 func_020ac6a8(ds_ptr arg0, s32 arg1) {
    u16 temp_r0;
    u32 temp_r0_2;

    temp_r0_2 = (u32) (DS_FIELD_R(u16, arg0, 0x52) << 0x1C) >> 0x1F;
    if (temp_r0_2 != 0) {
        return temp_r0_2;
    }
    MTX_Identity33_(DS_ADDR(data_027e0cd0));
    DS_FIELD_W(s32, DS_ADDR(NNS_G3dGlb), 0xFC, (s32) (DS_FIELD_R(s32, DS_ADDR(NNS_G3dGlb), 0xFC) & ~0xA4));
    func_020c42dc(DS_ADDR(data_020ff9b4));
    ds_ptr mark = ds_stack_mark();
    ds_ptr args = ds_stack_alloc(0x14u);
    s32 *vec = DS_PTR(s32, args + 8u);
    vec[0] = 0x1000;
    vec[1] = 0x1000;
    vec[2] = 0x1000;
    func_020c4304(args + 8u);
    DS_FIELD_W(s32, args, 4u, 3);
    NNS_G3dGeBufferOP_N(0x10, args + 4u, 1);
    NNS_G3dGeBufferOP_N(0x15, 0, 0);
    DS_FIELD_W(s32, args, 0u, 2);
    NNS_G3dGeBufferOP_N(0x10, args, 1);
    ds_stack_restore(mark);
    MI_Copy64B(func_020acf58(arg1), DS_ADDR(data_027e0c1c));
    DS_FIELD_W(s32, DS_ADDR(NNS_G3dGlb), 0xFC, (s32) (DS_FIELD_R(s32, DS_ADDR(NNS_G3dGlb), 0xFC) & ~0x50));
    MTX_Copy44To43_(func_020ace3c(arg1), DS_ADDR(data_027e0c60));
    DS_FIELD_W(s32, DS_ADDR(NNS_G3dGlb), 0xFC, (s32) (DS_FIELD_R(s32, DS_ADDR(NNS_G3dGlb), 0xFC) & ~0xE8));
    func_020c4234();
    NNS_G3dGeFlushBuffer();
    DS_FIELD_W(s16, arg0, 0x56, 0);
    temp_r0                      = DS_FIELD_R(u16, arg0, 0x52) | 8;
    DS_FIELD_W(u16, arg0, 0x52, temp_r0);
    return (u32) temp_r0;
}
