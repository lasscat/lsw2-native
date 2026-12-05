/* Converted from lsw2-cpp (func_0207f504) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

// Doubly linked node inside DS memory; item/next/prev are 32-bit DS addresses:
//   node+0x0 item, node+0x4 next, node+0x8 prev.
// Owner: +0x8 list base (passed by address), +0xc head.
// Partial interface: only the virtual at slot 0x00 is observed.

void func_0207f504(ds_ptr obj_va) {
    ds_ptr node = DS_FIELD_R(ds_ptr, obj_va, 0xc);
    while (node != 0) {
        ds_ptr item = DS_FIELD_R(ds_ptr, node, 0x0);
        if (DS_VCALL(item, 0x00u, s32 (*)(ds_ptr), item) != 0) {
            ds_ptr prev = DS_FIELD_R(ds_ptr, node, 0x8);
            func_0205d4c8(obj_va + 0x8, node);
            func_0205e84c((s32) item);
            if (prev != 0) {
                node = prev;
            } else {
                node = DS_FIELD_R(ds_ptr, obj_va, 0xc);
                continue;
            }
        }
        node = DS_FIELD_R(ds_ptr, node, 0x4);
    }
}
