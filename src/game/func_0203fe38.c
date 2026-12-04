/* Converted from lsw2-cpp (func_0203fe38) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_0203fe38(ds_ptr obj_va, ds_ptr p_va, ds_ptr q) {
    ds_ptr sp_mark;
    ds_ptr buf_va;
    s32 *buf;
    s32 *q2;
    ds_ptr tab_va;
    s32 arg4;

    DS_FIELD_W(s32, obj_va, 0x0u, 0);
    DS_FIELD_W(s32, obj_va, 0x4u, 0);
    DS_FIELD_W(s32, obj_va, 0x8u, 0);
    DS_FIELD_W(s32, obj_va, 0xCu, 0);
    DS_FIELD_W(s32, obj_va, 0x10u, 0x2000);
    DS_FIELD_W(s32, obj_va, 0x14u, 0);
    DS_FIELD_W(s32, obj_va, 0x18u, 0);

    if (p_va == 0u) {
        return;
    }

    sp_mark = ds_stack_mark();
    buf_va  = ds_stack_alloc(24u);
    buf     = DS_PTR(s32, buf_va);
    q2      = buf;
    do {
        *q2++ = 0;
    } while (q2 < buf + 6);

    func_02017e8c(p_va, buf_va);
    tab_va = DS_FIELD_R(ds_ptr, DS_ADDR(data_0210930c), 0x68u);
    arg4   = DS_FIELD_R(s32, tab_va, 0x384u);
    func_01ffa338(p_va, DS_FIELD_R(ds_ptr, p_va, 0x20u), buf_va, q, arg4, obj_va);
    ds_stack_restore(sp_mark);
}
