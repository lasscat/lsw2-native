/* Converted from lsw2-cpp (func_02030540) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_02030540(ds_ptr arg0, u32 arg1, u16 arg2) {
    s32 lim;
    s32 res;
    ds_ptr mark;
    ds_ptr t_va;
    s32 *t;
    u16 h;

    DS_FIELD_R(s32, DS_FIELD_R(s32, arg0, 4), 8) &= ~0x200;
    lim = (s32) ((((s64) DS_FIELD_R(s32, arg0, 0x14)
                   * (s64) DS_FIELD_R(s32, DS_ADDR(data_02101b70), 0)) + 0x800) >> 12);

    mark = ds_stack_mark();
    t_va = ds_stack_alloc(sizeof(s32));
    t    = DS_PTR(s32, t_va);
    if (arg1 != 0u) {
        s32 v;
        func_02007f24(t_va, 0.1);
        v = DS_FIELD_R(s32, arg0, 0x10) + *t;
        DS_FIELD_W(s32, arg0, 0x10, v);
        if (v > lim) {
            DS_FIELD_W(s32, arg0, 0x10, lim);
        }
    } else {
        s32 v;
        func_02007f24(t_va, 0.1);
        v = DS_FIELD_R(s32, arg0, 0x10) - *t;
        DS_FIELD_W(s32, arg0, 0x10, v);
        if (v < 0) {
            DS_FIELD_W(s32, arg0, 0x10, 0);
        }
    }

    h = 0x71c;
    if (DS_FIELD_R(u8, arg0, 0x1d) != 0) {
        res = func_02031214(arg0, arg2, h);
    } else {
        res = func_02018210(DS_FIELD_R(ds_ptr, arg0, 4), arg2, h);
    }
    func_0203095c(arg0, arg1, res);
    ds_stack_restore(mark);
}
