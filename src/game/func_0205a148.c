/* Converted from lsw2-cpp (func_0205a148) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_0205a148(ds_ptr arg0) {
    u32 color0;
    u32 sizeT;
    u32 sizeS;
    u32 offset;
    s32 fmt;
    ds_ptr sp_mark;
    ds_ptr sp0_va;

    if (DS_FIELD_R(u8, arg0, 9) == 0) {
        return;
    }
    offset = (DS_FIELD_R(u32, arg0, 0x10) & 0xFFFF) << 3;
    fmt    = DS_FIELD_R(s32, arg0, 0xC);
    switch (fmt) {
        case 1:
        case 6:
            color0 = 0;
            break;
        default:
            color0 = 1;
            break;
    }
    sizeT   = func_0205a2a8(arg0);
    sizeS   = func_0205a208(arg0);
    sp_mark = ds_stack_mark();
    sp0_va  = ds_stack_alloc(4u);
    DS_PTR(u32, sp0_va)[0] = (offset >> 3) | (DS_FIELD_R(s32, arg0, 0xC) << 26) | 0x40000000 | (sizeS << 20) | (sizeT << 23) | (color0 << 29);
    NNS_G3dGeBufferOP_N(0x2A, sp0_va, 1);
    ds_stack_restore(sp_mark);
}
