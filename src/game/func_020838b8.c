/* Converted from lsw2-cpp (func_020838b8) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    u8 pad[0x88];
    u8 id;
    u8 sub;} Item;

typedef struct {
    u8 id;
    u8 sub;} Slot;

typedef struct {
    u8 pad[0x1d];
    u8 ids[3];
    Slot slots[3];} Owner;

static inline s32 slot_matches(Slot *slot, ds_ptr item_va) {
    s32 match = 0;

    if (slot->id == DS_FIELD_R(u8, item_va, 0x88) && slot->sub == DS_FIELD_R(u8, item_va, 0x89)) {
        match = 1;
    }
    return match;
}

s32 func_020838b8(ds_ptr arg0_va, ds_ptr arg1_va) {
    Owner *arg0 = (arg0_va != 0u) ? DS_PTR(Owner, arg0_va) : NULL;
    Item *arg1 = (arg1_va != 0u) ? DS_PTR(Item, arg1_va) : NULL;
    s32 i;
    s32 j;
    s32 found;

    if (arg1->sub != 0) {
        for (i = 0; i < 3; i++) {
            if (arg1->id == arg0->ids[i]) {
                return 1;
            }
        }
        for (j = 0; j < 3; j++) {
            found = 0;
            if (slot_matches(&arg0->slots[j], arg1_va)) {
                found = 1;
            }
            if (found) {
                return 1;
            }
        }
    }
    return 0;
}
