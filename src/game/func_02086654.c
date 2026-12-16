/* Converted from lsw2-cpp (func_02086654) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void game_save_unlock_extra(ds_ptr self, s32 arg1) {
    u16 i;
    u32 idx;
    u32 bit;
    u32 msk;
    ds_ptr bits_base = self + 0x114u + 0x4400u;
    u32 slot;

    bit  = (u32) arg1 & 0x1fu;
    msk  = 1u << bit;
    idx  = arg1 >> 5;
    slot = idx * 4u;
    DS_FIELD_W(u32, bits_base, slot,
               (DS_FIELD_R(u32, bits_base, slot) & ~msk) | msk);

    for (i = 0; i < 250; i++) {
        u32 off = (u32) i * 4u;
        if (DS_FIELD_R(u8, DS_ADDR(data_020f4910), off) == 3 &&
            DS_FIELD_R(s16, DS_ADDR(data_020f4910), off + 2u) == arg1) {
            func_020865ac(self, i);
        }
    }
    for (i = 0; i < 40; i++) {
        u32 off = (u32) i * 0x24u;
        if (DS_FIELD_R(u16, DS_ADDR(data_020f6ba8), off + 0x20u) == 3 &&
            DS_FIELD_R(u16, DS_ADDR(data_020f6ba8), off + 0x22u) == arg1) {
            func_02086600(self, i);
        }
    }
}
