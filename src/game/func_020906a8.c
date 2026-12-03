/* Converted from lsw2-cpp (func_020906a8) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_020906a8(ds_ptr arg0, ds_ptr arg1, s32 arg2, s32 arg3) {
    void *t;
    s32 *o;
    s16 *s;
    s32 a, b, c;

    o    = arg0;
    t    = func_02067b0c(DS_FIELD_R(s32, DS_FIELD_R(ds_ptr, DS_FIELD_R(ds_ptr, arg1, 0x38C), 4), 0x34) + (arg2 * 8), arg3);
    s    = t;
    c    = (s32) s[2] << 0xC;
    b    = (s32) s[1] << 0xC;
    a    = (s32) s[0] << 0xC;
    o[0] = a;
    o[1] = b;
    o[2] = c;
}
