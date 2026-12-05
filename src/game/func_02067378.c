/* Converted from lsw2-cpp (func_02067378) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_02067378(ds_ptr arg0, ds_ptr arg1, ds_ptr arg2) {
    ds_ptr base;
    ds_ptr offsets;
    ds_ptr data;
    u32 i;

    if (DS_FIELD_R(u16, arg0, 0x1E) == 0) {
        return;
    }
    base = DS_FIELD_R(ds_ptr, arg1, 0xC);
    if (base != 0) {
        base = func_020e4600(base, DS_FIELD_R(u16, arg0, 0x1E), 8, 0,
                             DS_ADDR(func_02067b20), 0);
    }
    DS_FIELD_W(ds_ptr, arg0, 0x10, base);
    DS_FIELD_W(ds_ptr, arg1, 0xC,
               (ds_ptr)((u32)DS_FIELD_R(ds_ptr, arg1, 0xC) +
                        (u32)(DS_FIELD_R(u16, arg0, 0x1E) * 8 + 8)));
    offsets = (ds_ptr)((u32)arg2 + 0x10 + (u32)DS_FIELD_R(u16, arg2, 0xE));
    data = (ds_ptr)((u32)offsets + (u32)DS_FIELD_R(u16, arg0, 0x1E) * 2);
    for (i = 0; i < DS_FIELD_R(u16, arg0, 0x1E); i++) {
        func_02067b30(
            (ds_ptr)((u32)DS_FIELD_R(ds_ptr, arg0, 0x10) + (u32)i * 8),
            (s8)DS_FIELD_R(u8, data, i),
            (s32)((u32)offsets + (u32)DS_FIELD_R(u16, offsets, (u32)i * 2)));
    }
}
