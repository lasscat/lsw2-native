/* Converted from lsw2-cpp (func_02067710) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    s32 f0;
    ds_ptr f4;
} Elem_02067710;

typedef struct {
    ds_ptr f0;
    u8 f4;
    u8 f5;
    u8 f6;
} Unk_02067710;

void func_02067710(ds_ptr a0_va, ds_ptr a1_va, u8 a2, ds_ptr a3_va, s32 a4) {
    ds_ptr p;
    ds_ptr cur;
    u8 *a3 = DS_PTR(u8, a3_va);
    u32 i;
    u8 n;

    DS_FIELD_W(u8, a0_va, 5, a3[3]);
    DS_FIELD_W(u8, a0_va, 4, a2);
    DS_FIELD_W(u8, a0_va, 6, (u8)a4);
    n = DS_FIELD_R(u8, a0_va, 5);
    if (n == 0) {
        return;
    }
    func_020676e4((s32)a0_va, (s32)a3[3]);
    p = a3_va + 4u + (u32)func_020676e4((s32)a0_va, (s32)a3[3]);
    cur = DS_FIELD_R(ds_ptr, a1_va, 12);
    if (cur != 0) {
        cur = func_020e4600(cur, n, 8, 0, DS_ADDR(func_020677f0), 0);
    }
    DS_FIELD_W(ds_ptr, a0_va, 0, cur);
    DS_FIELD_W(ds_ptr, a1_va, 12,
               (u32)(DS_FIELD_R(ds_ptr, a1_va, 12) + (u32)(n * 8 + 8)));
    i = 0;
    while (i < n) {
        DS_FIELD_W(ds_ptr, (u32)(cur + (u32)(i * 8)), 4, p);
        p = (u32)(p + a3[i + 4]);
        i++;
    }
}
