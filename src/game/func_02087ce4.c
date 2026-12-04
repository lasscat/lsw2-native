/* Converted from lsw2-cpp (func_02087ce4) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

#define ROW_VA(a) (DS_FIELD_R(ds_ptr, (a), 0xd8) + 0x600u)

void func_02087ce4(ds_ptr arg0, s32 arg1, s32 arg2) {
    u32 v;
    ds_ptr dst;
    u32 idx;
    u8 flag;

    idx  = (u32) arg1 + ((u32) arg2 << 5);
    flag = DS_FIELD_R(u8, DS_FIELD_R(ds_ptr, DS_ADDR(data_0210930c), 0x68), 0x47a);
    dst  = DS_FIELD_R(ds_ptr, arg0, 0xd8) + (idx << 1);
    v    = (u32) func_0208c72c(DS_ADDR(data_02104dc4), (u32) flag);
    if (DS_FIELD_R(u8, arg0, 0xcf) != (u8) v) {
        DS_FIELD_W(u8, arg0, 0xcf, (u8) v);
        if (v > 9u) {
            DS_FIELD_W(u16, dst, 0x00, DS_FIELD_R(u16, ROW_VA(arg0), 0x02));
            DS_FIELD_W(u16, dst, 0x40, DS_FIELD_R(u16, ROW_VA(arg0), 0x42));
            DS_FIELD_W(u16, dst, 0x02, DS_FIELD_R(u16, ROW_VA(arg0), 0x00));
            DS_FIELD_W(u16, dst, 0x42, DS_FIELD_R(u16, ROW_VA(arg0), 0x40));
        } else {
            DS_FIELD_W(u16, dst, 0x02, DS_FIELD_R(u16, ROW_VA(arg0) + (v << 1), 0x00));
            DS_FIELD_W(u16, dst, 0x42, DS_FIELD_R(u16, ROW_VA(arg0) + (v << 1), 0x40));
        }
    }
    if (DS_FIELD_R(u8, arg0, 0xcb) != 0u) {
        return;
    }
    DS_FIELD_W(u8, arg0, 0xcb, 1u);
    DS_FIELD_W(u16, dst, 0x04, DS_FIELD_R(u16, ROW_VA(arg0), 0x14));
    DS_FIELD_W(u16, dst, 0x44, DS_FIELD_R(u16, ROW_VA(arg0), 0x54));
    DS_FIELD_W(u16, dst, 0x06, DS_FIELD_R(u16, ROW_VA(arg0), 0x02));
    DS_FIELD_W(u16, dst, 0x46, DS_FIELD_R(u16, ROW_VA(arg0), 0x42));
    DS_FIELD_W(u16, dst, 0x08, DS_FIELD_R(u16, ROW_VA(arg0), 0x00));
    DS_FIELD_W(u16, dst, 0x48, DS_FIELD_R(u16, ROW_VA(arg0), 0x40));
}
