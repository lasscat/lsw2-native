/* Converted from lsw2-cpp (func_0200c28c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_0200c28c(ds_ptr arg0, s32 arg1, ...) {
    u32 i;
    ds_ptr elem;
    ds_ptr sub;
    s8 idx;
    ds_ptr node;

    for (i = 0; i < 0xC; i++) {
        elem = arg0 + (u32)(i * 0x28);
        sub  = elem + 0x100;
        idx  = DS_FIELD_R(s8, sub, 0xE1);
        node = DS_FIELD_R(ds_ptr, elem, 0x1D0);
        if (node != 0 && idx != -1) {
            ds_ptr other = arg0 + (u32)(idx * 0x38);
            if (DS_FIELD_R(u8, other, 0x3CC) != 0 &&
                DS_FIELD_R(u8, elem, 0x1DF) != 0) {
                func_01ffad38(node, arg1, arg0);
                func_0200c31c((s32)arg0, (s32)i);
            }
        }
    }
    func_02010384(arg0, arg1);
}
