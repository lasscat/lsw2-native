/* Converted from lsw2-cpp (func_0206aecc) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_0206aecc(ds_ptr arg0) {
    if (func_020867ec(DS_ADDR(data_02104d90), 4) != 0) {
        return;
    }
    if (DS_FIELD_R(u8, arg0, 8) == 0) {
        return;
    }
    DS_FIELD_W(s8, arg0, 6, 0);
    DS_FIELD_W(s8, arg0, 7, 1);
    func_02060158(DS_ADDR(data_02102900), 0, 0x13, 0);
}
