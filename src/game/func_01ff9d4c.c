/* Converted from lsw2-cpp (func_01ff9d4c) for lsw2-native (32-bit NDS Virtual Arena). */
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

/* Build a local shape object from two objects and pass it to func_01ff9c88. */
s32 func_01ff9d4c(ds_ptr arg0_va, ds_ptr arg1_va) {
    Obj *arg0       = DS_PTR(Obj, arg0_va);
    Obj *arg1       = DS_PTR(Obj, arg1_va);
    ds_ptr sp_mark  = ds_stack_mark();
    ds_ptr shape_va = ds_stack_alloc((u32)sizeof(Obj));
    ds_ptr sum_va   = ds_stack_alloc((u32)sizeof(Vec3));
    Obj *shape      = DS_PTR(Obj, shape_va);
    Vec3 *sum       = DS_PTR(Vec3, sum_va);
    s32 sx;
    s32 sy;
    s32 sz;
    s32 res;

    shape->vptr = DS_ADDR(data_020fcd18);
    shape->p0   = 0;
    shape->p1   = 0;
    shape->p2   = 0;
    shape->f10  = 0;
    shape->a0   = 0;
    shape->a1   = 0;
    shape->a2   = 0;
    shape->sum  = 0;
    func_0200af88(shape_va + (u32)offsetof(Obj, f24), -1);
    shape->f24[2] = 0;
    shape->vptr   = DS_ADDR(data_020fe438);
    shape->b0     = 0;
    shape->b1     = 0;
    shape->b2     = 0;
    shape->f24[1] = 5;
    if (shape_va + (u32)offsetof(Obj, p0) != arg1_va + (u32)offsetof(Obj, p0)) {
        shape->p0 = arg1->p0;
        shape->p1 = arg1->p1;
        shape->p2 = arg1->p2;
    }

    sx     = arg0->b0 + arg1->b0;
    sz     = arg0->b2 + arg1->b2;
    sy     = arg0->b1 + arg1->b1;
    sum->x = sx;
    sum->y = sy;
    sum->z = sz;
    func_0204c594(shape_va, sum_va);
    res = func_01ff9c88(shape_va, arg0_va + (u32)offsetof(Obj, p0));
    ds_stack_restore(sp_mark);
    return res;
}
