/* Converted from lsw2-cpp (func_020bb3f8) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_020bb3f8(s32 arg0, u8 arg1) {
    u8 cur = DS_FIELD_R(u8, DS_ADDR(data_0210dc24), (u32)arg0);

    switch (cur & 0xe0) {
        case 0x00: {
            ds_ptr saved = DS_FIELD_R(ds_ptr, DS_ADDR(data_0210daf0), 0);
            DS_FIELD_W(ds_ptr, DS_ADDR(data_0210daf0), 0,
                       DS_FIELD_R(ds_ptr, DS_ADDR(data_0210dafc), (u32)(cur & 0x1f) * 4));
            func_020b7f90(arg0 & 0xff, 0);
            DS_FIELD_W(ds_ptr, DS_ADDR(data_0210daf0), 0, saved);
        } break;
        case 0x20:
            func_020bb6b0(func_020bb36c(cur & 0x1f), 0);
            break;
        case 0xe0:
            break;
    }

    DS_FIELD_W(u8, DS_ADDR(data_0210dc24), (u32)arg0, arg1);
    DS_FIELD_W(u8, DS_ADDR(data_0210dc34), (u32)arg0, 0xff);
}
