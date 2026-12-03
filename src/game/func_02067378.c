/* Converted from lsw2-cpp (func_02067378) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_02067378(ds_ptr arg0, ds_ptr arg1, ds_ptr arg2) {
    void *base;
    u16 *offsets;
    u8 *data;
    u32 i;

    if (DS_FIELD_R(u16, arg0, 0x1e) == 0) {
        return;
    }
    base = DS_FIELD_R(ds_ptr, arg1, 0xc);
    if (base != 0) {
        base = func_020e4600(base, DS_FIELD_R(u16, arg0, 0x1e), 8, 0, func_02067b20, 0);
    }
    DS_FIELD_W(ds_ptr, arg0, 0x10, base);
    DS_FIELD_W(ds_ptr, arg1, 0xc, DS_FIELD_R(ds_ptr, arg1, 0xc) + (DS_FIELD_R(u16, arg0, 0x1e) * 8 + 8));
    offsets                        = (u16 *) (arg2 + 0x10 + DS_FIELD_R(u16, arg2, 0xe));
    data                           = (u8 *) offsets + DS_FIELD_R(u16, arg0, 0x1e) * 2;
    for (i = 0; i < DS_FIELD_R(u16, arg0, 0x1e); i++) {
        func_02067b30((u8 *) DS_FIELD_R(ds_ptr, arg0, 0x10) + i * 8, data[i], (u8 *) offsets + offsets[i]);
    }
}
