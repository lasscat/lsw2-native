/* Converted from lsw2-cpp (func_02008c44) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    s32 x;
    s32 y;
    s32 z;} Vec3;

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
    s8 f24[4];
    s32 b0;
    s32 b1;
    s32 b2;} Obj;

void func_02008c44(ds_ptr out_va, ds_ptr a1_va, ds_ptr a2_va, ds_ptr a3) {
    Vec3 *out = (out_va != 0u) ? DS_PTR(Vec3, out_va) : NULL;
    Obj *a1 = (a1_va != 0u) ? DS_PTR(Obj, a1_va) : NULL;
    Obj *a2 = (a2_va != 0u) ? DS_PTR(Obj, a2_va) : NULL;
    ds_ptr mark;
    ds_ptr o1_va;
    ds_ptr v1_va;
    ds_ptr o2_va;
    ds_ptr v2_va;
    Obj *o1;
    Vec3 *v1;
    Obj *o2;
    Vec3 *v2;
    s32 sx;
    s32 sy;
    s32 sz;
    mark = ds_stack_mark();
    o1_va = ds_stack_alloc((u32)sizeof(Obj));
    v1_va = ds_stack_alloc((u32)sizeof(Vec3));
    o2_va = ds_stack_alloc((u32)sizeof(Obj));
    v2_va = ds_stack_alloc((u32)sizeof(Vec3));
    o1 = DS_PTR(Obj, o1_va);
    v1 = DS_PTR(Vec3, v1_va);
    o2 = DS_PTR(Obj, o2_va);
    v2 = DS_PTR(Vec3, v2_va);
    switch (a1->f24[1]) {
        case 0:
            switch (a2->f24[1]) {
                case 0:
                    func_0200a070(out_va, a1_va, a2_va, a3);
                    ds_stack_restore(mark);
                    return;
                case 3:
                case 5:
                case 11:
                    break;
            }
            break;
        case 3:
            switch (a2->f24[1]) {
                case 0:
                    break;
                case 3:
                    func_0200a254(out_va, a1_va, a2_va, a3);
                    ds_stack_restore(mark);
                    return;
                case 5:
                    o1->vptr = DS_ADDR(data_020fcd18);
                    o1->p0   = 0;
                    o1->p1   = 0;
                    o1->p2   = 0;
                    o1->f10  = 0;
                    o1->a0   = 0;
                    o1->a1   = 0;
                    o1->a2   = 0;
                    o1->sum  = 0;
                    /* ARM: add r0,sp,#0x70 with o1 at sp+0x4c -> f24 at +0x24. */
                    func_0200af88(o1_va + 0x24u, (s8)-1);
                    o1->f24[2] = 0;
                    o1->vptr   = DS_ADDR(data_020fe438);
                    o1->b0     = 0;
                    o1->b1     = 0;
                    o1->b2     = 0;
                    o1->f24[1] = 5;
                    if (&o1->p0 != &a1->p0) {
                        o1->p0 = a1->p0;
                        o1->p1 = a1->p1;
                        o1->p2 = a1->p2;
                    }
                    sx   = a1->b1;
                    sy   = a1->b0;
                    sz   = a1->b1;
                    v1->x = sx;
                    v1->y = sy;
                    v1->z = sz;
                    func_0204c594(o1_va, v1_va);
                    func_0200a158(out_va, o1_va, a2_va, a3);
                    ds_stack_restore(mark);
                    return;
                case 11:
                    func_0200a3fc(out_va, a2_va, a1_va, a3);
                    ds_stack_restore(mark);
                    return;
            }
            break;
        case 5:
            switch (a2->f24[1]) {
                case 0:
                    break;
                case 3:
                    o2->vptr = DS_ADDR(data_020fcd18);
                    o2->p0   = 0;
                    o2->p1   = 0;
                    o2->p2   = 0;
                    o2->f10  = 0;
                    o2->a0   = 0;
                    o2->a1   = 0;
                    o2->a2   = 0;
                    o2->sum  = 0;
                    /* ARM: add r0,sp,#0x30 with o2 at sp+0xc -> f24 at +0x24. */
                    func_0200af88(o2_va + 0x24u, (s8)-1);
                    o2->f24[2] = 0;
                    o2->vptr   = DS_ADDR(data_020fe438);
                    o2->b0     = 0;
                    o2->b1     = 0;
                    o2->b2     = 0;
                    o2->f24[1] = 5;
                    if (&o2->p0 != &a2->p0) {
                        o2->p0 = a2->p0;
                        o2->p1 = a2->p1;
                        o2->p2 = a2->p2;
                    }
                    sx   = a2->b1;
                    sy   = a2->b0;
                    sz   = a2->b1;
                    v2->x = sx;
                    v2->y = sy;
                    v2->z = sz;
                    func_0204c594(o2_va, v2_va);
                    func_0200a158(out_va, a1_va, o2_va, a3);
                    ds_stack_restore(mark);
                    return;
                case 5:
                    func_0200a158(out_va, a1_va, a2_va, a3);
                    ds_stack_restore(mark);
                    return;
                case 11:
                    break;
            }
            break;
        case 11:
            switch (a2->f24[1]) {
                case 0:
                    break;
                case 3:
                    func_0200a3fc(out_va, a1_va, a2_va, a3);
                    ds_stack_restore(mark);
                    return;
                case 5:
                case 11:
                    break;
            }
            break;
    }
    out->x = DS_PTR(s32, DS_ADDR(data_020ff9b4))[0];
    out->y = DS_PTR(s32, DS_ADDR(data_020ff9b4))[1];
    out->z = DS_PTR(s32, DS_ADDR(data_020ff9b4))[2];
    ds_stack_restore(mark);
}
