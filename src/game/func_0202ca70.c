/* Converted from lsw2-cpp (func_0202ca70) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

// Partial interface: unknown virtuals retain their observed vtable slots.
// Declarations only: the original vtables remain in the ROM data.
//
// self: the "Actor" hierarchy; this function observes slot 0x1c and the
// pointers at 0x04 (list head) and 0x18.
/* Lowered decl-only C++ vtable class Actor2 to DS_VCALL */

// The objects at self->field18 and behind each list node: slot 0x18 takes
// two arguments.
/* Lowered decl-only C++ vtable class Actor2Child to DS_VCALL */

s32 func_0202ca70(ds_ptr self, ds_ptr arg1, ds_ptr arg2, s32 arg3) {
    s32 result;
    s32 index       = 0;
    ds_ptr st = *(ds_ptr *) (self + 0x18);
    if (st != 0 && DS_VCALL(st, 0x18u, s32 (*)(ds_ptr, ds_ptr, ds_ptr), st, arg1, arg2) == 1) {
        func_01ff90a8(self);
        if ((arg3 & 1) == 0) {
            return 1;
        }
    }
    u8 *n = *(u8 **) (self + 4);
    if (n != 0) {
        n = n - 4;
    }
    result = 0;
    while (n != 0) {
        s32 flag = arg3 & 1;
        u8 *arg  = n;
        if (n != 0) {
            arg = n + 4;
        }
        u8 *next       = (u8 *) DS_VCALL(self, 0x1cu, ds_ptr (*)(ds_ptr, ds_ptr, s32), self, arg, index);
        ds_ptr c = *(ds_ptr *) (n + 4);
        if (next != 0) {
            next = next - 4;
        }
        if (DS_VCALL(c, 0x18u, s32 (*)(ds_ptr, ds_ptr, ds_ptr), c, arg1, arg2) == 1) {
            if (flag == 0) {
                return 1;
            }
            result = 1;
        }
        n = next;
    }
    return result;
}
