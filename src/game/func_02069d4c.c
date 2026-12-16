/* Converted from lsw2-cpp (func_02069d4c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

s32 func_02069d4c(ds_ptr arg0, s32 arg1) {
    ds_ptr temp_r2;
    ds_ptr temp_r2_2;

    game_save_set_active_slot(DS_ADDR(data_02104d90), (s8)arg1);
    if (game_save_store_slot((s32)DS_ADDR(data_02104d90), (u8)arg1) == 0) {
        return 0;
    }
    temp_r2 = DS_FIELD_R(ds_ptr, arg0, 4);
    DS_FIELD_R(u32, temp_r2, 0x20) |= 4u;
    temp_r2_2 = DS_FIELD_R(ds_ptr, DS_FIELD_R(ds_ptr, arg0, 4), 0x24);
    DS_FIELD_R(u16, temp_r2_2, 8) |= 1u;
    return 1;
}
