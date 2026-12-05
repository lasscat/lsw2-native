/* Converted from lsw2-cpp (func_0201c92c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_0201c92c(ds_ptr arg0, s32 arg1, s32 arg2, s32 arg3) {
    ds_ptr var_r5;
    s32 var_r6;

    if (!(DS_FIELD_R(u16, arg0, 0) & (1 << arg2))) {
        return;
    }
    var_r5 = func_0205ab58(DS_FIELD_R(u16, arg0, ((u32)arg2 << 1) + 2));
    var_r6 = func_020ab704(arg1, arg2);
    if (DS_FIELD_R(s32, var_r5, 0) == 0x41475454) {
        var_r6 = DS_FIELD_R(s32, var_r5, 4);
        var_r5 += 8;
    }
    func_020ab770(arg1, arg2, (s32)(var_r5 + (u32)var_r6), func_020ab65c(arg1, arg2), arg3);
    func_020ab828(arg1, arg2, (s32)var_r5, var_r6, 0, arg3);
    DS_FIELD_W(u16, arg0, 0, DS_FIELD_R(u16, arg0, 0) & ~(1 << arg2));
}
