/* Converted from lsw2-cpp (func_020a6cac) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_020a6cac(ds_ptr self_va, ds_ptr r1, s32 t, ds_vec3 a, ds_vec3 b, ds_ptr list) {
    u32 lo = DS_FIELD_R(u8, self_va, 0x295u);
    u32 hi = DS_FIELD_R(u8, self_va, 0x296u);
    u32 ia;
    u32 ib;
    ds_ptr sp_mark;
    ds_ptr a_va;
    ds_ptr b_va;
    ds_ptr pa_va;
    ds_ptr pb_va;
    ds_ptr p_va;

    if (lo > hi) {
        u32 s   = lo;
        ds_vec3 tmp = a;
        lo = hi;
        hi = s;
        a  = b;
        b  = tmp;
        t  = 0x1000 - t;
    }
    ia = func_020a6efc(self_va, (s32) lo, (s32) hi);
    ib = func_020a6f3c(self_va, (s32) lo, (s32) hi);
    if (ia >= (u32) func_02067b54(list)) {
        return;
    }

    sp_mark = ds_stack_mark();
    a_va    = ds_stack_alloc(12u);
    b_va    = ds_stack_alloc(12u);
    pa_va   = ds_stack_alloc(12u);
    pb_va   = ds_stack_alloc(12u);

    DS_FIELD_W(s32, a_va, 0x0u, a.x);
    DS_FIELD_W(s32, a_va, 0x4u, a.y);
    DS_FIELD_W(s32, a_va, 0x8u, a.z);
    DS_FIELD_W(s32, b_va, 0x0u, b.x);
    DS_FIELD_W(s32, b_va, 0x4u, b.y);
    DS_FIELD_W(s32, b_va, 0x8u, b.z);

    p_va = (ds_ptr) func_02067b48(list, (s32) ia);
    DS_FIELD_W(s32, pa_va, 0x0u, (s32) ((u32) (s32) DS_FIELD_R(s16, p_va, 0x0u) << 12));
    DS_FIELD_W(s32, pa_va, 0x4u, (s32) ((u32) (s32) DS_FIELD_R(s16, p_va, 0x2u) << 12));
    DS_FIELD_W(s32, pa_va, 0x8u, (s32) ((u32) (s32) DS_FIELD_R(s16, p_va, 0x4u) << 12));

    if (func_020a6e98(self_va, (s32) lo, (s32) hi) != 0) {
        p_va = (ds_ptr) func_02067b48(list, (s32) ib);
        DS_FIELD_W(s32, pb_va, 0x0u, (s32) ((u32) (s32) DS_FIELD_R(s16, p_va, 0x0u) << 12));
        DS_FIELD_W(s32, pb_va, 0x4u, (s32) ((u32) (s32) DS_FIELD_R(s16, p_va, 0x2u) << 12));
        DS_FIELD_W(s32, pb_va, 0x8u, (s32) ((u32) (s32) DS_FIELD_R(s16, p_va, 0x4u) << 12));
        func_020a6f80(self_va, r1, t, a_va, b_va, pa_va, pb_va, (s32) lo, (s32) hi, (s32) ia, (s32) ib);
    } else {
        func_020a827c(self_va, r1, t, a_va, b_va, pa_va, (u8) lo, (u8) hi, (u8) ia);
    }
    ds_stack_restore(sp_mark);
}
