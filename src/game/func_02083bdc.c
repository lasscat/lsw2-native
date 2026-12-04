/* Converted from lsw2-cpp (func_02083bdc) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

s32 func_02083bdc(ds_ptr a0, s32 a1, s32 a2) {
    ds_ptr table;
    ds_ptr p;
    u8 b;
    if (a2 == 0) {
        return 0;
    }
    table = DS_FIELD_R(ds_ptr, a0, 0x54);
    p = DS_FIELD_R(ds_ptr, table, ((u32)a1) << 2);
    b = DS_FIELD_R(u8, ((u32)p) + ((u32)a2), -1);
    if (b != 0xff) {
        return DS_FIELD_R(u32, a0, ((u32)b) << 2);
    }
    return 0;
}
