/* Converted from lsw2-cpp (func_02038314) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_02038314(ds_ptr arg0) {
    ds_ptr temp_r0;

    if (DS_FIELD_R(u8, arg0, 0xD) != 1) {
        return;
    }
    temp_r0 = DS_FIELD_R(ds_ptr, arg0, 4);
    if (((u32) (DS_FIELD_R(u16, temp_r0, 0x14E) << 0x1E) >> 0x1F) != 1) {
        return;
    }
    func_02004b78(temp_r0, 5);
    DS_FIELD_W(u8, arg0, 0xC, (u8) (DS_FIELD_R(u8, arg0, 0xC) | 1));
}
