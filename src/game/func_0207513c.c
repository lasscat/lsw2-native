/* Converted from lsw2-cpp (func_0207513c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    s32 x;
    s32 y;
    s32 z;
} Vec3;

typedef struct {
    u8 target;
    u8 flags;
} Edge;

typedef struct Node {
    u8 edgeCount;
    Edge edges[7];
    ds_ptr via;
    Vec3 pos;
    u8 pad20[4];
    s32 cost;
    s32 estimate;
    ds_ptr parent;
    ds_ptr prev;
    ds_ptr listPrev;
    ds_ptr listNext;
} Node;

typedef struct {
    ds_ptr nodes;
    s32 count;
    s32 pad08;
    ds_ptr open;
    ds_ptr path;
} Graph;

typedef struct {
    s32 v;
} Fx;

enum {
    FX_FRAC_MASK = 0xfff,
    EDGE_FLAG_SPECIAL = 0x40
};

static inline const Fx *fx_trunc(Fx *out, s32 v) {
    if (v >= 0) {
        out->v = v & ~FX_FRAC_MASK;
        return out;
    }
    out->v = (v + FX_FRAC_MASK) & ~FX_FRAC_MASK;
    return out;
}

static inline s32 whole_sq(const Fx *f) {
    return (f->v >> 12) * (f->v >> 12);
}

static inline void vec_sub(Vec3 *d, const Vec3 *a, const Vec3 *b) {
    s32 z = a->z - b->z;
    s32 y = a->y - b->y;
    s32 x = a->x - b->x;
    d->x  = x;
    d->y  = y;
    d->z  = z;
}

/*
 * Best-first (A*-style) path search over g->nodes from start to goal.
 * Resets every node, then repeatedly pops the open list head (func_02074f30;
 * the list is kept in ascending estimate order by func_02074f7c). Each edge
 * whose flags pass mask (flag 0x40 edges only when mask has 0x40, which also
 * admits every edge) is relaxed: cost = parent cost + whole-unit distance
 * (hardware SQRT), estimate = cost + distance to goal; a cheaper path to a
 * queued node re-sorts it (func_02074f50 unlink, then reinsert). Once goal is
 * popped the back chain is walked to start, storing forward links in
 * parent, and g->path = start. Returns 1 on success, 0 if the open list
 * empties first.
 *
 * Frozen MMIO window: literal 0x040002b0 is the SQRT register base used by
 * both inlined distance evaluations. Exact ARM order at each site:
 * W16 [base+0]=0, W32 [base+8]=sum, R16 [base+0] busy poll until bit 15
 * clears, R16 [base+4] result << 12. Both copies are kept in place.
 */
s32 func_0207513c(ds_ptr g_va, ds_ptr start_va, ds_ptr goal_va, u32 mask) {
    Graph *g = (g_va != 0u) ? DS_PTR(Graph, g_va) : NULL;
    Node *start = (start_va != 0u) ? DS_PTR(Node, start_va) : NULL;
    Node *goal = (goal_va != 0u) ? DS_PTR(Node, goal_va) : NULL;
    ds_ptr *it;
    ds_ptr open_va = (ds_ptr) ((u32) g_va + 0xcu);
    ds_ptr node_va;
    Node *node;
    ds_ptr next_va;
    Node *next;
    s32 i;
    s32 cost;
    u32 any;

    for (it = DS_PTR(ds_ptr, g->nodes); it != DS_PTR(ds_ptr, g->nodes) + g->count; it++) {
        Node *n = DS_PTR(Node, *it);
        n->cost     = 0;
        n->estimate = 0;
        n->parent   = 0;
        n->prev     = 0;
        n->via      = 0;
    }
    g->path = 0;
    g->open = 0;
    func_02074f7c(open_va, start_va);
    start->via = 0;
    any        = mask & EDGE_FLAG_SPECIAL;
    for (;;) {
        if (g->open == 0) {
            return 0;
        }
        node_va    = func_02074f30(open_va);
        node       = DS_PTR(Node, node_va);
        node->prev = node->parent;
        if (node == goal) {
            break;
        }
        for (i = 0; i < node->edgeCount; i++) {
            u32 flags;
            flags   = node->edges[i].flags;
            next_va = DS_FIELD_R(ds_ptr, g->nodes, (u32) node->edges[i].target * 0x4u);
            next    = DS_PTR(Node, next_va);
            if (!(flags & mask) || (flags & EDGE_FLAG_SPECIAL)) {
                if (!any) {
                    continue;
                }
            }
            {
                Vec3 d;
                Fx tx, ty, tz;
                s32 sum;
                vec_sub(&d, &next->pos, &node->pos);
                sum = whole_sq(fx_trunc(&tx, d.x)) +
                      whole_sq(fx_trunc(&ty, d.y)) +
                      whole_sq(fx_trunc(&tz, d.z));
                DS_MMIO_W16(0x040002b0u, 0);
                DS_MMIO_W32(0x040002b8u, (u32) sum);
                while (DS_MMIO_R16(0x040002b0u) & 0x8000u) {
                }
                cost = (s32) ((u32) DS_MMIO_R16(0x040002b4u) << 12) + node->cost;
            }
            if (next->parent != 0) {
                if (cost >= next->cost) {
                    continue;
                }
                if (next->prev != 0) {
                    continue;
                }
            }
            next->cost = cost;
            {
                Vec3 d;
                Fx tx, ty, tz;
                s32 sum;
                vec_sub(&d, &next->pos, &goal->pos);
                sum = whole_sq(fx_trunc(&tx, d.x)) +
                      whole_sq(fx_trunc(&ty, d.y)) +
                      whole_sq(fx_trunc(&tz, d.z));
                DS_MMIO_W16(0x040002b0u, 0);
                DS_MMIO_W32(0x040002b8u, (u32) sum);
                while (DS_MMIO_R16(0x040002b0u) & 0x8000u) {
                }
                next->estimate = cost + (s32) ((u32) DS_MMIO_R16(0x040002b4u) << 12);
            }
            if (next->parent != 0) {
                func_02074f50(open_va, next_va);
            }
            func_02074f7c(open_va, next_va);
            next->parent = node_va;
            next->via    = node_va + 2u + (u32) i * 2u;
        }
    }
    goal->parent = 0;
    for (; goal_va != start_va; goal_va = DS_FIELD_R(ds_ptr, goal_va, 0x30u)) {
        Node *prev = DS_PTR(Node, DS_FIELD_R(ds_ptr, goal_va, 0x30u));
        prev->parent = goal_va;
    }
    g->path = start_va;
    return 1;
}
