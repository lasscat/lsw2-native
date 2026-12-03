/* Converted from lsw2-cpp (func_0201adc4) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    s32 v;} S32;

void func_0201adc4(ds_ptr arg0, s32 arg1, s32 arg2, s32 arg3, u32 arg4, u8 arg5, ...) {
    s32 var_r2;
    u32 *f0;

    f0 = DS_FIELD_R(u32, arg0, 0);
    if (DS_GLOBAL(s32, data_027e02a8) & 0x200) {
        var_r2 = 0;
    } else if (DS_FIELD_R(s32, f0, 8) & 0x80000000) {
        var_r2 = 0;
    } else {
        var_r2 = 1;
    }
    func_02060cd0(DS_FIELD_R(u32, arg0, 0), arg1, var_r2);
    clearDataAndInstructionCache(DS_FIELD_R(u32, arg0, 0), arg2);
    DS_FIELD_W(s32, DS_FIELD_R(u32, arg0, 0), 0x4c, arg3.v);
    DS_FIELD_W(s32, DS_FIELD_R(u32, arg0, 0), 0x50, arg4);
    func_0201b254(DS_FIELD_R(u32, arg0, 0), arg5);
}
