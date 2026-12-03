/* Converted from lsw2-cpp (func_02006a50) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_02006a50(s32 arg0, s32 arg1) {
    s32 temp_r0;
    void *temp_r0_2;
    temp_r0 = DS_FIELD_R(u16, (arg0 + (arg1 * 2)), 0x6E8);
    if (temp_r0 == 0xFA) {
        return;
    }
    temp_r0_2 = func_0208dad8((u16) temp_r0);
    if (DS_FIELD_R(s32, ((DS_FIELD_R(u8, temp_r0_2, 9) * 0x28) + arg0), 0x1D0) != 0) {
        func_0200c7dc(arg0);
    }
    DS_FIELD_W(s16, (arg0 + (DS_FIELD_R(u8, temp_r0_2, 8) * 2)), 0x6E8, 0xFA);
}
