/* Converted from lsw2-cpp (func_0200fdd8) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Partial interface: unknown virtuals retain their observed vtable slots.
 * Declarations only: the original vtable remains in the ROM data.
 *
 * Class of the objects stored in the list of the current entry.  Slot 0x08
 * returns the identifier that is compared with the searched key.
 */
/* Lowered decl-only C++ vtable class Entry to DS_VCALL */

/* List node: { entry object, next node }. */
typedef struct ListNode0FDD8 {
    ds_ptr entry;
    ds_ptr next;} ListNode0FDD8;

/* Entry table element; the list of entries starts at offset 0x04. */
typedef struct Ent {
    ds_ptr f0;
    ds_ptr f4;
    u8 pad[0x30];} Ent;

ds_ptr func_0200fdd8(u32 key) {
    Ent *ent            = DS_ADDR(data_021019f4)[DS_GLOBAL(s32, data_027e02a4)];
    ListNode0FDD8 *node = ent->f4;
    while (node != 0) {
        ds_ptr entry = node->entry;
        if (DS_VCALL(entry, 0x08u, u32 (*)(ds_ptr), entry) == key) {
            return entry;
        }
        node = node->next;
    }
    return 0;
}
