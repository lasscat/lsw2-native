/* Converted from lsw2-cpp (func_02028f04) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    s32 x, y, z;} Vec3i;

typedef struct {
    s16 v;} Ang;

typedef struct {
    Ang x, y, z;} Rot;

typedef struct {
    Rot a;
    Rot b;
    s32 c;} Pair;

typedef struct {
    ds_ptr base;
    s32 index;} Slot;

typedef struct {
    u8 pad[0x1C8];
    Rot rot;
    s16 dirty;} Node;

enum {
    FX32_ONE = 0x1000
}; /* 1.0 in 20.12 fixed point */

static inline Node *node_at(ds_ptr base, s32 i) {
    return DS_PTR(Node, base + (u32)(i * 0x28));
}

/* Sets the node's 3-word vector at +0x1BC to (1.0, 1.0, 1.0) through
 * func_0200c9e4, zeroes the three halfwords at +0x1C8 (copied through a
 * zeroed stack pair) and sets the halfword at +0x1CE to 1; calls
 * func_0200c7dc when the byte at +0x3CC of the 0x38-stride entry is set,
 * then sets bit 1 of word +8 of the object at arg0+0x14 when present. */
void func_02028f04(ds_ptr arg0) {
    Slot *slot = DS_PTR(Slot, arg0);
    ds_ptr mark = ds_stack_mark();
    ds_ptr scale_va = ds_stack_alloc(sizeof(Vec3i));
    Vec3i *scale = DS_PTR(Vec3i, scale_va);
    Pair p;
    Node *n;

    scale->x = FX32_ONE;
    scale->y = FX32_ONE;
    scale->z = FX32_ONE;
    func_0200c9e4((s32)slot->base, (s32)slot->index, scale_va);
    p.b.x.v  = 0;
    p.b.y.v  = 0;
    p.b.z.v  = 0;
    n        = node_at(slot->base, slot->index);
    p.a.x    = p.b.x;
    n->rot.x = p.a.x;
    p.a.y    = p.b.y;
    n->rot.y = p.a.y;
    p.a.z    = p.b.z;
    n->rot.z = p.a.z;
    n->dirty = 1;
    if (DS_FIELD_R(u8, slot->base + (u32)(slot->index * 0x38), 0x3CC) != 0) {
        func_0200c7dc((s32)slot->base, (s32)slot->index);
    }
    if (DS_FIELD_R(ds_ptr, arg0, 0x14) != 0) {
        DS_FIELD_R(s32, DS_FIELD_R(ds_ptr, arg0, 0x14), 8) |= 2;
    }
    ds_stack_restore(mark);
}
