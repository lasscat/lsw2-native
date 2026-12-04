/* Converted from lsw2-cpp (func_0208f730) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_0208f730(ds_ptr arg0, s32 arg1) {
    s32 var_lr;
    u8 temp_ip;

    var_lr = 0;
    do {
        temp_ip = *DS_PTR(u8, (u32)((u32)arg1 + (u32)var_lr));
        var_lr += 1;
        if (temp_ip != 0xFF) {
            DS_FIELD_W(s32, arg0, 0x1C, (s32) (DS_FIELD_R(s32, arg0, 0x1C) | (1 << temp_ip)));
        }
    } while (var_lr < 8U);
}
