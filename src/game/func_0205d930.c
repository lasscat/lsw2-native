/* Converted from lsw2-cpp (func_0205d930) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_0205d930(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    s32 var_r1;
    s32 var_r5;

    var_r5 = arg2;
    var_r1 = func_0205e2a4(DS_FIELD_R(s32, arg0, 0x14));
    if (var_r1 != 0) {
        var_r1 += 4;
    }
    *DS_PTR(s32, var_r1) = arg1;
    switch (arg3) {                                 /* irregular */
        case 0:
            if (var_r5 != 0) {
                var_r5 += 4;
            }
            func_0205d57c(arg0, var_r1, var_r5);
            break;
        case 1:
            if (var_r1 != 0) {
                var_r1 -= 4;
            }
            func_0205d9a8(arg0, var_r1, var_r5);
            break;
    }
    DS_FIELD_W(u16, arg0, 0xC, (u16) (DS_FIELD_R(u16, arg0, 0xC) + 1));
}
