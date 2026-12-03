/* Converted from lsw2-cpp (func_02059a24) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_02059a24(s32 arg0, ds_ptr arg1) {
    u16 temp_r3;

    DS_FIELD_W(u16, DS_ADDR(data_027e0874), 0x44, (u16) DS_FIELD_R(u8, arg1, 5));
    DS_FIELD_W(s16, DS_ADDR(data_027e0874), 0x46, (s16) DS_FIELD_R(s16, arg1, 2));
    if (DS_FIELD_R(u8, arg1, 4) == 1) {
        DS_FIELD_W(s8, DS_ADDR(data_027e0874), 0x40, 1);
        G3X_SetFog(1, 0, DS_FIELD_R(u16, DS_ADDR(data_027e0874), 0x44), (u16) DS_FIELD_R(s16, DS_ADDR(data_027e0874), 0x46));
    } else {
        DS_FIELD_W(s8, DS_ADDR(data_027e0874), 0x40, 0);
        G3X_SetFog(0, 0, DS_FIELD_R(u16, DS_ADDR(data_027e0874), 0x44), (u16) DS_FIELD_R(s16, DS_ADDR(data_027e0874), 0x46));
    }
    temp_r3                                = DS_FIELD_R(u16, arg1, 0);
    DS_FIELD_W(u16, DS_ADDR(data_027e0874), 0x42, (u16) ((temp_r3 & 0x1F) | ((u32) (((s32) temp_r3 >> 5) << 0x1B) >> 0x16) |
                                                    ((u32) (((s32) temp_r3 >> 0xA) << 0x1B) >> 0x11)));
    DS_MMIO_W32(0x04000358u, DS_FIELD_R(u16, DS_ADDR(data_027e0874), 0x42) | 0x1F0000);
}
