/* Converted from lsw2-cpp (func_020081f0) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

s32 func_020081f0(ds_ptr obj_va) {
    ds_ptr obj = obj_va;
    s32 i;
    DS_FIELD_W(s32, obj, 0x18, -1);
    for (i = 0; i < 2; i++) {
        DS_FIELD_W(s32, obj, ((u32)i << 2) + 0x10, 0);
        DS_FIELD_W(s32, obj, (u32)i << 2, 0);
    }
    if (DS_FIELD_R(u16, DS_ADDR(data_021019c0), 0) == 0) {
        DS_FIELD_W(u16, DS_ADDR(data_021019c0), 0, (u16)func_02007f58());
    }
    return (s32)obj;
}
