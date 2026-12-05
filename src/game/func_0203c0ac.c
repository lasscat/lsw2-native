/* Converted from lsw2-cpp (func_0203c0ac) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

s32 func_0203c0ac(ds_ptr obj) {
    ds_ptr child;
    ds_ptr sub;

    DS_FIELD_W(ds_ptr, obj, 0, DS_ADDR(data_020fe1b0));
    DS_FIELD_W(ds_ptr, DS_FIELD_R(ds_ptr, obj, 4), 0x690, 0);
    child = DS_FIELD_R(ds_ptr, obj, 0x10);
    if (child != 0) {
        sub = DS_FIELD_R(ds_ptr, child, 4);
        if (sub != 0) {
            if (sub != 0) {
                DS_FIELD_W(u8, sub, 0x5D6, 0);
                sub = DS_FIELD_R(ds_ptr, child, 4);
                DS_FIELD_W(s32, sub, 8, DS_FIELD_R(s32, sub, 8) | 0x20);
            }
            DS_FIELD_W(ds_ptr, child, 4, 0);
        }
        func_0205e84c((s32) child);
    }
    return obj;
}
