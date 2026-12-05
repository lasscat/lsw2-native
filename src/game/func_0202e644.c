/* Converted from lsw2-cpp (func_0202e644) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

ds_ptr func_0202e644(ds_ptr arg0) {
    ds_ptr stack_mark;
    ds_ptr frame;
    ds_ptr sp24;
    ds_ptr spC;
    ds_ptr temp_r0;

    stack_mark = ds_stack_mark();
    frame = ds_stack_alloc(0x30);
    sp24 = (ds_ptr)((u32)frame + 0x24);
    spC  = (ds_ptr)((u32)frame + 0xC);

    func_02018278(sp24, arg0, func_0202cb44(arg0 + 0x5E0u), 0x46, 0x46, 0xF, 0x28);
    func_0201812c(arg0, sp24, 0);
    func_020370ec(spC);
    DS_FIELD_W(s16, spC, 0, 0x1D);
    if (func_02062b3c(0x32) != 0) {
        DS_FIELD_W(s16, spC, 0, 0x1E);
    }
    DS_FIELD_W(s8, spC, 0xC, 0);
    DS_FIELD_W(s8, spC, 0xE, 1);
    DS_FIELD_W(s8, spC, 0xD, 0);
    temp_r0 = func_0205e80c(0x28, 3, 4);
    if (temp_r0 == 0u) {
        ds_stack_restore(stack_mark);
        return 0u;
    }
    func_02037128(temp_r0, (s32)arg0, spC);
    ds_stack_restore(stack_mark);
    return temp_r0;
}
