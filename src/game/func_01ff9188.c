/* Converted from lsw2-cpp (func_01ff9188) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct Vec3 {
    s32 x;
    s32 y;
    s32 z;
} Vec3;

typedef struct Res {
    ds_ptr face;
    s32 dist;
} Res;

typedef struct VecFx16 {
    fx16 x;
    fx16 y;
    fx16 z;
} VecFx16;

typedef struct Node {
    union {
        s32 d;
        struct {
            u32 leaf : 1;
            u32 noback : 1;
            u32 : 30;
        } f;
    } w0;
    union {
        struct {
            VecFx16 n;
            u16 child;
        } p;
        struct {
            u32 axis : 2;
            u32 positive : 1;
            u32 : 29;
        } a;
        s32 kind;
    } w1;
} Node;

typedef struct Table {
    u8 pad[0x10];
    s32 nodeOff;
    s32 leafOff[1];
} Table;

typedef struct Model {
    s32 f0;
    ds_ptr tab;
    Vec3 pos;
} Model;

typedef struct LeafFace {
    u16 id;
    u16 pad;
} LeafFace;

typedef struct Leaf {
    u16 count;
    LeafFace face[1];
} Leaf;

typedef struct Entry {
    u16 node;
    u16 plane;
    fx16 t[2];
} Entry;

typedef struct Fx16 {
    fx16 v;
} Fx16;

typedef struct Fx16Pair {
    Fx16 a;
    Fx16 b;
} Fx16Pair;

typedef struct PlaneNode {
    s32 d;
    VecFx16 n;
    u16 child;
} PlaneNode;

DS_STATIC_ASSERT(sizeof(Node) == 12, "Node must be 12 bytes");
DS_STATIC_ASSERT(sizeof(PlaneNode) == 12, "PlaneNode must be 12 bytes");
DS_STATIC_ASSERT(sizeof(LeafFace) == 4, "LeafFace must be 4 bytes");

static inline s32 fx_mul(s32 a, s32 b) {
    return (s32)(((s64)a * b + 0x800) >> 12);
}

static inline fx16 pair_min(const Fx16Pair *r, fx16 limit) {
    Fx16Pair q;
    q.a = r->a;
    /* FAKE: q.b is never read; the target keeps this store of the limit */
    q.b.v = limit;
    return (q.a.v > limit) ? limit : q.a.v;
}

static inline s32 dotc(s32 x, s32 y, s32 z, const VecFx16 *n) {
    return (s32)(((s64)x * n->x + (s64)y * n->y + (s64)z * n->z + 0x800) >> 12);
}

/* FAKE: node_normal and node_plane are extra views of nd->w1.p.n (same address); the target loads the normal again for the
 * near and far corners, and one shared access path lets the compiler reuse the first loads */
static inline VecFx16 *node_normal(Node *n) {
    return (VecFx16 *)&n->w1;
}

static inline PlaneNode *node_plane(Node *n) {
    return (PlaneNode *)n;
}

/*
 * Sweeps a box along dir through the model's plane tree. Nodes are visited with an explicit stack; each entry holds the
 * part of the sweep (t[0]..t[1], Q12, 0x1000 = all of dir) that is still inside the node, and the last plane crossed.
 * At a leaf, the crossed planes are looked up in the leaf's face list. The entry with the smallest t[0] wins:
 * res->face points to its id and res->dist is its t[0]. Without a hit, face is 0 and dist is 0x2000 (above any t).
 * A zero dir is never a hit.
 */
