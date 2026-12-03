/* Converted from lsw2-cpp (func_020062b4) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

s32 func_020062b4(ds_ptr arg0) {
    s32 var_r4 = 0;
    s32 var_r5 = 0;
    do {
        u16 slot = DS_FIELD_R(u16, arg0, 0x6E8u + (u32)var_r5 * 2u);
        if (slot != 0xFA) {
            var_r4 |= DS_FIELD_R(s32, (ds_ptr)func_0208dad8(slot), 0x10);
        }
        var_r5++;
    } while (var_r5 < 5);
    {
        u8 temp_r2 = DS_FIELD_R(u8, arg0, 0x6C3);
        if (temp_r2 != 0x28) {
            var_r4 |= DS_FIELD_R(s32, DS_ADDR(data_020f6bc4), (u32)temp_r2 * 0x24u);
        }
    }
    return var_r4;
}
