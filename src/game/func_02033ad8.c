/* Converted from lsw2-cpp (func_02033ad8) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

ds_ptr func_02033ad8(ds_ptr p, ds_ptr arg) {
    *(u32 *) (p + 0x0)                               = DS_ADDR(data_020fdbc4);
    *(u32 *) (p + 0x4)                               = (u32) arg;
    *(u8 *) (p + 0xc)                                = 0;
    *(u8 *) (p + 0xd)                                = 0;
    *(u32 *) (p + 0x0)                               = DS_ADDR(data_020fdec8);
    *(u32 *) (p + 0x10)                              = 0;
    *(u32 *) (p + 0x14)                              = 0;
    *(u32 *) (p + 0x18)                              = 0;
    *(s8 *) (p + 0x1c)                               = -1;
    *(u8 *) (p + 0x1d)                               = 0;
    *(u32 *) (*(u32 *) (DS_ADDR(data_02106d90) + 0xad0) + 8) = *(u32 *) (p + 4);
    return p;
}
