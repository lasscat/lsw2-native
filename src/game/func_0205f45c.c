/* Converted from lsw2-cpp (func_0205f45c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x0205f45c (196 bytes).
 *
 * func_0205f45c(Manager *mgr, s32 idx)
 *   if (mgr->state[idx] != 1) return;              // state byte at +0x90
 *   mgr->state[idx] = 3;
 *   mgr->objects[idx] = func_0205f574(mgr,        // object pointer at +0x00
 *                                     entry->field_00, entry->field_04,
 *                                     entry->field_08, entry->field_0c);
 *   entry->field_00 = 0;
 *   DS_VCALL(mgr->objects[idx], 0x08u, void (*)(ds_ptr), mgr->objects[idx]);               // third vtable slot
 *   func_0205ffb8(mgr);
 *   DS_GLOBAL(s32, data_027e02a8) &= ~(4 << idx);                  // global bit mask
 *   if (entry->field_1c == 0) func_02063a90(idx, 0);
 *   DS_GLOBAL(s32, data_027e02a8) |= 0x10 << idx;
 *
 * The caller loops idx = 0..1, so the object holds two object pointers, two
 * 0x20 byte table entries and two state bytes.
 */

/* Partial interface: the object created by func_0205f574 is used through its
 * third vtable slot.  Declarations only: the original vtables remain in the
 * ROM data.
 */
/* Lowered decl-only C++ vtable class CreatedF45C to DS_VCALL */

/* One 0x20 byte entry of the table at +0x48. */
typedef struct EntryF45C {
    s32 field_00;
    s32 field_04;
    s32 field_08;
    s32 field_0c;
    s32 field_10;
    s32 field_14;
    s32 field_18;
    s32 field_1c;} EntryF45C;

/* The observed layout of the object:
 *   +0x00 the created objects      +0x48 two table entries (0x20 bytes each)
 *   +0x90 two state bytes
 */
typedef struct ManagerF45C {
    ds_ptr objects[2]; // +0x00
    u8 pad_08[0x40];          // +0x08
    EntryF45C entries[2];     // +0x48
    u8 pad_88[8];             // +0x88
    u8 state[2];              // +0x90} ManagerF45C;

void func_0205f45c(ds_ptr mgr, s32 idx) {
    s32 flag;

    if (mgr->state[idx] != 1) {
        return;
    }
    mgr->state[idx]            = 3;
    mgr->objects[idx]          = (ds_ptr) func_0205f574(mgr, mgr->entries[idx].field_00, mgr->entries[idx].field_04,
                                                               mgr->entries[idx].field_08, mgr->entries[idx].field_0c);
    mgr->entries[idx].field_00 = 0;
    DS_VCALL(mgr->objects[idx], 0x08u, void (*)(ds_ptr), mgr->objects[idx]);
    func_0205ffb8(mgr);
    DS_GLOBAL(s32, data_027e02a8) &= ~(4 << idx);
    flag = (mgr->entries[idx].field_1c == 0);
    if (flag != 0) {
        func_02063a90(idx, 0);
    }
    DS_GLOBAL(s32, data_027e02a8) |= 0x10 << idx;
}
