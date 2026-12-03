/* Converted from lsw2-cpp (func_0201d89c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_0201d89c(ds_ptr arg0, u16 arg1) {
    u16 tbl[4];
    u16 vals[5];
    u16 v;
    s32 r;
    void *base;

    base = (void *) (arg0 + 0xd8);
    if (DS_FIELD_R(u8, arg0, 0x1c0) == arg1) {
        return;
    }
    tbl[0]                       = DS_ADDR(data_020ece7c)[0];
    tbl[1]                       = DS_ADDR(data_020ece7c)[1];
    tbl[2]                       = DS_ADDR(data_020ece7c)[2];
    tbl[3]                       = DS_ADDR(data_020ece7c)[3];
    DS_FIELD_W(u8, arg0, 0x1c0, arg1);
    func_0201c778(vals);
    v = tbl[arg1];
    func_0201c858(vals, 0, v);
    r = func_020ab574(base, vals, 0);
    func_0201c7e8(vals, (u16 *) r);
    if (func_0201c814(vals) != 0) {
        return;
    }
    func_020ab770(base, 0, func_0205ab58(0x93f), 0x1000, 0);
    func_020ab828(base, 0, func_0205ab44(v), 4, 0, 0);
}
