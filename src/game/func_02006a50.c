/* Converted from lsw2-cpp (func_02006a50) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_02006a50(s32 arg0, s32 arg1) {
    u16 temp_r0;
    ds_ptr temp_r0_2;
    u8 slot;

    temp_r0 = DS_FIELD_R(u16, (u32)arg0 + (u32)arg1 * 2u, 0x6E8u);
    if (temp_r0 == 0xFAu) {
        return;
    }
    temp_r0_2 = func_0208dad8((u32)temp_r0);
    slot = DS_FIELD_R(u8, temp_r0_2, 9u);
    if (DS_FIELD_R(s32, (u32)arg0 + (u32)slot * 0x28u, 0x1D0u) != 0) {
        func_0200c7dc(arg0, (s32)slot);
    }
    DS_FIELD_W(u16, (u32)arg0 + (u32)DS_FIELD_R(u8, temp_r0_2, 8u) * 2u, 0x6E8u, 0xFAu);
}
