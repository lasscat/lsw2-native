/* Converted from lsw2-cpp (func_0204f39c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct Obj {
    s32 f00;
    s32 f04;
    s32 f08;
    s32 f0c;
    ds_ptr f10;         /* 0x10: callback address */
    s32 f14;
    s32 f18;
    s32 f1c;
    ds_ptr f20;         /* 0x20 */
    s32 f24;
    s32 f28;
    s32 f2c;
    s32 f30;
    s32 f34;
    s32 f38;
    s32 f3c;
    u8 f40;             /* 0x40 */
} Obj;

typedef struct {
    ds_ptr p;
    u8 status;
    u8 pad[3];} Result;

typedef struct {
    s32 f0;
    s32 f1;
    s32 f2;
    s32 f3;
    s32 f4;
    s32 f5;
    ds_ptr f6;} Local;

void func_0204f39c(ds_ptr out_va, ds_ptr obj_va, ds_ptr vec_va, ds_ptr arg4) {
    ds_ptr mark = ds_stack_mark();
    ds_ptr mat_va = ds_stack_alloc(24u);
    ds_ptr loc_va = ds_stack_alloc((u32)sizeof(Local));
    ds_ptr res_va = ds_stack_alloc((u32)sizeof(Result));
    Local *loc = DS_PTR(Local, loc_va);
    Result *res = DS_PTR(Result, res_va);
    ds_ptr f20;
    s32 i;

    f20 = DS_FIELD_R(ds_ptr, obj_va, 0x20u);
    func_0204c5fc(mat_va, (s32) (f20 + 4u), (s32) (f20 + 0x14u));
    DS_FIELD_W(u8, obj_va, 0x40u, 0u);

    loc->f0 = 0;
    loc->f1 = 0;
    loc->f2 = 0;
    loc->f3 = 0;
    loc->f5 = 0;
    loc->f6 = 0u;
    loc->f4 = 0x2000;
    func_01ffa338(obj_va, f20, mat_va, vec_va, (s32) arg4, loc_va);

    if (loc->f4 <= 0x1000) {
        res->p = loc->f6;
        if (loc->f6 == 0u) {
            if (loc->f2 >= 0xb33) {
                res->status = 1;
                DS_FIELD_W(u8, obj_va, 0x40u, 1u);
            } else {
                res->status = 2;
            }
        }
        DS_ICALL(DS_FIELD_R(ds_ptr, obj_va, 0x10u),
                 void (*)(ds_ptr, ds_ptr), obj_va, res_va);
        if (loc->f6 != 0u) {
            res->p = obj_va;
            DS_ICALL(DS_FIELD_R(ds_ptr, loc->f6, 0x10u),
                     void (*)(ds_ptr, ds_ptr), loc->f6, res_va);
        }
        for (i = 0; i < 3; i++) {
            DS_FIELD_W(s32, out_va, (u32) i * 4u,
                       DS_FIELD_R(s32, DS_ADDR(data_020ff9b4), (u32) i * 4u));
        }
        ds_stack_restore(mark);
        return;
    }

    for (i = 0; i < 3; i++) {
        DS_FIELD_W(s32, out_va, (u32) i * 4u,
                   DS_FIELD_R(s32, vec_va, (u32) i * 4u));
    }
    ds_stack_restore(mark);
}
