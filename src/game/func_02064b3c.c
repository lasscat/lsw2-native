/* Converted from lsw2-cpp (func_02064b3c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_02064b3c(ds_ptr arg0, ds_ptr arg1_va, ds_ptr arg2, s32 arg3, s32 arg4) {
    ds_ptr mark = ds_stack_mark();
    ds_ptr buf = ds_stack_alloc(0x4u);
    s16 h;
    ds_ptr p;

    p = game_text_decode_string(arg3);
    h = (s16) func_020658c8(arg2, p);
    DS_FIELD_W(s16, buf, 0x0, (s16) func_02065840(arg2, p));
    DS_FIELD_W(s16, buf, 0x2, h);
    if (arg4 == 1) {
        DS_FIELD_W(s16, arg1_va, 0x0,
                   (s16) (DS_FIELD_R(s16, arg1_va, 0x0) - (DS_FIELD_R(s16, buf, 0x0) + 1) / 2));
    } else if (arg4 == 2) {
        DS_FIELD_W(s16, arg1_va, 0x0,
                   (s16) (DS_FIELD_R(s16, arg1_va, 0x0) - DS_FIELD_R(s16, buf, 0x0)));
    }
    func_02064b10(arg0, arg1_va, buf);
    ds_stack_restore(mark);
}
