/* Converted from lsw2-cpp (func_0200a158) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    s32 x;
    s32 y;
    s32 z;
} Vec3;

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
    s32 b1;
    s32 b2;
} Obj;

void func_0200a158(ds_ptr arg0, ds_ptr arg1_va, ds_ptr arg2_va, ds_ptr arg3) {
    Obj *arg1 = (arg1_va != 0u) ? DS_PTR(Obj, arg1_va) : NULL;
    Obj *arg2 = (arg2_va != 0u) ? DS_PTR(Obj, arg2_va) : NULL;
    ds_ptr mark = ds_stack_mark();
    ds_ptr v_va = ds_stack_alloc((u32)sizeof(Vec3));
    ds_ptr o_va = ds_stack_alloc((u32)sizeof(Obj));
    Vec3 *v = DS_PTR(Vec3, v_va);
    Obj *o = DS_PTR(Obj, o_va);
    s32 sx;
    s32 sy;
    s32 sz;

    o->vptr = DS_ADDR(data_020fcd18);
    o->p0   = 0;
    o->p1   = 0;
    o->p2   = 0;
    o->f10  = 0;
    o->a0   = 0;
    o->a1   = 0;
    o->a2   = 0;
    o->sum  = 0;
    func_0200af88((ds_ptr)((u32)o_va + 0x24u), -1);
    o->f24[2] = 0;
    o->vptr   = DS_ADDR(data_020fe438);
    o->b0     = 0;
    o->b1     = 0;
    o->b2     = 0;
    o->f24[1] = 5;
    if ((o_va + 4u) != (arg2_va + 4u)) {
        o->p0 = arg2->p0;
        o->p1 = arg2->p1;
        o->p2 = arg2->p2;
    }

    sx  = arg1->b0 + arg2->b0;
    sz  = arg1->b2 + arg2->b2;
    sy  = arg1->b1 + arg2->b1;
    v->x = sx;
    v->y = sy;
    v->z = sz;
    func_0204c594(o_va, v_va);
    func_02009770(arg0, (ds_ptr)((u32)arg1_va + 4u), arg3, o_va);
    ds_stack_restore(mark);
}