void func_01ff9188(ds_ptr res_va, ds_ptr model_va, ds_ptr box_va, ds_ptr dir_va) {
    Res *res = DS_PTR(Res, res_va);
    Model *model = DS_PTR(Model, model_va);
    s32 *dir = DS_PTR(s32, dir_va);
    ds_ptr sp_mark;
    ds_ptr b_va;
    ds_ptr neg_va;
    s32 (*b)[2];
    Vec3 *neg;
    Entry *sp;
    Node *nd;
    s32 dn;
    fx16 t0;
    u16 node;
    s32 near;
    s32 tb;
    s32 ta;
    Entry *e;
    Node *nodes;
    Entry stack[40];
    ds_ptr found_va;
    fx16 *p;
    u16 plane;
    fx16 t1;
    ds_ptr tab_va;
    Table *tab;
    ds_ptr leaf_va;
    Leaf *leaf;
    s32 d;
    s32 i;
    u16 id;
    s32 cnt;
    u32 positive;
    s32 far;
    u32 axis;
    s32 *q;

    res->face = 0u;
    res->dist = 0x2000;
    if (dir[0] == 0 && dir[1] == 0 && dir[2] == 0) {
        return;
    }

    sp_mark = ds_stack_mark();
    neg_va  = ds_stack_alloc((u32)sizeof(Vec3));
    b_va    = ds_stack_alloc(24u);
    neg     = DS_PTR(Vec3, neg_va);
    b       = (s32 (*)[2])DS_PTR(s32, b_va);

    q = &b[0][0];
    do {
        *q++ = 0;
    } while (q < (s32 *)(b + 3));
    {
        s32 z = -model->pos.z;
        s32 y = -model->pos.y;
        s32 x = -model->pos.x;
        neg->x = x;
        neg->y = y;
        neg->z = z;
    }
    /* b = box moved into model space; one {low, high} pair for each axis */
    func_0204c74c(box_va, neg_va, b_va);

    tab_va = model->tab;
    tab    = DS_PTR(Table, tab_va);
    nodes  = DS_PTR(Node, tab_va + (u32)tab->nodeOff);
    e      = stack;
    do {
        p = e->t;
        e++;
        do {
            *p++ = 0;
        } while (p < (fx16 *)e);
    } while (e < stack + 40);
    sp        = stack;
    sp->node  = 0;
    sp->plane = 0xffffu;
    sp->t[0]  = 0;
    sp->t[1]  = 0x1000;

    do {
        e     = sp--;
        node  = e->node;
        plane = e->plane;
        t0    = e->t[0];
        t1    = e->t[1];
        if (res->dist <= t0) {
            continue;
        }
        /* dn: movement along the node normal. near/far: smallest/largest signed plane distance over the box corners */
        nd = &nodes[node];
        d  = nd->w0.d;
        if (nd->w1.kind >= 0x40000000) {
            axis     = nd->w1.a.axis;
            positive = nd->w1.a.positive;
            if (positive) {
                dn   = dir[axis];
                near = d + b[axis][!positive];
                far  = d + b[axis][positive];
            } else {
                dn   = -dir[axis];
                near = d - b[axis][!positive];
                far  = d - b[axis][positive];
            }
        } else {
            fx16 nx;
            fx16 ny;
            fx16 nz;
            dn   = (s32)(((s64)dir[0] * nd->w1.p.n.x + (s64)dir[1] * nd->w1.p.n.y + (s64)dir[2] * nd->w1.p.n.z + 0x800) >> 12);
            nx   = node_plane(nd)->n.x;
            ny   = node_plane(nd)->n.y;
            nz   = node_plane(nd)->n.z;
            ny   = (fx16)(-ny);
            nz   = (fx16)(-nz);
            nx   = (fx16)(-nx);
            near = d + dotc(b[0][nx >= 0], b[1][ny >= 0], b[2][nz >= 0], &nd->w1.p.n);
            /* FAKE: the no-op (s32 *) row casts give every row its own base address */
            far  = d + dotc(((s32 *)b[0])[node_normal(nd)->x >= 0], ((s32 *)b[1])[node_normal(nd)->y >= 0],
                            ((s32 *)b[2])[node_normal(nd)->z >= 0], node_normal(nd));
        }
        /* DS_GLOBAL(s32, data_027e022c): distance tolerance on both sides of the plane */
        if (dn == 0) {
            if (far >= -DS_GLOBAL(s32, data_027e022c) && !nd->w0.f.noback) {
                (++sp)->node = nd->w0.f.leaf ? (u16)(node + 1) : nd->w1.p.child;
            }
            if (near > DS_GLOBAL(s32, data_027e022c)) {
                continue;
            }
            (++sp)->node = (u16)(node + 1);
            sp->t[0]     = t0;
            sp->t[1]     = t1;
            if (near >= -DS_GLOBAL(s32, data_027e022c)) {
                sp->plane = node;
            } else {
                sp->plane = plane;
            }
        } else {
            ta = fx_mul(dn, t0);
            tb = fx_mul(dn, t1);
            if (dn > 0) {
                if (tb + far >= -DS_GLOBAL(s32, data_027e022c) && !nd->w0.f.noback) {
                    (++sp)->node = nd->w0.f.leaf ? (u16)(node + 1) : nd->w1.p.child;
                    if (-far > ta) {
                        Fx16Pair r;
                        sp->plane = node;
                        r.a.v     = (fx16)FX_Div(-far, dn);
                        r.b.v     = 0x1000;
                        sp->t[0]  = pair_min(&r, 0x1000);
                    }
                }
                if (ta + near > DS_GLOBAL(s32, data_027e022c)) {
                    continue;
                }
                (++sp)->node = (u16)(node + 1);
                sp->plane    = plane;
                sp->t[0]     = t0;
                if (-near >= tb) {
                    sp->t[1] = t1;
                } else {
                    sp->t[1] = (fx16)FX_Div(-near, dn);
                }
            } else {
                if (ta + far >= -DS_GLOBAL(s32, data_027e022c) && !nd->w0.f.noback) {
                    (++sp)->node = nd->w0.f.leaf ? (u16)(node + 1) : nd->w1.p.child;
                    if (-far > tb) {
                        sp->t[1] = (fx16)FX_Div(-far, dn);
                    }
                }
                if (tb + near > DS_GLOBAL(s32, data_027e022c)) {
                    continue;
                }
                (++sp)->node = (u16)(node + 1);
                sp->t[1]     = t1;
                if (-near < ta) {
                    Fx16Pair r;
                    sp->plane = node;
                    r.a.v     = (fx16)FX_Div(-near, dn);
                    r.b.v     = 0x1000;
                    sp->t[0]  = pair_min(&r, 0x1000);
                } else {
                    sp->plane = plane;
                    sp->t[0]  = t0;
                }
            }
        }
        /* A leaf: child selects the face list; walk back over the crossed planes until one is a face of this leaf */
        if (nd->w0.f.leaf) {
            leaf_va  = tab_va + (u32)tab->leafOff[nd->w1.p.child];
            leaf     = DS_PTR(Leaf, leaf_va);
            found_va = 0u;
            e        = sp;
            for (;;) {
                id = e->plane;
                if (id == 0xffffu) {
                    break;
                }
                cnt = leaf->count;
                for (i = 0; i < cnt; i++) {
                    if (id == leaf->face[i].id) {
                        found_va = leaf_va + 2u + (u32)i * 4u;
                        break;
                    }
                }
                if (found_va != 0u) {
                    break;
                }
                while (e[-1].plane == id) {
                    e--;
                    id = e->plane;
                }
                e--;
            }
            if (sp->t[0] < res->dist && found_va != 0u) {
                res->face = found_va;
                res->dist = sp->t[0];
            }
            sp--;
        }
    } while (sp >= stack);

    ds_stack_restore(sp_mark);
}
