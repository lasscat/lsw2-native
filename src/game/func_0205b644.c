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

static inline RbNode *parent_of(RbNode *n) {
    return (RbNode *) (n->parent_color & ~RB_RED);
}

static inline s32 is_red(RbNode *n) {
    return (n->parent_color & RB_RED) ? 1 : 0;
}

/* Red-black tree insert fixup: x is the newly inserted node, root is the tree
   root (passed by address to the rotations func_0205bcbc / func_0205bd38). */
void func_0205b644(ds_ptr x_va, ds_ptr root_va, ...) {
    RbNode *x = (x_va != 0u) ? DS_PTR(RbNode, x_va) : NULL;
    RbNode *root = (root_va != 0u) ? DS_PTR(RbNode, root_va) : NULL;
    RbNode *p;
    RbNode *g;
    RbNode *u;

    x->parent_color |= RB_RED;
    // FAKE: no-op re-read of root through its address keeps the loop test's root load separate from the final one
    while (x != *(RbNode **) &root && is_red(parent_of(x)) == 1) {
        p = parent_of(x);
        g = parent_of(p);
        if (p == g->left) {
            u = g->right;
            if (u != 0 && is_red(u) == 1) {
                p->parent_color &= ~RB_RED;
                u->parent_color &= ~RB_RED;
                x = parent_of(parent_of(x));
                x->parent_color |= RB_RED;
            } else {
                if (x == p->right) {
                    x = p;
                    func_0205bcbc(x, (void **) &root);
                }
                parent_of(x)->parent_color &= ~RB_RED;
                parent_of(parent_of(x))->parent_color |= RB_RED;
                func_0205bd38(parent_of(parent_of(x)), (void **) &root);
            }
        } else {
            u = g->left;
            if (u != 0 && is_red(u) == 1) {
                p->parent_color &= ~RB_RED;
                u->parent_color &= ~RB_RED;
                x = parent_of(parent_of(x));
                x->parent_color |= RB_RED;
            } else {
                if (x == p->left) {
                    x = p;
                    func_0205bd38(x, (void **) &root);
                }
                parent_of(x)->parent_color &= ~RB_RED;
                parent_of(parent_of(x))->parent_color |= RB_RED;
                func_0205bcbc(parent_of(parent_of(x)), (void **) &root);
            }
        }
    }
    root->parent_color &= ~RB_RED;
}
