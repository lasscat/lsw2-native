/* Converted from lsw2-cpp (func_02089ba8) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_02089ba8(ds_ptr self) {
    u8 i;

    DS_UNUSED(self);

    for (i = 0; i < 4u; i++) {
        ds_ptr slot = DS_FIELD_R(ds_ptr, DS_ADDR(data_0210930c), 0x4Cu + (u32)i * 4u);
        if (slot != 0) {
            u16 yaw = DS_FIELD_R(u16, slot, 0xCA);
            game_party_swap_slot_character(DS_ADDR(data_0210930c), (s32)i, 0);
            slot = DS_FIELD_R(ds_ptr, DS_ADDR(data_0210930c), 0x4Cu + (u32)i * 4u);
            if (DS_FIELD_R(u16, slot, 0xCA) != yaw) {
                DS_FIELD_W(u16, slot, 0xCA, yaw);
                DS_FIELD_W(u8, slot, 0xD0, 1u);
            }
            slot = DS_FIELD_R(ds_ptr, DS_ADDR(data_0210930c), 0x4Cu + (u32)i * 4u);
            DS_FIELD_W(u16, slot, 0x6B4, yaw);
            slot = DS_FIELD_R(ds_ptr, DS_ADDR(data_0210930c), 0x4Cu + (u32)i * 4u);
            DS_FIELD_W(s16, slot, 0x6B6, 4);
        } else {
            ds_ptr slot0 = DS_FIELD_R(ds_ptr, DS_ADDR(data_0210930c), 0x4C);
            game_party_spawn_slot_actor(DS_ADDR(data_0210930c), (s32)i, 0, (s32)(slot0 + 0xB0u), 0u);
        }
    }
    DS_GLOBAL(u32, data_02104d90) = (DS_GLOBAL(u32, data_02104d90) & ~1u) | 1u;
}
