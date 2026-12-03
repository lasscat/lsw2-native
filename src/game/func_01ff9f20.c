/* Converted from lsw2-cpp (func_01ff9f20) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 ITCM at 0x01ff9f20 (616 bytes). */
enum {
    FLAG_REQUIRED = 0x4,
    FLAG_EXCLUDED = 0x200002,
    FX_SHIFT      = 12,
    FX_HALF       = 0x800,
};

typedef struct {
    s32 x;
    s32 y;
    s32 z;
} Vec3;

typedef struct {
    s32 cur;
    s32 col;
    s32 row;
    s32 col_min;
    s32 col_max;
    s32 row_max;
} GridIter;

typedef struct Node {
    s32 f0;
    Vec3 pos;
    u8 pad[0x26 - 0x10];
    u8 active;
} Node;

typedef struct Obj {
    s32 f0;
    s32 f4;
    u32 flags;
    u8 pad[0x20 - 0xC];
    ds_ptr node;
    u8 pad2[0x84 - 0x24];
    s32 group;
} Obj;

typedef struct GridEntry {
    ds_ptr obj;
    ds_ptr next;
} GridEntry;

typedef struct {
    s32 w;
    Vec3 v;
    s32 dist;
    s32 f14;
    ds_ptr hit;
} Out;

static inline void vec_set(Vec3 *d, const Vec3 *s) {
    if (d != s) {
        d->x = s->x;
        d->y = s->y;
        d->z = s->z;
    }
}

static inline void vec_add(Vec3 *d, const Vec3 *a, const Vec3 *b) {
    s32 z = a->z + b->z;
    s32 y = a->y + b->y;
    s32 x = a->x + b->x;
    d->x  = x;
    d->y  = y;
    d->z  = z;
}

static inline s32 vec_dot(const Vec3 *a, const Vec3 *b) {
    return (s32)(((s64)a->x * b->x + (s64)a->y * b->y + (s64)a->z * b->z + FX_HALF) >> FX_SHIFT);
}

static inline s32 can_collide(ds_ptr self_va, ds_ptr node_va, ds_ptr other_va, ds_ptr other_node_va) {
    Obj *self  = DS_PTR(Obj, self_va);
    Obj *other = DS_PTR(Obj, other_va);
    if ((other->flags & FLAG_REQUIRED) != FLAG_REQUIRED) {
        return 0;
    }
    if (other->flags & FLAG_EXCLUDED) {
        return 0;
    }
    if (self_va == other_va) {
        return 0;
    }
    if (other_node_va == 0u || DS_PTR(Node, other_node_va)->active == 0) {
        return 0;
    }
    if (!(DS_PTR(u32, DS_ADDR(data_027e007c))[self->group] & (1u << other->group))) {
        return 0;
    }
    return func_01ff84bc(node_va, other_node_va);
}

void func_01ff9f20(ds_ptr self_va, ds_ptr node_va, ds_ptr delta_va, ds_ptr out_va) {
    Node *node     = DS_PTR(Node, node_va);
    Vec3 *delta    = DS_PTR(Vec3, delta_va);
    Out *out       = DS_PTR(Out, out_va);
    ds_ptr sp_mark = ds_stack_mark();
    ds_ptr it_va   = ds_stack_alloc((u32)sizeof(GridIter));
    ds_ptr v_va    = ds_stack_alloc((u32)sizeof(Vec3));
    Vec3 *v        = DS_PTR(Vec3, v_va);
    Vec3 orig;
    Vec3 moved;
    ds_ptr e_va;
    ds_ptr other_va;
    ds_ptr other_node_va;
    s32 dot;

    orig.x = node->pos.x;
    orig.y = node->pos.y;
    orig.z = node->pos.z;
    vec_add(&moved, &orig, delta);
    vec_set(&node->pos, &moved);

    func_02055530(it_va, DS_ADDR(data_021094ac), self_va);
    while (!func_02055684(it_va)) {
        for (e_va = func_02055660(it_va); e_va != 0u; e_va = DS_PTR(GridEntry, e_va)->next) {
            other_va      = DS_PTR(GridEntry, e_va)->obj;
            other_node_va = DS_PTR(Obj, other_va)->node;
            if (can_collide(self_va, node_va, other_va, other_node_va)) {
                vec_set(&node->pos, &orig);
                func_02008c44(v_va, node_va, other_node_va, delta_va);
                dot = vec_dot(v, delta);
                if (dot < 0) {
                    vec_set(&out->v, v);
                    out->hit  = other_va;
                    out->dist = 0;
                    ds_stack_restore(sp_mark);
                    return;
                }
                vec_set(&node->pos, &moved);
            }
        }
        func_02055630(it_va);
    }
    vec_set(&node->pos, &orig);
    ds_stack_restore(sp_mark);
}
