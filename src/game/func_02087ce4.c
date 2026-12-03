/* Converted from lsw2-cpp (func_02087ce4) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

#define ROW(a) ((u16 *) ((u8 *) *(void **) ((s8 *) (a) + 0xd8) + 0x600))

void func_02087ce4(ds_ptr arg0, s32 arg1, s32 arg2) {
    u32 v;
    u16 *dst;
    s32 idx;
    u8 flag;

    idx  = arg1 + (arg2 << 5);
    flag = *(u8 *) (*(void **) (DS_ADDR(data_0210930c) + 0x68) + 0x47a);
    dst  = (u16 *) (*(u8 **) (arg0 + 0xd8) + idx * 2);
    v    = func_0208c72c(DS_ADDR(data_02104dc4), flag, idx);
    if (*(u8 *) (arg0 + 0xcf) != (u8) v) {
        *(u8 *) (arg0 + 0xcf) = (u8) v;
        if (v > 9) {
            dst[0]    = ROW(arg0)[1];
            dst[0x20] = ROW(arg0)[0x21];
            dst[1]    = ROW(arg0)[0];
            dst[0x21] = ROW(arg0)[0x20];
        } else {
            dst[1]    = ROW(arg0)[v];
            dst[0x21] = ROW(arg0)[v + 0x20];
        }
    }
    if (*(u8 *) (arg0 + 0xcb) != 0) {
        return;
    }
    *(u8 *) (arg0 + 0xcb) = 1;
    dst[2]                       = ROW(arg0)[10];
    dst[0x22]                    = ROW(arg0)[0x2A];
    dst[3]                       = ROW(arg0)[1];
    dst[0x23]                    = ROW(arg0)[0x21];
    dst[4]                       = ROW(arg0)[0];
    dst[0x24]                    = ROW(arg0)[0x20];
}
