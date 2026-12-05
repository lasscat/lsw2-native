/* Converted from lsw2-cpp (func_02032740) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

s32 func_02032740(ds_ptr arg0, s32 arg1, s32 arg2) {
    s32 var_r2;
    ds_ptr temp_r0;
    ds_ptr temp_r1;

    if (arg1 == 0xB) {
        var_r2 = 0;
        if (DS_FIELD_R(u16, DS_FIELD_R(ds_ptr, arg0, 4), 0xC) & 2) {
            var_r2 = func_02062ae4(0xC);
        }
        temp_r0 = DS_FIELD_R(ds_ptr, arg0, 4);
        func_02005854(temp_r0,
                      DS_FIELD_R(u8, DS_ADDR(data_020f6bac), DS_FIELD_R(u8, temp_r0, 0x6C3) * 0x24),
                      var_r2, arg2, DS_FIELD_R(s32, arg0, 0x10));
        DS_FIELD_W(s8, arg0, 0x16, 1);
        temp_r1                          = DS_FIELD_R(ds_ptr, arg0, 4);
        DS_FIELD_W(u16, temp_r1, 0x186, (u16) (DS_FIELD_R(u16, temp_r1, 0x186) & ~8));
        DS_FIELD_W(u8, arg0, 0xC, (u8) (DS_FIELD_R(u8, arg0, 0xC) | 1));
        return 1;
    }
    return 0;
}
