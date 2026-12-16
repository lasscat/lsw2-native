/* Converted from lsw2-cpp (func_020927f0) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void game_party_replace_with_target(ds_ptr self) {
    ds_ptr target = DS_FIELD_R(ds_ptr, self, 0x928);
    ds_ptr slot;
    u32 flags;
    u32 idx;
    s32 ready;
    u32 id = DS_FIELD_R(u8, target, 0x5da);

    if (DS_FIELD_R(u8, target, 0x40) == 0 || ((flags = DS_FIELD_R(u32, target, 8)) & 2) == 2 || (flags & 0x800) == 0x800) {
        return;
    }
    if ((flags & 1) != 1) {
        return;
    }
    idx = DS_FIELD_R(u8, self, 0x92d);
    if (id == idx) {
        return;
    }
    slot  = DS_FIELD_R(ds_ptr, self + idx * 4, 0x4c);
    ready = (((DS_FIELD_R(u32, slot, 8) & 0x803) == 1) & DS_FIELD_R(u8, slot, 0x40)) != 0;
    if (ready == 0) {
        return;
    }
    game_party_replace_slot_entity(self, (s32)idx, target);
    slot = DS_FIELD_R(ds_ptr, self + DS_FIELD_R(u8, self, 0x92d) * 4, 0x4c);
    if (slot == 0) {
        return;
    }
    func_020b95bc(0xa8, slot);
}
