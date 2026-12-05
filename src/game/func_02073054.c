/* Converted from lsw2-cpp (func_02073054) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_02073054(s32 arg0) {
    DS_FIELD_W(s32, DS_ADDR(data_020feb88), 0, arg0);
    if (!(DS_GLOBAL(s32, data_027e02a8) & 0x40)) {
        return;
    }
    if (DS_ICALL(DS_FIELD_R(ds_ptr, DS_FIELD_R(ds_ptr, DS_GLOBAL(ds_ptr, data_021092f4), 0), 0x1C), s32 (*)(ds_ptr), DS_GLOBAL(ds_ptr, data_021092f4)) != 0) {
        return;
    }
    if ((s32) DS_FIELD_R(s32, DS_ADDR(data_020feb88), 0) < (s32) (DS_FIELD_R(s32, DS_ADDR(data_020feb88), 4) - 1)) {
        return;
    }
    DS_ICALL(DS_FIELD_R(ds_ptr, DS_FIELD_R(ds_ptr, DS_GLOBAL(ds_ptr, data_0210b348), 0), 0x4C), void (*)(ds_ptr, s32), DS_GLOBAL(ds_ptr, data_0210b348), 0);
}
