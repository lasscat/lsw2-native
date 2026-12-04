/* Converted from lsw2-cpp (func_0202915c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_0202915c(s32 a0, s32 a1) {
    ds_ptr mark = ds_stack_mark();
    ds_ptr h = ds_stack_alloc((u32)sizeof(s32));

    func_020290e0(h, a0, a1);
    func_02029120(a0, DS_FIELD_R(u16, h, 0));
    ds_stack_restore(mark);
}
