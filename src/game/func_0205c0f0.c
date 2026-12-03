/* Converted from lsw2-cpp (func_0205c0f0) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef void (*Fn)(s32 *, s32);
s32 func_0205c0f0(ds_ptr arg0, s32 arg1, s32 arg2) {
    s32 *ptr;
    s32 i;
    s32 j;

    DS_FIELD_W(u16, arg0, 4, (u16) arg2);
    DS_FIELD_W(s32, arg0, 0, func_0205c280(arg0, arg2, DS_FIELD_R(u8, arg0, 8)));
    for (i = 0; i < arg2; i++) {
        ptr = func_01ffa478(arg0, i);
        if (DS_FIELD_R(u8, arg0, 8) == 4) {
            DS_FIELD_W(u8, ptr, 0x24, 1);
        } else if (DS_FIELD_R(u8, arg0, 8) == 0) {
            DS_FIELD_W(u8, ptr, 0x24, 0);
        }
        DS_FIELD_W(s32, ptr, 0, func_01ffa41c(arg1));
        DS_FIELD_W(s32, ptr, 4, func_01ffa41c(arg1));
        DS_FIELD_W(s32, ptr, 8, func_01ffa41c(arg1));
        ((Fn) DS_ADDR(data_020fe598)[DS_FIELD_R(u8, arg0, 8)])(ptr, arg1);
        DS_FIELD_W(u16, arg0, 6, (u16) (DS_FIELD_R(u16, arg0, 6) + 1));
    }
    if (DS_FIELD_R(u8, func_01ffa478(arg0, 0), 0xF) == 2) {
        for (j = arg2 - 1; j >= 1; j--) {
            s32 *a                                  = func_01ffa478(arg0, j - 1);
            s32 *b                                  = func_01ffa478(arg0, j);
            DS_FIELD_W(s32, b, 0, DS_FIELD_R(s32, b, 0) - DS_FIELD_R(s32, a, 0));
            DS_FIELD_W(s32, b, 4, DS_FIELD_R(s32, b, 4) - DS_FIELD_R(s32, a, 4));
            DS_FIELD_W(s32, b, 8, DS_FIELD_R(s32, b, 8) - DS_FIELD_R(s32, a, 8));
            DS_FIELD_W(s32, func_01ffa478(arg0, j), 4, 0);
        }
        ptr = func_01ffa478(arg0, 0);
        if (ptr != DS_ADDR(data_020ff9b4)) {
            DS_FIELD_W(s32, ptr, 0, DS_FIELD_R(s32, DS_ADDR(data_020ff9b4), 0));
            DS_FIELD_W(s32, ptr, 4, DS_FIELD_R(s32, DS_ADDR(data_020ff9b4), 4));
            DS_FIELD_W(s32, ptr, 8, DS_FIELD_R(s32, DS_ADDR(data_020ff9b4), 8));
        }
    }
    return 1;
}
