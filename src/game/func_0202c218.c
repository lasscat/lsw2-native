/* Converted from lsw2-cpp (func_0202c218) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct Node {
    u8 pad0[8];
    ds_ptr next;} Node;

typedef struct Obj {
    u8 pad0[4];
    ds_ptr link;
    u8 pad8[0x10];
    ds_ptr child18;
    ds_ptr child1c;
    ds_ptr info;
    ds_ptr x24;
    u8 x28[0x8e];
    u8 b6;} Obj;

enum {
    INFO_KIND_MASK = 0x803,  /* bits tested to pick the extension-teardown path */
    INFO_KIND_EXT  = 0x1,    /* value of those bits for that path */
    INFO_NO_NOTIFY = 0x800,  /* suppresses the final notify call */
};

typedef void (*Slot3Fn)(ds_ptr);

/* Tears down an object: releases its extension, notifies its child (slot 3), then
 * either walks to the last node of its linked list and cleans up, or notifies the
 * second child. Name guessed from callers. */
void func_0202c218(ds_ptr obj_va) {
    Obj *obj = DS_PTR(Obj, obj_va);
    ds_ptr info;
    ds_ptr node;
    ds_ptr next;

    info = obj->info;
    if ((DS_FIELD_R(s32, info, 8) & INFO_KIND_MASK) == INFO_KIND_EXT) {
        if (obj->b6 != 0) {
            func_0202958c((ds_ptr)((u32)obj_va + 0x28u), info);
        }
        if (obj->x24 != 0u) {
            func_0202d044(obj->x24, info);
        }
    }
    if (obj->child18 != 0u) {
        DS_VCALL(obj->child18, 0xc, Slot3Fn, obj->child18);
    }
    /* Link at +4 points 4 bytes past the node start; a zero link stays zero. */
    node = obj->link;
    if (node != 0u) {
        node -= 4u;
        next = DS_FIELD_R(ds_ptr, node, 8);
        while (next != 0u) {
            node = next - 4u;
            next = DS_FIELD_R(ds_ptr, node, 8);
        }
        func_0202c800((s32)obj_va, node);
        func_01ff90a8(obj_va);
        return;
    }
    if ((DS_FIELD_R(s32, info, 8) & INFO_NO_NOTIFY) != INFO_NO_NOTIFY &&
        obj->child1c != 0u && DS_FIELD_R(u8, obj->child1c, 0xa) != 0) {
        DS_VCALL(obj->child1c, 0xc, Slot3Fn, obj->child1c);
    }
}
