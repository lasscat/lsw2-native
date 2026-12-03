/* Converted from lsw2-cpp (func_020045c8) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

// Maps the object's mode (kind) to a state id, then re-seeds the position of the
// object's own timeline and of every active slot item via a virtual call (slot 0x24).

enum {
    STATE_NONE = 0xf5,
    FIXED_ONE = 0x1000,
    FIXED_SHIFT = 12,
    SLOT_COUNT = 10,
};

void func_020045c8(ds_ptr self) {
    s32 pos; // timeline position; name guessed from callers
    s32 tmp;
    s32 state; // state id; name guessed from callers
    bool saved;
    s32 i;
    u16 kind;
    ds_ptr item;
    ds_ptr q;
    s32 v;

    kind = DS_FIELD_R(u16, self, 0x182);
    state = STATE_NONE;
    if (kind == 0 || kind == 9) {
        state = 0;
    } else if (kind == 1 || kind == 10) {
        state = 1;
    } else if (kind == 6 || kind == 11) {
        state = 6;
    }
    if (state == STATE_NONE) {
        return;
    }
    if (DS_FIELD_R(ds_ptr, self, 0x148) != 0u) {
        pos = DS_FIELD_R(s32, DS_FIELD_R(ds_ptr, self, 0x148), 0);
    } else {
        pos = 0;
    }
    saved = (DS_FIELD_R(u16, self, 0x186) & 2u) != 0u;
    DS_FIELD_R(u16, self, 0x186) &= ~2u;
    DS_VCALL(self, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), self, state,
             (DS_FIELD_R(u16, self, 0x14e) >> 2) & 1, 1, 0);
    func_0209f948(self + 0xd4u, pos);
    for (i = 0; i < SLOT_COUNT; i++) {
        item = DS_FIELD_R(ds_ptr, self, 0x1d0 + (u32)i * 0x28u);
        if (item != 0u && (DS_FIELD_R(u16, item, 0x7a) & 1u) == 1u) {
            q = DS_FIELD_R(ds_ptr, item, 0x74);
            if (q != 0u) {
                v = DS_FIELD_R(u16, DS_FIELD_R(ds_ptr, q, 8), 4) << FIXED_SHIFT;
            } else {
                v = 0;
            }
            if (pos < v) {
                func_0209f948(item, pos);
            } else {
                if (q != 0u) {
                    v = DS_FIELD_R(u16, DS_FIELD_R(ds_ptr, q, 8), 4) << FIXED_SHIFT;
                } else {
                    v = 0;
                }
                tmp = v - FIXED_ONE;
                func_0209f948(item, tmp);
            }
        }
    }
    if (saved) {
        DS_FIELD_R(u16, self, 0x186) |= 2u;
    } else {
        DS_FIELD_R(u16, self, 0x186) &= ~2u;
    }
}
