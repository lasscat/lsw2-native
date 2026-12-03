/* Converted from lsw2-cpp (func_0205b0e8) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    u16 a;
    s32 c;} S;

ds_ptr func_0205b0e8(s32 arg0, ds_ptr arg1) {
    u8 sp5;
    u8 sp4;
    void *sp10;
    S s;
    s32 temp_r1;

    temp_r1 = func_0205b174(arg0, arg1, &sp10, &sp5, &sp4);
    if ((sp10 == NULL) || ((u32) DS_FIELD_R(u16, sp10, 0xC) < (u32) *arg1)) {
        s.a = *arg1;
        s.c = DS_GLOBAL(s32, data_020fe55c);
        return func_0205b4e8(arg0, temp_r1, sp5, sp4, &s.a) + 0xC;
    }
    return sp10 + 0xC;
}
