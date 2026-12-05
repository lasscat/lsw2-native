/* Converted from lsw2-cpp (func_01ffa338) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct Vec3 {
    s32 x;
    s32 y;
    s32 z;
} Vec3;

typedef struct Res {
    ds_ptr idx;
    s32 dist;
} Res;

typedef struct Table {
    u8 pad[0x10];
    s32 off;
} Table;

typedef struct Model {
    s32 f0;
    ds_ptr tab;
} Model;

typedef struct Node {
    u8 pad[0x26];
    u8 active;
} Node;

typedef struct Hit {
    s32 w;
    Vec3 v;
} Hit;

typedef struct Out {
    s32 w;
    Vec3 v;
    s32 dist;
    ds_ptr idx;
} Out;

enum {
    MAX_HIT_DIST = 0x2000, /* callers preset out->dist to this "nothing found" value */
    ENTRY_SIZE   = 12      /* stride of the table entries indexed by *r.idx */
};

static inline void vec_set(Vec3 *d, const Vec3 *s) {
    if (d != s) {
        d->x = s->x;
        d->y = s->y;
        d->z = s->z;
    }
}

/* ITCM query helper. Asks func_01ff9188 for the nearest entry of the model table
 * (arg4) against box/pos. When its distance is below MAX_HIT_DIST, the indexed
 * table entry is expanded by func_0204c7b0 and stored in *out together with the
 * distance and the index pointer. Otherwise, if node is set and its byte at 0x26
 * is non-zero, the query is handed on to func_01ff9f20 with the same out record.
 */
void func_01ffa338(ds_ptr obj_va, ds_ptr node_va, ds_ptr box_va, ds_ptr pos_va, s32 arg4, ds_ptr out_va) {
    ds_ptr model_va = (ds_ptr)arg4;
    const Node *node = (node_va != 0u) ? DS_PTR(const Node, node_va) : NULL;
    Out *out = DS_PTR(Out, out_va);
    ds_ptr sp_mark = ds_stack_mark();
    ds_ptr r_va = ds_stack_alloc((u32)sizeof(Res));
    ds_ptr h_va = ds_stack_alloc((u32)sizeof(Hit));
    const Res *r = DS_PTR(const Res, r_va);
    const Hit *h = DS_PTR(const Hit, h_va);

    func_01ff9188(r_va, model_va, box_va, pos_va);
    if (r->dist < MAX_HIT_DIST) {
        ds_ptr t_va = DS_PTR(const Model, model_va)->tab;
        const Table *t = DS_PTR(const Table, t_va);
        u16 idx_val = DS_FIELD_R(u16, r->idx, 0u);
        func_0204c7b0(h_va, t_va + (u32)t->off + (u32)idx_val * ENTRY_SIZE);
        out->w = h->w;
        vec_set(&out->v, &h->v);
        out->dist = r->dist;
        out->idx  = r->idx;
        ds_stack_restore(sp_mark);
        return;
    }
    if (node != NULL && node->active != 0u) {
        func_01ff9f20(obj_va, node_va, pos_va, out_va);
    }
    ds_stack_restore(sp_mark);
}
