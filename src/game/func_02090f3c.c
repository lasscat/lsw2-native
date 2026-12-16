/* Converted from lsw2-cpp (func_02090f3c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_02090f3c(ds_ptr arg0, s32 arg1, s32 arg2) {
    s32 temp_r0;
    ds_ptr var_r0;

    var_r0 = func_0205e80c(0x4A8, 3, 4);
    if (var_r0 != 0u) {
        var_r0 = func_0208f760(var_r0, (u8) arg1, (u8) arg2);
    }
    DS_FIELD_W(ds_ptr, arg0, 0x68, var_r0);
    func_020910bc(arg0);
    func_02083978(arg0 + 0x5C4u);
    func_02066fa0(DS_FIELD_R(s32, DS_FIELD_R(ds_ptr, arg0, 0x68), 0x38C));
    func_0209320c(arg0);
    func_02066fc8(DS_FIELD_R(s32, DS_FIELD_R(ds_ptr, arg0, 0x68), 0x38C));
    func_020903c4(DS_FIELD_R(ds_ptr, arg0, 0x68));
    func_0208fd24(DS_FIELD_R(ds_ptr, arg0, 0x68));
    func_0209468c(arg0 + 0xA4u, 1);
    temp_r0 = (s32) func_02094010((s32) game_world_get_level_id(arg0));
    if (temp_r0 != 0xFFFF) {
        func_02061194(DS_ADDR(data_027e03a0), temp_r0, arg0 + 0x6Cu);
    }
    DS_FIELD_W(s8, arg0, 0x925, 0);
    DS_FIELD_W(s8, arg0, 0x92C, 0);
    DS_FIELD_W(s8, arg0, 0x92D, 0);
}
