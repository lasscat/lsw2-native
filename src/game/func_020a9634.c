/* Converted from lsw2-cpp (func_020a9634) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x020a9634 (148 bytes).
 * Names and types are inferred from the binary.
 */
typedef struct Vec3 {
    s32 x;
    s32 y;
    s32 z;} Vec3;

void func_020a9634(ds_ptr arg0, ds_ptr arg1) {
    Vec3 zero;
    s32 changed;
    ds_ptr mark;
    ds_ptr zero_va;

    zero.x  = 0;
    zero.y  = 0;
    zero.z  = 0;
    changed = 0;
    if ((DS_FIELD_R(s32, arg0, 0x28) != DS_FIELD_R(s32, arg1, 0)) ||
        (DS_FIELD_R(s32, arg0, 0x2C) != DS_FIELD_R(s32, arg1, 4)) ||
        (DS_FIELD_R(s32, arg0, 0x30) != DS_FIELD_R(s32, arg1, 8))) {
        changed = 1;
    }
    if (changed != 0) {
        if ((arg0 + 0x28) != arg1) {
            DS_FIELD_W(s32, arg0, 0x28, DS_FIELD_R(s32, arg1, 0));
            DS_FIELD_W(s32, arg0, 0x2C, DS_FIELD_R(s32, arg1, 4));
            DS_FIELD_W(s32, arg0, 0x30, DS_FIELD_R(s32, arg1, 8));
        }
        DS_FIELD_W(u8, arg0, 0x49, 1);
    }
    mark = ds_stack_mark();
    zero_va = ds_stack_alloc((u32)sizeof(Vec3));
    *DS_PTR(Vec3, zero_va) = zero;
    func_020aa76c(arg0, zero_va);
    func_020a019c(arg0, zero_va);
    ds_stack_restore(mark);
}
