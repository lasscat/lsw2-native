/* Converted from lsw2-cpp (func_0209289c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    u16 v;} HalfWordArg;

typedef struct {
    s32 v;} WordArg;

void game_party_swap_nearby_slots(ds_ptr self) {
    HalfWordArg ha;
    WordArg wa;
    u32 idx1;
    u32 idx2;
    ds_ptr slot;
    s32 ready1;
    s32 ready2;

    ha.v = 0x2aaa;
    wa.v = 0x14000;
    if (func_02017fb8(DS_FIELD_R(ds_ptr, self + (DS_FIELD_R(u8, self, 0x92d) << 2), 0x4C),
                      DS_FIELD_R(ds_ptr, self + (DS_FIELD_R(u8, self, 0x92c) << 2), 0x4C),
                      wa.v, ha.v) == 0) {
        return;
    }
    idx1   = DS_FIELD_R(u8, self, 0x92d);
    slot   = DS_FIELD_R(ds_ptr, self + (idx1 << 2), 0x4C);
    ready1 = (((DS_FIELD_R(u32, slot, 8) & 0x803) == 1) & DS_FIELD_R(u8, slot, 0x40)) != 0;
    idx2   = DS_FIELD_R(u8, self, 0x92c);
    slot   = DS_FIELD_R(ds_ptr, self + (idx2 << 2), 0x4C);
    ready2 = (((DS_FIELD_R(u32, slot, 8) & 0x803) == 1) & DS_FIELD_R(u8, slot, 0x40)) != 0;
    if (ready1 == 0 || ready2 == 0) {
        return;
    }
    game_party_swap_slots(self, idx1, idx2);
    slot = DS_FIELD_R(ds_ptr, self + (DS_FIELD_R(u8, self, 0x92d) << 2), 0x4C);
    if (slot == 0) {
        return;
    }
    func_020b95bc(0xa8, slot);
}
