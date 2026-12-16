/* Converted from lsw2-cpp (func_02090c1c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

enum {
    STATE_READY = 4,
    SLOT_COUNT  = 4,
};

/* Per-frame update of an object: clears the pending flag when the global state reaches 4, runs the
   sub-updates if a child (+0x68) is attached, then notifies each of the 4 slot pointers (+0x4c). */
void func_02090c1c(ds_ptr obj_va) {
    s32 state; /* global state value, 0 if no global block */
    ds_ptr child;
    s32 i;

    if (DS_FIELD_R(u8, obj_va, 0x48) != 0 && DS_FIELD_R(u8, DS_ADDR(data_02106d90), 0xc28) != 0) {
        ds_ptr node = DS_FIELD_R(ds_ptr, DS_ADDR(data_02102900), 0x0);
        state = (node != 0u) ? DS_FIELD_R(s32, node, 0x4) : 0;
        if (state == STATE_READY) {
            func_0208cecc((s32) node);
            DS_FIELD_W(u8, obj_va, 0x48, 0);
        }
    }
    child = DS_FIELD_R(ds_ptr, obj_va, 0x68);
    if (child != 0u) {
        func_02093700(obj_va);
        func_02093a00(obj_va);
        func_0208fb24(child);
        if (DS_FIELD_R(u8, obj_va, 0x925) != 0) {
            game_party_swap_nearby_slots(obj_va);
            DS_FIELD_W(u8, obj_va, 0x925, 0);
        } else if (DS_FIELD_R(s32, obj_va, 0x928) != 0) {
            game_party_replace_with_target(obj_va);
            DS_FIELD_W(s32, obj_va, 0x928, 0);
        }
        if (DS_FIELD_R(u8, DS_ADDR(data_021027f8), 0x2a) == 0) {
            game_party_poll_triggers(obj_va);
        }
        func_020914d0(obj_va);
        func_0209679c(obj_va);
        game_party_tick_pending_swaps(obj_va);
        for (i = 0; i < SLOT_COUNT; i++) {
            ds_ptr slot = DS_FIELD_R(ds_ptr, (u32)obj_va + (u32)i * 4, 0x4c);
            if (slot != 0u) {
                func_0200e890(slot, (s32) DS_ADDR(data_021019f4));
            }
        }
    }
    func_020612ac(DS_ADDR(data_027e03a0));
    func_0208d5dc((u32)obj_va + 0x94);
}
