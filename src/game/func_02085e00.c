/* Converted from lsw2-cpp (func_02085e00) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void game_save_write_slot_record(ds_ptr arg0, ds_ptr arg1) {
    u32 var_r4;
    ds_ptr temp_r2;
    var_r4                    = 0;
    DS_FIELD_W(s32, arg1, 0, 0x88CC44FF);
    do {
        temp_r2 = DS_FIELD_R(ds_ptr, DS_ADDR(data_0210930c), ((u32)(0x13u + var_r4) << 2));
        if (temp_r2 != 0u) {
            DS_FIELD_W(u16, arg1, ((u32)(2u + var_r4) << 1), (u16) DS_FIELD_R(u8, temp_r2, 0x6BB));
        } else {
            DS_FIELD_W(u16, arg1, ((u32)(2u + var_r4) << 1), 0x64u);
        }
        var_r4 += 1;
    } while (var_r4 < 2U);
    DS_FIELD_W(u8, arg1, 8, (u8) DS_FIELD_R(u8, arg0, 0x455D));
    DS_FIELD_W(u8, arg1, 9, (u8) DS_FIELD_R(u8, arg0, 0x455E));
    game_save_stream_write(arg1, 0xC);
}
