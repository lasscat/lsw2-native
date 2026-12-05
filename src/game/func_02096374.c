/* Converted from lsw2-cpp (func_02096374) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_02096374(ds_ptr arg0, ds_ptr arg1) {
    ds_ptr mark;
    ds_ptr scratch;
    s32 x;

    if (arg1 != arg0 + 0x4u) {
        DS_FIELD_W(s32, arg1, 0x0u, DS_FIELD_R(s32, arg0, 0x4u));
        DS_FIELD_W(s32, arg1, 0x4u, DS_FIELD_R(s32, arg0, 0x8u));
        DS_FIELD_W(s32, arg1, 0x8u, DS_FIELD_R(s32, arg0, 0xcu));
    }
    mark = ds_stack_mark();
    scratch = ds_stack_alloc(0xcu);
    x = DS_FIELD_R(s32, arg0, 0x10u) >> 12;
    func_02007f24(scratch + 0x8u, 0.01 * (double)func_02062a7c(-x * 50, x * 50));
    DS_FIELD_W(s32, arg1, 0x0u,
               DS_FIELD_R(s32, arg1, 0x0u) + DS_FIELD_R(s32, scratch, 0x8u));
    x = DS_FIELD_R(s32, arg0, 0x18u) >> 12;
    func_02007f24(scratch + 0x4u, 0.01 * (double)func_02062a7c(-x * 50, x * 50));
    DS_FIELD_W(s32, arg1, 0x8u,
               DS_FIELD_R(s32, arg1, 0x8u) + DS_FIELD_R(s32, scratch, 0x4u));
    if (DS_FIELD_R(u8, arg0, 0x1fu) == 0u) {
        x = DS_FIELD_R(s32, arg0, 0x14u) >> 12;
        func_02007f24(scratch + 0x0u, 0.01 * (double)func_02062a7c(-x * 50, x * 50));
        DS_FIELD_W(s32, arg1, 0x4u,
                   DS_FIELD_R(s32, arg1, 0x4u) + DS_FIELD_R(s32, scratch, 0x0u));
    }
    ds_stack_restore(mark);
}
