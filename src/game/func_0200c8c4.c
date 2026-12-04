/* Converted from lsw2-cpp (func_0200c8c4) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

u16 func_0200c8c4(s32 arg0, s32 arg1) {
    s32 temp_ip;
    s8 temp_r3;
    ds_ptr temp_r0;

    temp_ip = (s32)((u32)arg1 * 0x28u + (u32)arg0);
    temp_r3 = DS_FIELD_R(s8, temp_ip, 0x1E1);
    if ((temp_r3 != -1) &&
        (DS_FIELD_R(u8, (s32)((u32)temp_r3 * 0x38u + (u32)arg0), 0x3CD) != 0)) {
        temp_r0 = DS_FIELD_R(ds_ptr, temp_ip, 0x1D0);
        if (temp_r0 != 0) {
            return DS_FIELD_R(u16, temp_r0, 0xAC);
        }
    }
    return 0x276U;
}
