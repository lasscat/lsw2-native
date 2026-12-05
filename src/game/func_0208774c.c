/* Converted from lsw2-cpp (func_0208774c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_0208774c(ds_ptr arg0) {
    ds_ptr temp_r0;
    ds_ptr vtbl;
    ds_ptr slot;

    if (func_02060198(DS_ADDR(data_02102900)) != 0) {
        return;
    }
    if (func_02087844(arg0) == 0) {
        temp_r0 = DS_FIELD_R(ds_ptr, arg0, 0xC4);
        if (temp_r0 != 0) {
            vtbl = DS_FIELD_R(ds_ptr, temp_r0, 0);
            slot = DS_FIELD_R(ds_ptr, vtbl, 8);
            DS_ICALL(slot, void (*)(ds_ptr), temp_r0);
        }
    }
    func_02087bf4(arg0);
    func_02072f94();
}
