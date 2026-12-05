/* Converted from lsw2-cpp (func_0205b644) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

enum {
    RB_RED = 1,
};

typedef struct RbNode {
    ds_ptr left;
    ds_ptr right;
    u32 parent_color; /* parent pointer, bit 0 = red */} RbNode;

static inline ds_ptr parent_of(ds_ptr n) {
    return DS_PTR(RbNode, n)->parent_color & ~(u32)RB_RED;
}

static inline s32 is_red(ds_ptr n) {
    return (DS_PTR(RbNode, n)->parent_color & RB_RED) ? 1 : 0;
}

/* Red-black tree insert fixup: x is the newly inserted node, root is the tree
   root (passed by address to the rotations func_0205bcbc / func_0205bd38). */
void func_0205b644(ds_ptr x_va, ds_ptr root_va, ...) {
    ds_ptr mark = ds_stack_mark();
    ds_ptr root_slot = ds_stack_alloc(sizeof(ds_ptr));
    ds_ptr x = x_va;
    ds_ptr p;
    ds_ptr g;
    ds_ptr u;

    DS_PTR(ds_ptr, root_slot)[0] = root_va;
    DS_PTR(RbNode, x)->parent_color |= RB_RED;
    while (x != DS_PTR(ds_ptr, root_slot)[0] && is_red(parent_of(x)) == 1) {
        p = parent_of(x);
        g = parent_of(p);
        if (p == DS_PTR(RbNode, g)->left) {
            u = DS_PTR(RbNode, g)->right;
            if (u != 0 && is_red(u) == 1) {
                DS_PTR(RbNode, p)->parent_color &= ~RB_RED;
                DS_PTR(RbNode, u)->parent_color &= ~RB_RED;
                x = parent_of(parent_of(x));
                DS_PTR(RbNode, x)->parent_color |= RB_RED;
            } else {
                if (x == DS_PTR(RbNode, p)->right) {
                    x = p;
                    func_0205bcbc(x, root_slot);
                }
                DS_PTR(RbNode, parent_of(x))->parent_color &= ~RB_RED;
                DS_PTR(RbNode, parent_of(parent_of(x)))->parent_color |= RB_RED;
                func_0205bd38(parent_of(parent_of(x)), root_slot);
            }
        } else {
            u = DS_PTR(RbNode, g)->left;
            if (u != 0 && is_red(u) == 1) {
                DS_PTR(RbNode, p)->parent_color &= ~RB_RED;
                DS_PTR(RbNode, u)->parent_color &= ~RB_RED;
                x = parent_of(parent_of(x));
                DS_PTR(RbNode, x)->parent_color |= RB_RED;
            } else {
                if (x == DS_PTR(RbNode, p)->left) {
                    x = p;
                    func_0205bd38(x, root_slot);
                }
                DS_PTR(RbNode, parent_of(x))->parent_color &= ~RB_RED;
                DS_PTR(RbNode, parent_of(parent_of(x)))->parent_color |= RB_RED;
                func_0205bcbc(parent_of(parent_of(x)), root_slot);
            }
        }
    }
    DS_PTR(RbNode, DS_PTR(ds_ptr, root_slot)[0])->parent_color &= ~RB_RED;
    ds_stack_restore(mark);
}
