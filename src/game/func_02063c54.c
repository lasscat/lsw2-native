/* Converted from lsw2-cpp (func_02063c54) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

s32 func_02063c54(ds_ptr arg0, s32 index, s32 arg2) {
    ds_ptr mark;
    ds_ptr buf;
    s32 v;

    if (DS_FIELD_R(u8, arg0, 0x48 + index) == 0) {
        mark = ds_stack_mark();
        buf  = ds_stack_alloc(12);
        DS_FIELD_W(s32, buf, 0, 0);
        DS_FIELD_W(s32, buf, 4, 0);
        DS_FIELD_W(s32, buf, 8, 0);
        v = func_020b9584((u16)arg2, buf);
        DS_FIELD_W(s32, arg0, ((u32)index << 2) + 0x38, v);
        DS_FIELD_W(u8, arg0, (u32)index + 0x4C, (u8)(DS_FIELD_R(u8, arg0, 0x60) - 1));
        ds_stack_restore(mark);
    }

    DS_FIELD_W(u8, arg0, 0x48 + index, (u8)(DS_FIELD_R(u8, arg0, 0x48 + index) + 1));
    return DS_FIELD_R(s32, arg0, ((u32)index << 2) + 0x38);
}
