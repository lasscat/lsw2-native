/* Converted from lsw2-cpp (func_02090f3c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_02090f3c(ds_ptr arg0, s32 arg1, s32 arg2) {
    s32 temp_r0;
    void *var_r0;

    var_r0 = func_0205e80c(0x4A8, 3, 4);
    if (var_r0 != NULL) {
        var_r0 = func_0208f760(var_r0, arg1, arg2);
    }
    DS_FIELD_W(ds_ptr, arg0, 0x68, var_r0);
    func_020910bc(arg0);
    func_02083978(arg0 + 0x5C4);
    func_02066fa0(DS_FIELD_R(s32, DS_FIELD_R(ds_ptr, arg0, 0x68), 0x38C));
    func_0209320c(arg0);
    func_02066fc8(DS_FIELD_R(s32, DS_FIELD_R(ds_ptr, arg0, 0x68), 0x38C));
    func_020903c4(DS_FIELD_R(ds_ptr, arg0, 0x68));
    func_0208fd24(DS_FIELD_R(ds_ptr, arg0, 0x68));
    func_0209468c(arg0 + 0xA4, 1);
    func_020917b4(arg0);
    temp_r0 = func_02094010();
    if (temp_r0 != 0xFFFF) {
        func_02061194(DS_ADDR(data_027e03a0), temp_r0, arg0 + 0x6C);
    }
    DS_FIELD_W(s8, arg0, 0x925, 0);
    DS_FIELD_W(s8, arg0, 0x92C, 0);
    DS_FIELD_W(s8, arg0, 0x92D, 0);
}
