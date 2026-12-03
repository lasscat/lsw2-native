/* Converted from lsw2-cpp (func_0205b5d8) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_0205b5d8(ds_ptr a0_va) {
    s32 *a0 = (a0_va != 0u) ? DS_PTR(s32, a0_va) : NULL;
    s32 node  = *a0;
    s32 child = *(s32 *) (node + 4);
    s32 parent;

    if (child != 0) {
        s32 next = *(s32 *) child;
        while (next != 0) {
            child = next;
            next  = *(s32 *) next;
        }
        *a0 = child;
        return;
    }
    parent = *(s32 *) (node + 8) & ~1;
    while (node != *(s32 *) parent) {
        *a0    = parent;
        node   = *a0;
        parent = *(s32 *) (node + 8) & ~1;
    }
    *a0 = parent;
}
