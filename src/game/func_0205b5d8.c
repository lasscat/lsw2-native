/* Converted from lsw2-cpp (func_0205b5d8) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_0205b5d8(ds_ptr a0_va) {
    ds_ptr node;
    ds_ptr child;
    ds_ptr next;
    ds_ptr parent;

    node  = DS_FIELD_R(ds_ptr, a0_va, 0);
    child = DS_FIELD_R(ds_ptr, node, 4);

    if (child != 0) {
        next = DS_FIELD_R(ds_ptr, child, 0);
        while (next != 0) {
            child = next;
            next  = DS_FIELD_R(ds_ptr, next, 0);
        }
        DS_FIELD_W(ds_ptr, a0_va, 0, child);
        return;
    }

    parent = DS_FIELD_R(ds_ptr, node, 8) & ~1u;
    while (node != DS_FIELD_R(ds_ptr, parent, 0)) {
        DS_FIELD_W(ds_ptr, a0_va, 0, parent);
        node   = parent;
        parent = DS_FIELD_R(ds_ptr, node, 8) & ~1u;
    }
    DS_FIELD_W(ds_ptr, a0_va, 0, parent);
}
