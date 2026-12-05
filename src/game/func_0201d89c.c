/* Converted from lsw2-cpp (func_0201d89c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_0201d89c(ds_ptr arg0, u16 arg1) {
    ds_ptr base;
    ds_ptr tbl;
    ds_ptr vals;
    ds_ptr mark;
    u16 v;
    s32 r;

    base = arg0 + 0xd8;
    if (DS_FIELD_R(u8, arg0, 0x1c0) == arg1) {
        return;
    }

    mark = ds_stack_mark();
    tbl = ds_stack_alloc(8);  /* 4 u16, ARM sp+0x8 */
    vals = ds_stack_alloc(10); /* 5 u16, ARM sp+0x10 */

    DS_FIELD_W(u16, tbl, 0, DS_FIELD_R(u16, DS_ADDR(data_020ece7c), 0));
    DS_FIELD_W(u16, tbl, 2, DS_FIELD_R(u16, DS_ADDR(data_020ece7c), 2));
    DS_FIELD_W(u16, tbl, 4, DS_FIELD_R(u16, DS_ADDR(data_020ece7c), 4));
    DS_FIELD_W(u16, tbl, 6, DS_FIELD_R(u16, DS_ADDR(data_020ece7c), 6));
    DS_FIELD_W(u8, arg0, 0x1c0, arg1);

    func_0201c778(vals);
    v = DS_FIELD_R(u16, tbl, (u32)arg1 << 1);
    func_0201c858(vals, 0, v);
    r = func_020ab574(base, vals, 0);
    func_0201c7e8(vals, (ds_ptr)r);
    if (func_0201c814(vals) != 0) {
        ds_stack_restore(mark);
        return;
    }

    func_020ab770(base, 0, func_0205ab58(0x93f), 0x1000, 0);
    func_020ab828(base, 0, func_0205ab44(v), 4, 0, 0);
    ds_stack_restore(mark);
}
