/* Converted from lsw2-cpp (func_02028398) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

// Partial interface: unknown virtuals retain their observed vtable slots.
// Declarations only: the original vtables remain in the ROM data.
/* Lowered decl-only C++ vtable class Entity to DS_VCALL */

typedef struct Node {
    ds_ptr f0;
    ds_ptr f4;
    s32 f8;
    u32 fC;
    u8 pad0[0x180 - 0x10];
    u16 f180;
    u8 pad2[0x5D6 - 0x182];
    u8 f5D6;} Node;

void func_02028398(ds_ptr arg0_va, ds_ptr arg1, ds_ptr arg2_va) {
    Node *arg0 = (arg0_va != 0u) ? DS_PTR(Node, arg0_va) : NULL;
    Node *arg2 = (arg2_va != 0u) ? DS_PTR(Node, arg2_va) : NULL;
    u32 *link;
    u32 *cur;
    u32 *var_r2;
    Node *base;

    if ((arg2 == 0) || ((arg2->f8 & 0x800) == 0x800)) {
        link = arg0->f0;
        if (link != 0) {
            var_r2 = 0;
            cur    = (u32 *) link[0];
            if (cur != (u32 *) arg0) {
                do {
                    link = cur + 1;
                    cur  = (u32 *) cur[1];
                } while (cur != (u32 *) arg0);
            }
            link[0] = (u32) arg0->f4;
        } else {
            var_r2 = 0;
        }
        if (var_r2 != 0) {
            arg0->f0  = var_r2;
            arg0->f4  = (u32 *) var_r2[0];
            var_r2[0] = (u32) arg0;
        } else {
            arg0->f0 = 0;
            arg0->f4 = 0;
        }
        return;
    }
    var_r2 = (u32 *) arg2;
    if (var_r2 != 0) {
        var_r2 = (u32 *) ((u8 *) var_r2 + 4);
    }
    link = arg0->f0;
    if (link != 0) {
        cur = (u32 *) link[0];
        if (cur != (u32 *) arg0) {
            do {
                link = cur + 1;
                cur  = (u32 *) cur[1];
            } while (cur != (u32 *) arg0);
        }
        link[0] = (u32) arg0->f4;
    }
    if (var_r2 != 0) {
        arg0->f0  = var_r2;
        arg0->f4  = (u32 *) var_r2[0];
        var_r2[0] = (u32) arg0;
    } else {
        arg0->f0 = 0;
        arg0->f4 = 0;
    }
    base = (Node *) arg0->f0;
    if (arg0->f0 != 0) {
        base = (Node *) ((u8 *) arg0->f0 - 4);
    }
    func_02029428(base);
    base = (Node *) arg0->f0;
    if (arg0->f0 != 0) {
        base = (Node *) ((u8 *) arg0->f0 - 4);
    }
    base->f5D6 = 1;
    base       = (Node *) arg0->f0;
    if (arg0->f0 != 0) {
        base = (Node *) ((u8 *) arg0->f0 - 4);
    }
    ((ds_ptr) base)->action(25, 0, 1, 0);
    {
        s32 v = arg1 ? DS_VCALL(arg1, 0x44u, s32 (*)(ds_ptr), arg1) : 1;
        base  = (Node *) arg0->f0;
        if (arg0->f0 != 0) {
            base = (Node *) ((u8 *) arg0->f0 - 4);
        }
        ((ds_ptr) base)->interact(arg1, v, 0);
    }
    base = (Node *) arg0->f0;
    if (arg0->f0 != 0) {
        base = (Node *) ((u8 *) arg0->f0 - 4);
    }
    func_02029488(base, 6);
    base = (Node *) arg0->f0;
    if (arg0->f0 != 0) {
        base = (Node *) ((u8 *) arg0->f0 - 4);
    }
    arg0->fC = base->f180;
    arg0->f8 = 2;
}
