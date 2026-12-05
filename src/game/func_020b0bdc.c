/* Converted from lsw2-cpp (func_020b0bdc) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

s32 func_020b0bdc(void) {
    ds_ptr temp_r4;

    if (DS_GLOBAL(ds_ptr, data_021092f4) == 0) {
        return 0;
    }
    temp_r4 = DS_VCALL(DS_GLOBAL(ds_ptr, data_021092f4), 0x4, ds_ptr (*)(ds_ptr), DS_GLOBAL(ds_ptr, data_021092f4));
    DS_FIELD_W(s16, temp_r4, 0x66, DS_VCALL(DS_GLOBAL(ds_ptr, data_0210b348), 0x28, s32 (*)(ds_ptr), DS_GLOBAL(ds_ptr, data_0210b348)));
    if (DS_VCALL(DS_GLOBAL(ds_ptr, data_021092f4), 0x24, s32 (*)(ds_ptr), DS_GLOBAL(ds_ptr, data_021092f4)) != 0) {
        func_020ad21c(temp_r4);
    }
    return DS_VCALL(DS_GLOBAL(ds_ptr, data_021092f4), 0xC, s32 (*)(ds_ptr), DS_GLOBAL(ds_ptr, data_021092f4));
}
