/* Converted from lsw2-cpp (func_0205f168) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

// Partial interface for the object that owns the helper slot at 0x24.
// Declarations only: the original vtables stay in the ROM data.
/* Lowered decl-only C++ vtable class Obj5F1 to DS_VCALL */

// Partial interface for the helper object stored at offset 0x24.
/* Lowered decl-only C++ vtable class Helper5F1 to DS_VCALL */

void game_state_step_slot(ds_ptr arg0, s32 index) {
    // Declaration order matters: it decides the r4/r5 split of the two
    // pointers in the generated code (helper in r5, obj in r4).
    ds_ptr helper;
    ds_ptr obj;

    game_state_flush_slot_messages(arg0);
    if (DS_FIELD_R(u32, arg0, index * 32 + 0x48) != 0) {
        return;
    }
    obj = (ds_ptr) DS_FIELD_R(u32, arg0, index * 4);
    if (obj == 0) {
        return;
    }
    helper = (ds_ptr) DS_FIELD_R(ds_ptr, obj, 0x24);
    if (helper != 0) {
        if (DS_FIELD_R(u16, helper, 0x8) & 1) {
            game_state_clear_substate(obj);
            helper = 0;
        }
    }
    if ((DS_FIELD_R(u32, obj, 0x20) & 2) == 0) {
        DS_VCALL(obj, 0x0cu, void (*)(ds_ptr), obj);
    }
    if (helper != 0) {
        DS_VCALL(helper, 0x08u, void (*)(ds_ptr), helper);
    }
}
