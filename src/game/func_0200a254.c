/* Converted from lsw2-cpp (func_0200a254) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    s32 v;} Scalar;

typedef struct {
    ds_ptr vptr;
    s32 p0;
    s32 p1;
    s32 p2;
    s32 f10;
    s32 a0;
    s32 a1;
    s32 a2;
    s32 sum;
    u8 f24[4];
    s32 b0;
    s32 b1;} Obj;

void func_0200a254(ds_ptr arg0, ds_ptr arg1_va, ds_ptr arg2_va, ds_ptr arg3) {
    Obj *arg1 = (arg1_va != 0u) ? DS_PTR(Obj, arg1_va) : NULL;
    Obj *arg2 = (arg2_va != 0u) ? DS_PTR(Obj, arg2_va) : NULL;
    ds_ptr mark;
    ds_ptr o_va;
    Scalar s;

    /* Local Obj o lives at sp+0x8 (0x30 bytes) in ARM; allocate it in the DS
     * scratch stack because its address is passed to the other DS functions. */
    mark = ds_stack_mark();
    o_va = ds_stack_alloc(0x30);

    DS_FIELD_W(ds_ptr, o_va, 0x00, DS_ADDR(data_020fcd18));
    DS_FIELD_W(s32, o_va, 0x04, 0);
    DS_FIELD_W(s32, o_va, 0x08, 0);
    DS_FIELD_W(s32, o_va, 0x0C, 0);
    DS_FIELD_W(s32, o_va, 0x10, 0);
    DS_FIELD_W(s32, o_va, 0x14, 0);
    DS_FIELD_W(s32, o_va, 0x18, 0);
    DS_FIELD_W(s32, o_va, 0x1C, 0);
    DS_FIELD_W(s32, o_va, 0x20, 0);
    func_0200af88(o_va + 0x24, -1);          /* &o.f24[0] */
    DS_FIELD_W(u8, o_va, 0x26, 0);           /* o.f24[2] = 0 */
    DS_FIELD_W(ds_ptr, o_va, 0x00, DS_ADDR(data_020fe484));
    DS_FIELD_W(s32, o_va, 0x28, DS_GLOBAL(s32, data_020ff9a8));
    DS_FIELD_W(s32, o_va, 0x2C, DS_GLOBAL(s32, data_020ff9a8));
    DS_FIELD_W(u8, o_va, 0x25, 3);           /* o.f24[1] = 3 */
    if ((o_va + 0x04) != (arg2_va + 0x04)) {
        DS_FIELD_W(s32, o_va, 0x04, arg2->p0);
        DS_FIELD_W(s32, o_va, 0x08, arg2->p1);
        DS_FIELD_W(s32, o_va, 0x0C, arg2->p2);
    }

    s.v = arg1->b0 + arg2->b0;
    func_0204d27c(o_va, s.v);
    s.v = arg1->b1 + arg2->b1;
    func_0204d250(o_va, s.v);
    func_02009b88(arg0, arg1_va + 0x04, arg3, o_va);
    ds_stack_restore(mark);
}
