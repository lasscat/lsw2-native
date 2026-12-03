/* Converted from lsw2-cpp (func_02067710) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    s32 f0;
    ds_ptr f4;} Elem_02067710;

typedef struct {
    ds_ptr f0;
    u8 f4;
    u8 f5;
    u8 f6;} Unk_02067710;

void func_02067710(ds_ptr a0_va, ds_ptr a1_va, u8 a2, ds_ptr a3_va, s32 a4) {
    Unk_02067710 *a0 = (a0_va != 0u) ? DS_PTR(Unk_02067710, a0_va) : NULL;
    s32 *a1 = (a1_va != 0u) ? DS_PTR(s32, a1_va) : NULL;
    u8 *a3 = (a3_va != 0u) ? DS_PTR(u8, a3_va) : NULL;
    u8 *p;
    Elem_02067710 *cur;
    u32 i;
    u8 n;

    a0->f5 = a3[3];
    a0->f4 = a2;
    a0->f6 = a4;
    if (a0->f5 == 0) {
        return;
    }
    func_020676e4((s32) a0, a3[3]);
    p   = a3 + 4 + func_020676e4((s32) a0, a3[3]);
    cur = (Elem_02067710 *) a1[3];
    n   = a0->f5;
    if (cur != 0) {
        cur = (Elem_02067710 *) func_020e4600((s32) cur, n, 8, 0, (s32) func_020677f0, 0);
    }
    a0->f0 = cur;
    a1[3]  = a1[3] + (a0->f5 * 8 + 8);
    i      = 0;
    while (i < a0->f5) {
        a0->f0[i].f4 = p;
        p += a3[i + 4];
        i++;
    }
}
