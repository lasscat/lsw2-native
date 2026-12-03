/* Converted from lsw2-cpp (func_020966e8) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Partial interface: unknown virtuals retain their observed vtable slots.
 * Declarations only: the original vtable remains in the ROM data.
 *
 * Class of the object handled by func_020966e8.  Its vtable lives at
 * data_020fe5dc (twelve slots, 0x00..0x2c) and it keeps a list of child
 * objects at offset 0x04 and a flag byte at offset 0x38.
 */
/* Lowered decl-only C++ vtable class Actor966E8 to DS_VCALL */

/* Element class of the child list.  Only slot 0x04 is observed here. */
/* Lowered decl-only C++ vtable class Child to DS_VCALL */

/* Child list node: { child object, next node }. */
typedef struct ListNode966E8 {
    ds_ptr child;
    ds_ptr next;} ListNode966E8;

void func_020966e8(ds_ptr self) {
    if (DS_FIELD_R(u8, self, 0x38) == 0) {
        return;
    }
    ListNode966E8 *node = DS_FIELD_R(ds_ptr, self, 0x4);
    while (node != 0) {
        ds_ptr child = DS_FIELD_R(ds_ptr, node, 0);
        if (child != 0) {
            DS_VCALL(child, 0x04u, void (*)(ds_ptr), child);
        }
        node = DS_FIELD_R(ds_ptr, node, 4);
    }
    DS_VCALL(self, 0x18u, void (*)(ds_ptr), self);
    DS_FIELD_W(u8, self, 0x38, 0);
}
