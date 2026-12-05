/* Converted from lsw2-cpp (func_0205b248) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/*
 * Drops one reference from the shared entry hanging off a node returned by
 * func_0205af6c. The reference count is the 7-bit field at bits 16..22 of the
 * word at +8 (see func_0205b1e0). When the count reaches zero the entry's
 * buffer and the entry itself are released and func_0205b488 unlinks the node.
 */

typedef struct {
    s32 unk_00;
    u32 unk_04;
    u32 unk_08;} Unk0205b248Entry;

typedef struct {
    s32 unk_00;
    s32 unk_04;
    s32 unk_08;
    s32 unk_0c;
    ds_ptr unk_10;} Unk0205b248Node;

typedef struct {
    ds_ptr node;} Unk0205b248Iter;

static inline u32 refCount(u32 w) {
    return (w << 9) >> 25;
}

void func_0205b248(ds_ptr a0, u16 a1, ...) {
    ds_ptr mark;
    ds_ptr it_va;
    ds_ptr a1_va;
    ds_ptr res_va;
    Unk0205b248Iter *it;
    u32 *a1p;
    ds_ptr n;
    ds_ptr e;
    u32 w;
    u32 rc;

    mark   = ds_stack_mark();
    it_va  = ds_stack_alloc(sizeof(Unk0205b248Iter));
    a1_va  = ds_stack_alloc(sizeof(u32));
    res_va = ds_stack_alloc(sizeof(s32));
    it     = DS_PTR(Unk0205b248Iter, it_va);
    a1p    = DS_PTR(u32, a1_va);
    *a1p   = (u32) a1;

    func_0205af6c(it_va, a0, a1_va);
    n = it->node;
    e = DS_FIELD_R(ds_ptr, n, 0x10);
    w = DS_FIELD_R(u32, e, 0x8);
    if (refCount(w) == 0u) {
        ds_stack_restore(mark);
        return;
    }
    w  = DS_FIELD_R(u32, DS_FIELD_R(ds_ptr, n, 0x10), 0x8);
    rc = refCount(w);
    w  = (w & ~0x7f0000u) | (((rc - 1u) & 0x7fu) << 16);
    DS_FIELD_W(u32, DS_FIELD_R(ds_ptr, n, 0x10), 0x8, w);
    w = DS_FIELD_R(u32, DS_FIELD_R(ds_ptr, n, 0x10), 0x8);
    if (refCount(w) != 0u) {
        ds_stack_restore(mark);
        return;
    }
    func_0205e5b0((s32) DS_FIELD_R(u32, DS_FIELD_R(ds_ptr, n, 0x10), 0));
    func_0205e84c((s32) DS_FIELD_R(ds_ptr, n, 0x10));
    func_0205b488(res_va, a0, (s32) n);
    ds_stack_restore(mark);
}
