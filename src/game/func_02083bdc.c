/* Converted from lsw2-cpp (func_02083bdc) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

s32 func_02083bdc(ds_ptr a0, s32 a1, s32 a2) {
    u8 **table;
    u8 *p;
    u8 b;
    if (a2 == 0) {
        return 0;
    }
    table = DS_FIELD_R(ds_ptr, a0, 0x54);
    p     = table[a1] + a2;
    b     = *(p - 1);
    if (b != 0xff) {
        return a0[b];
    }
    return 0;
}
