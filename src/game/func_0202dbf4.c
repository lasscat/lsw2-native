/* Converted from lsw2-cpp (func_0202dbf4) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    u16 v;} S16;

s32 func_0202dbf4(s32 arg0, s32 arg1, s32 arg2) {
    S16 sp8;
    s32 temp_r0;
    s32 var_r4;
    temp_r0 = func_0205e80c(0x1C, 1, 4);
    var_r4  = temp_r0;
    if (var_r4 != 0) {
        sp8.v  = 0x38E;
        var_r4 = func_02032a30(temp_r0, arg0, arg2, 0xF5, sp8, 0);
    }
    func_0202c118(arg0 + 0x5E0, var_r4, arg1, 1);
    return var_r4;
}
