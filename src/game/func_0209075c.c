/* Converted from lsw2-cpp (func_0209075c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_0209075c(ds_ptr arg0, s32 arg1) {
    u8 *p = DS_PTR(u8, arg0 + 0x3E8 + ((u32)arg1 << 3));

    if (--*(s32 *) p == 0) {
        if (p[6] != 0) {
            func_0206763c(DS_FIELD_R(s32, DS_FIELD_R(ds_ptr, arg0, 0x38C), 4) + 0x28, p[6]);
        }
        if (p[7] != 0) {
            func_020675d8(DS_FIELD_R(s32, DS_FIELD_R(ds_ptr, arg0, 0x38C), 4) + 0x28, p[7]);
        }
    }
    if (p[5] != 0) {
        func_020675d8(DS_FIELD_R(s32, DS_FIELD_R(ds_ptr, arg0, 0x38C), 4) + 0x28, p[5]);
    }
}
