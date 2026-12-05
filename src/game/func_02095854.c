/* Converted from lsw2-cpp (func_02095854) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_02095854(ds_ptr self) {
    ds_ptr mark = ds_stack_mark();
    ds_ptr sp_buf = ds_stack_alloc(28u);
    ds_ptr sp0 = sp_buf;
    ds_ptr sp4 = sp_buf + 4u;
    ds_ptr sp8 = sp_buf + 8u;
    ds_ptr spC = sp_buf + 12u;
    ds_ptr sp10 = sp_buf + 16u;

    DS_UNUSED(self);

    DS_FIELD_W(s32, spC, 0, 3);
    NNS_G3dGeBufferOP_N(0x10u, spC, 1u);
    NNS_G3dGeBufferOP_N(0x15u, 0, 0u);
    DS_FIELD_W(s32, sp8, 0, 2);
    NNS_G3dGeBufferOP_N(0x10u, sp8, 1u);
    MTX_Identity33_(DS_ADDR(data_027e0cd0));
    DS_FIELD_W(u32, DS_ADDR(NNS_G3dGlb), 0xFC,
               DS_FIELD_R(u32, DS_ADDR(NNS_G3dGlb), 0xFC) & ~0xA4u);
    func_020c42dc(DS_ADDR(data_020ff9b4));
    DS_FIELD_W(s32, sp10, 0, 0x1000);
    DS_FIELD_W(s32, sp10, 4, 0x1000);
    DS_FIELD_W(s32, sp10, 8, 0x1000);
    func_020c4304(sp10);
    func_020c4234();
    DS_FIELD_W(s32, sp4, 0, 0x7FFFFFFF);
    NNS_G3dGeBufferOP_N(0x30u, sp4, 1u);
    DS_FIELD_W(s32, sp0, 0, 0xFFFF);
    NNS_G3dGeBufferOP_N(0x31u, sp0, 1u);

    ds_stack_restore(mark);
}
