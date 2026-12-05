/* Converted from lsw2-cpp (func_0205b4e8) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    u16 unk_00;
    s32 unk_04;} Unk0205b4e8Val;

typedef struct Unk0205b4e8Node {
    ds_ptr unk_00;
    ds_ptr unk_04;
    ds_ptr unk_08;
    Unk0205b4e8Val unk_0c;} Unk0205b4e8Node;

typedef struct {
    s32 unk_00;
    ds_ptr unk_04;
    ds_ptr unk_08;} Unk0205b4e8Tree;

/* Scope guard that frees the new node unless it was linked in. */
typedef struct {
    u8 unk_00;
    ds_ptr unk_04;
    ds_ptr unk_08;
    ds_ptr unk_0c;
    ds_ptr unk_10;} Unk0205b4e8Guard;

/* Destructor of the guard: frees the node if it is still held. */
// FAKE: void * parameter (a typed Unk0205b4e8Guard * lets mwcc split the guard into registers); keeps the guard in stack
// memory like the C++ destructor's this
static inline void guard_release(void *guard) {
    Unk0205b4e8Guard *g = guard;
    if (g->unk_10 != 0) {
        func_0205e84c(g->unk_10);
    }
}

ds_ptr func_0205b4e8(ds_ptr tree_va, ds_ptr parent_va, s32 left, s32 first, ds_ptr val_va) {
    Unk0205b4e8Guard g;
    ds_ptr node;

    if (DS_FIELD_R(s32, tree_va, 0) == -1) {
        func_020e0ad4(DS_ADDR(data_020fe57c));
        ds_abort();
    }
    node = func_0205e824(0x14);
    if (node == 0) {
        func_020e0ad4(DS_ADDR(data_020fe560));
        ds_abort();
    }
    g.unk_00 = 0;
    g.unk_04 = node;
    g.unk_08 = node;
    g.unk_0c = tree_va + 4;
    g.unk_10 = node;

    // FAKE: always true; the null test a C++ placement-new expression (non-throwing operator new) performs
    {
        Unk0205b4e8Val *pv = DS_PTR(Unk0205b4e8Val, node + 0xc);
        if (pv != 0) {
            pv->unk_00 = DS_FIELD_R(u16, val_va, 0);
            pv->unk_04 = DS_FIELD_R(s32, val_va, 4);
        }
    }
    DS_FIELD_W(ds_ptr, node, 4, 0);
    g.unk_10 = 0;
    DS_FIELD_W(ds_ptr, node, 0, 0);
    // FAKE: always true; the null test a C++ placement-new expression (non-throwing operator new) performs
    {
        ds_ptr *pp = DS_PTR(ds_ptr, node + 8);
        if (pp != 0) {
            *pp = parent_va;
        }
    }
    if (left != 0) {
        DS_FIELD_W(ds_ptr, parent_va, 0, node);
    } else {
        DS_FIELD_W(ds_ptr, parent_va, 4, node);
    }
    DS_FIELD_W(s32, tree_va, 0, DS_FIELD_R(s32, tree_va, 0) + 1);
    func_0205b644(node, DS_FIELD_R(ds_ptr, tree_va, 4));
    if (first != 0) {
        DS_FIELD_W(ds_ptr, tree_va, 8, node);
    }
    guard_release(&g);
    return node;
}
