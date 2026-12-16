/* Converted from lsw2-cpp (func_0205f45c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x0205f45c (196 bytes).
 *
 * func_0205f45c(mgr, idx):
 *   state byte at mgr+0x90+idx must be 1, then becomes 3;
 *   entry = mgr + idx*0x20, fields at +0x48/0x4c/0x50/0x54;
 *   objects[idx] (mgr + idx*4) = func_0205f574(...);
 *   entry+0x48 = 0; DS_VCALL(object, slot 0x08); func_0205ffb8(mgr);
 *   global &= ~(4 << idx); if (entry+0x64 == 0) func_02063a90(idx, 0);
 *   global |= 0x10 << idx.
 */
/* Lowered decl-only C++ vtable class CreatedF45C to DS_VCALL */

void game_state_create_slot(ds_ptr mgr, s32 idx) {
    ds_ptr state_base = (ds_ptr)((u32)mgr + 0x90u);
    if (DS_FIELD_R(u8, state_base, (u32)idx) != 1u) {
        return;
    }
    DS_FIELD_W(u8, state_base, (u32)idx, 3u);

    ds_ptr entry = (ds_ptr)((u32)mgr + (u32)idx * 0x20u);
    ds_ptr obj = game_state_create_object(mgr,
                               (u32)DS_FIELD_R(s32, entry, 0x48),
                               DS_FIELD_R(s32, entry, 0x4c),
                               DS_FIELD_R(s32, entry, 0x50),
                               DS_FIELD_R(s32, entry, 0x54));

    ds_ptr obj_slot = (ds_ptr)((u32)mgr + (u32)idx * 4u);
    DS_FIELD_W(ds_ptr, obj_slot, 0, obj);
    DS_FIELD_W(s32, entry, 0x48, 0);

    DS_VCALL(obj, 0x8u, void (*)(ds_ptr), obj);

    game_state_flush_slot_messages(mgr);

    DS_GLOBAL(s32, data_027e02a8) =
        (s32)((u32)DS_GLOBAL(s32, data_027e02a8) & ~(4u << (u32)idx));

    if (DS_FIELD_R(s32, entry, 0x64) == 0) {
        func_02063a90(idx, 0);
    }

    DS_GLOBAL(s32, data_027e02a8) =
        (s32)((u32)DS_GLOBAL(s32, data_027e02a8) | (0x10u << (u32)idx));
}
