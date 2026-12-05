/* Converted from lsw2-cpp (func_0205b850) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

enum {
    RB_RED = 1,
};

typedef struct RbNode {
    ds_ptr left;
    ds_ptr right;
    u32 parent_color; /* parent pointer, bit 0 = red */} RbNode;

typedef struct RbTree {
    ds_ptr root;} RbTree;

static inline ds_ptr parent_of(ds_ptr n) {
    return (ds_ptr) (DS_FIELD_R(u32, n, 8) & ~(u32) RB_RED);
}

static inline s32 is_red(ds_ptr n) {
    return (DS_FIELD_R(u32, n, 8) & (u32) RB_RED) ? 1 : 0;
}

static inline void set_parent(ds_ptr n, ds_ptr p) {
    DS_FIELD_W(u32, n, 8, (u32) p | (DS_FIELD_R(u32, n, 8) & (u32) RB_RED));
}

static inline void set_black(ds_ptr n) {
    DS_FIELD_W(u32, n, 8, (u32) parent_of(n));
}

static inline void set_red(ds_ptr n) {
    DS_FIELD_W(u32, n, 8, DS_FIELD_R(u32, n, 8) | (u32) RB_RED);
}

/* Red-black tree erase: unlinks z (splicing out y = z or its in-order
 * successor), then rebalances from x when a black node was removed, using
 * func_0205bcbc (rotate left) and func_0205bd38 (its mirror), which update
 * tree.root through its address. Returns z's in-order successor, found by
 * func_0205b5d8 before any link changes. */
ds_ptr func_0205b850(ds_ptr z_va, ds_ptr tree) {
    ds_ptr mark;
    ds_ptr next_slot;
    ds_ptr root_slot;
    ds_ptr z = z_va;
    ds_ptr next;
    ds_ptr y;
    ds_ptr x;
    ds_ptr xp;
    ds_ptr p;
    ds_ptr w;
    ds_ptr c;
    s32 xleft;
    s32 fix;

    mark = ds_stack_mark();
    next_slot = ds_stack_alloc(sizeof(ds_ptr));
    root_slot = ds_stack_alloc(sizeof(ds_ptr));
    DS_FIELD_W(ds_ptr, next_slot, 0, z_va);
    DS_FIELD_W(ds_ptr, root_slot, 0, tree);

    func_0205b5d8(next_slot);
    next = DS_FIELD_R(ds_ptr, next_slot, 0);
    y = z;
    if (DS_FIELD_R(ds_ptr, z, 0) != 0u && DS_FIELD_R(ds_ptr, z, 4) != 0u) {
        y = next;
    }
    x = DS_FIELD_R(ds_ptr, y, 0);
    if (x == 0u) {
        x = DS_FIELD_R(ds_ptr, y, 4);
    }
    xp = parent_of(y);
    if (x != 0u) {
        set_parent(x, xp);
    }
    p = parent_of(y);
    if (y == DS_FIELD_R(ds_ptr, p, 0)) {
        DS_FIELD_W(ds_ptr, p, 0, x);
        xleft = 1;
    } else {
        DS_FIELD_W(ds_ptr, p, 4, x);
        xleft    = 0;
    }
    fix = is_red(y) == 0 ? 1 : 0;
    if (y != z) {
        set_parent(y, parent_of(z));
        p = parent_of(y);
        if (z == DS_FIELD_R(ds_ptr, p, 0)) {
            DS_FIELD_W(ds_ptr, p, 0, y);
        } else {
            DS_FIELD_W(ds_ptr, p, 4, y);
        }
        c = DS_FIELD_R(ds_ptr, z, 0);
        DS_FIELD_W(ds_ptr, y, 0, c);
        if (c == 0u) {
            xp = y;
        } else {
            set_parent(c, y);
        }
        c = DS_FIELD_R(ds_ptr, z, 4);
        DS_FIELD_W(ds_ptr, y, 4, c);
        if (c == 0u) {
            xp = y;
        } else {
            set_parent(c, y);
        }
        if (is_red(z)) {
            set_red(y);
        } else {
            set_black(y);
        }
        if (DS_FIELD_R(ds_ptr, root_slot, 0) == z) {
            DS_FIELD_W(ds_ptr, root_slot, 0, y);
        }
    } else if (x == 0u && z == DS_FIELD_R(ds_ptr, root_slot, 0)) {
        fix = 0;
    }
    if (fix) {
        while (x != DS_FIELD_R(ds_ptr, root_slot, 0) && (x == 0u || is_red(x) == 0)) {
            if (xleft) {
                w = DS_FIELD_R(ds_ptr, xp, 4);
                if (is_red(w) == 1) {
                    set_black(w);
                    set_red(xp);
                    func_0205bcbc(xp, root_slot);
                    w = DS_FIELD_R(ds_ptr, xp, 4);
                }
                if ((DS_FIELD_R(ds_ptr, w, 0) == 0u || is_red(DS_FIELD_R(ds_ptr, w, 0)) == 0) &&
                    (DS_FIELD_R(ds_ptr, w, 4) == 0u || is_red(DS_FIELD_R(ds_ptr, w, 4)) == 0)) {
                    set_red(w);
                    x     = xp;
                    xp    = parent_of(xp);
                    xleft = x == DS_FIELD_R(ds_ptr, xp, 0);
                } else {
                    if (DS_FIELD_R(ds_ptr, w, 4) == 0u || is_red(DS_FIELD_R(ds_ptr, w, 4)) == 0) {
                        set_black(DS_FIELD_R(ds_ptr, w, 0));
                        set_red(w);
                        func_0205bd38(w, root_slot);
                        w = DS_FIELD_R(ds_ptr, xp, 4);
                    }
                    if (is_red(xp)) {
                        set_red(w);
                    } else {
                        set_black(w);
                    }
                    set_black(xp);
                    set_black(DS_FIELD_R(ds_ptr, w, 4));
                    func_0205bcbc(xp, root_slot);
                    x = DS_FIELD_R(ds_ptr, root_slot, 0);
                }
            } else {
                w = DS_FIELD_R(ds_ptr, xp, 0);
                if (is_red(w) == 1) {
                    set_black(w);
                    set_red(xp);
                    func_0205bd38(xp, root_slot);
                    w = DS_FIELD_R(ds_ptr, xp, 0);
                }
                if ((DS_FIELD_R(ds_ptr, w, 0) == 0u || is_red(DS_FIELD_R(ds_ptr, w, 0)) == 0) &&
                    (DS_FIELD_R(ds_ptr, w, 4) == 0u || is_red(DS_FIELD_R(ds_ptr, w, 4)) == 0)) {
                    set_red(w);
                    x     = xp;
                    xp    = parent_of(xp);
                    xleft = x == DS_FIELD_R(ds_ptr, xp, 0);
                } else {
                    if (DS_FIELD_R(ds_ptr, w, 0) == 0u || is_red(DS_FIELD_R(ds_ptr, w, 0)) == 0) {
                        set_black(DS_FIELD_R(ds_ptr, w, 4));
                        set_red(w);
                        func_0205bcbc(w, root_slot);
                        w = DS_FIELD_R(ds_ptr, xp, 0);
                    }
                    if (is_red(xp)) {
                        set_red(w);
                    } else {
                        set_black(w);
                    }
                    set_black(xp);
                    set_black(DS_FIELD_R(ds_ptr, w, 0));
                    func_0205bd38(xp, root_slot);
                    x = DS_FIELD_R(ds_ptr, root_slot, 0);
                }
            }
        }
        if (x != 0u) {
            set_black(x);
        }
    }
    ds_stack_restore(mark);
    return next;
}
