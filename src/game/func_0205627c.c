/* Converted from lsw2-cpp (func_0205627c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x0205627c (entry in pointer table data_020ed928).
 * Looks up an object by record bytes 6 and 7 (func_02067080; NULL = no object, nothing done).
 * Record halfwords 0, 2, 4 are signed integer x, y, z; they are scaled to 20.12 fixed point
 * and, if they differ from the object's vector at +0xb0, copied there and dirty byte +0xd1 is set.
 * Record byte 8 indexes func_02098440's degree table, giving a 16-bit binary angle; if it differs
 * from the object's halfword at +0xca it is stored there and dirty byte +0xd0 is set.
 * Sibling func_020561e8 updates the same vector/+0xd1 pair from a Vec3 table.
 */
typedef struct {
    s32 x;
    s32 y;
    s32 z;} Vec3;

typedef struct {
    u16 value;} Halfword;

enum {
    FX32_SHIFT = 12,
};

static inline void Vec3_set(Vec3 *v, s32 x, s32 y, s32 z) {
    v->x = x;
    v->y = y;
    v->z = z;
}

void func_0205627c(s32 arg0, s32 arg1) {
    u8 *keys = DS_PTR(u8, arg1);
    s32 obj;
    ds_ptr mark;
    ds_ptr value_va;
    ds_ptr angle_va;
    Vec3 *slot;
    s32 changed;
    Halfword angle_copy;

    obj = func_02067080(arg0, keys[6], keys[7]);
    if (obj == 0) {
        return;
    }
    mark = ds_stack_mark();
    value_va = ds_stack_alloc(0xc);
    angle_va = ds_stack_alloc(0x2);
    slot = DS_PTR(Vec3, value_va);
    Vec3_set(slot, (s32) * (s16 *) (keys + 0) << FX32_SHIFT, (s32) * (s16 *) (keys + 2) << FX32_SHIFT,
             (s32) * (s16 *) (keys + 4) << FX32_SHIFT);
    if (DS_FIELD_R(s32, obj, 0xb0) != slot->x || DS_FIELD_R(s32, obj, 0xb4) != slot->y ||
        DS_FIELD_R(s32, obj, 0xb8) != slot->z) {
        changed = 1;
    } else {
        changed = 0;
    }
    if (changed != 0) {
        if ((ds_ptr) obj + 0xb0 != value_va) {
            DS_FIELD_W(s32, obj, 0xb0, slot->x);
            DS_FIELD_W(s32, obj, 0xb4, slot->y);
            DS_FIELD_W(s32, obj, 0xb8, slot->z);
        }
        DS_FIELD_W(u8, obj, 0xd1, 1);
    }
    func_02098440(angle_va, keys[8]);
    angle_copy.value = DS_FIELD_R(u16, angle_va, 0);
    if (DS_FIELD_R(u16, obj, 0xca) != angle_copy.value) {
        DS_FIELD_W(u16, obj, 0xca, angle_copy.value);
        DS_FIELD_W(u8, obj, 0xd0, 1);
    }
    ds_stack_restore(mark);
}
