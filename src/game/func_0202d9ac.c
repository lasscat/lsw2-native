/* Converted from lsw2-cpp (func_0202d9ac) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    u16 v;} S16;
typedef struct {
    s32 v;} S32;

s32 func_0202d9ac(s32 arg0, s32 arg1, s32 arg2, ...) {
    s32 temp_r0;
    s32 var_r7;
    S16 sp8;

    temp_r0 = func_0205e80c(0x24, 1, 4);
    var_r7  = temp_r0;
    if (var_r7 != 0) {
        sp8.v  = 0;
        var_r7 = func_02031f24(temp_r0, arg0, arg1, arg2, 0, 1, sp8.v);
    }
    func_0202c1a8(arg0 + 0x5E0, var_r7);
    return var_r7;
}
