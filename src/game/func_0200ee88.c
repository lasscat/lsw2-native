/* Converted from lsw2-cpp (func_0200ee88) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    s32 v;} Fx;

typedef struct Node {
    u8 pad_00[0xbc];
    s32 sx;
    s32 sy;
    u8 pad_c4[0xd1 - 0xc4];
    u8 dirty;
    u8 pad_d2[0xdc - 0xd2];
    s32 dc;
    s32 e0;
    s32 e4;
    s32 e8;
    u8 pad_ec[0xf6 - 0xec];
    u8 f6;} Node;

typedef struct Ref {
    ds_ptr owner;
    ds_ptr next;} Ref;

typedef struct {
    u16 id;
    u8 pad_02[6];
    u8 name[0x10];} Entry;

typedef struct Self {
    u8 pad_000[0x6bb];
    u8 idx;
    u8 pad_6bc[0x820 - 0x6bc];
    Ref ref820;
    Ref ref828;
    s32 f830;} Self;

static inline void node_set_sx_fx(Node *n, Fx v) {
    if (n->sx != v.v) {
        n->sx    = v.v;
        n->dirty = 1;
    }
}

static inline void node_set_sy_fx(Node *n, Fx v) {
    if (n->sy != v.v) {
        n->sy    = v.v;
        n->dirty = 1;
    }
}

static inline void node_set_sx(Node *n, s32 v) {
    node_set_sx_fx(n, (Fx) {v});
}

static inline void node_set_sy(Node *n, s32 v) {
    node_set_sy_fx(n, (Fx) {v});
}

/*
 * A Ref is a tracked reference to an object: owner is the DS address of the
 * chain-head slot (object+4), next is the following Ref address in that chain.
 */

/* Remove r from its object's chain (no-op when r is unbound). */
static inline void ref_unlink(Ref *r) {
    ds_ptr owner = r->owner;
    if (owner != 0) {
        ds_ptr slot = owner;
        ds_ptr r_va  = ds_host_to_va(r);
        while (DS_FIELD_R(ds_ptr, slot, 0) != r_va) {
            slot = DS_FIELD_R(ds_ptr, slot, 0) + 4;
        }
        DS_FIELD_W(ds_ptr, slot, 0, r->next);
    }
}

/* Rebind d to the object s refers to: chain head -> object -> chain head. */
static inline void ref_assign(Ref *d, Ref *s) {
    ds_ptr object = s->owner;
    if (object != 0) {
        object -= 4;
    }
    if (object != 0) {
        object += 4;
    }
    ref_unlink(d);
    if (object != 0) {
        d->owner = object;
        d->next  = DS_FIELD_R(ds_ptr, object, 0);
        DS_FIELD_W(ds_ptr, object, 0, ds_host_to_va(d));
    } else {
        d->owner = 0;
        d->next  = 0;
    }
}

/* d = node, through a temporary Ref built by func_0200f244. */
static inline void ref_set(Ref *d, ds_ptr n_va) {
    ds_ptr mark   = ds_stack_mark();
    ds_ptr tmp_va = ds_stack_alloc(8);
    Ref *tmp      = DS_PTR(Ref, tmp_va);
    func_0200f244(tmp_va, n_va);
    ref_assign(d, tmp);
    ref_unlink(tmp);
    ds_stack_restore(mark);
}

enum {
    MESH_ALLOC_SIZE = 0x2c,
    MAT_ALLOC_SIZE  = 0xc,
    NODE_ALLOC_SIZE = 0xf8,
};

/*
 * Rebuilds the two nodes referenced at self+0x820 and self+0x828.
 * func_0200ee24 first ORs 2 into +8 of the current referents and clears
 * self->f830. Node 1: mesh from resource 0x26c, scale 0x7000.
 * Node 2: mesh from table entry self->idx (name and id), scale 0x5000.
 * The scale setters mark a node dirty (+0xd1) only on change. Each node is
 * bound into its Ref slot, then self->f830 is set to 0x3c.
 */
void func_0200ee88(ds_ptr self_va) {
    Self *self = (self_va != 0u) ? DS_PTR(Self, self_va) : NULL;
    ds_ptr res;
    ds_ptr mesh;
    ds_ptr mat;
    ds_ptr n;
    Node *np;
    ds_ptr name_va;
    u16 id;

    func_0200ee24(self_va);
    res = func_0205ab58(0x26c);

    mesh = func_0205e80c(MESH_ALLOC_SIZE, 3, 4);
    if (mesh != 0) {
        mesh = func_02059fb4(mesh, 0x40, 0x40, 3);
    }
    func_0205a63c(mesh, (s32)(res + 0x20));
    func_0205a060(mesh);
    mat = func_0205e80c(MAT_ALLOC_SIZE, 3, 4);
    if (mat != 0) {
        mat = func_0205a96c(mat, 0x10);
    }
    func_0205aa74(mat, (s32)res);
    func_0205a9ec(mat);
    n = func_0205e80c(NODE_ALLOC_SIZE, 0, 4);
    if (n != 0) {
        n = func_020199d0(n, 0, (s32)mesh, (s32)mat);
    }
    np = DS_PTR(Node, n);
    node_set_sx(np, 0x7000);
    node_set_sy(np, 0x7000);
    np->dc = 0;
    np->e0 = 0x800;
    np->e4 = 0x26800;
    np->e8 = 0x26000;
    np->f6 = 1;
    ref_set(&self->ref820, n);

    mesh = func_0205e80c(MESH_ALLOC_SIZE, 3, 4);
    if (mesh != 0) {
        /* ARM: data_020ef57c + idx*24 + offsetof(Entry,name)=8 */
        name_va = DS_ADDR(data_020ef57c) + (u32)self->idx * 24 + 8;
        mesh = func_0205a018(mesh, (s32)name_va, 0);
    }
    func_0205a060(mesh);
    mat = func_0205e80c(MAT_ALLOC_SIZE, 3, 4);
    if (mat != 0) {
        mat = func_0205a96c(mat, 0x10);
    }
    id = DS_PTR(Entry, DS_ADDR(data_020ef588) + (u32)self->idx * 24)->id;
    func_0205aa74(mat, (s32)func_0205ab44(id));
    func_0205a9ec(mat);
    n = func_0205e80c(NODE_ALLOC_SIZE, 0, 4);
    if (n != 0) {
        n = func_020199d0(n, 0, (s32)mesh, (s32)mat);
    }
    np = DS_PTR(Node, n);
    node_set_sx(np, 0x5000);
    node_set_sy(np, 0x5000);
    np->dc = 0;
    np->e0 = 0;
    np->e4 = 0x20000;
    np->e8 = 0x20000;
    np->f6 = 1;
    ref_set(&self->ref828, n);

    self->f830 = 0x3c;
}
