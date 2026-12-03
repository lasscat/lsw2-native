/* Converted from lsw2-cpp (func_0205dbbc) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

// Partial interface: unknown virtuals retain their observed vtable slots.
// Declarations only: the original vtable (address point data_020fe614)
// remains in the ROM data.  Slot 0x1c (func_0205d518) takes the current
// node pointer and a flag, and returns the next node pointer.
/* Lowered decl-only C++ vtable class Entity5DList to DS_VCALL */

// Searches the list for the node whose key field equals `key` and returns
// that node, or 0.  The list pointer at +0x04 points at the key field, so
// the node base is one 4-byte unit below it; the same +/-4 stepping is
// applied around the slot 0x1c call, each step guarded by its own null test.
s32 func_0205dbbc(ds_ptr self, s32 key) {
    s32 cur = DS_FIELD_R(s32, self, 4);
    if (cur != 0) {
        cur -= 4;
    }
    s32 result = 0;
    while (cur != 0) {
        if (DS_FIELD_R(s32, cur, 4) == key) {
            result = cur;
            break;
        }
        if (cur != 0) {
            cur += 4;
        }
        cur = DS_VCALL(self, 0x1cu, s32 (*)(ds_ptr, s32, s32), self, cur, 0);
        if (cur != 0) {
            cur -= 4;
        }
    }
    return result;
}
