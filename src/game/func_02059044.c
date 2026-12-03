/* Converted from lsw2-cpp (func_02059044) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_02059044(s32 arg0, ds_ptr arg1) {
    u8 var_r1;
    void *temp_r0;

    temp_r0 = func_02067080(arg0, DS_FIELD_R(u8, arg1, 0), DS_FIELD_R(u8, arg1, 1));
    if (temp_r0 == NULL) {
        return;
    }
    var_r1 = DS_FIELD_R(u8, arg1, 2);
    if (var_r1 == 0xC) {
        var_r1 = *((u8 *) (DS_ADDR(data_020ee898) + (DS_FIELD_R(u8, temp_r0, 0x6BB) * 4)));
    }
    func_0202c498(temp_r0 + 0x5E0, var_r1);
}
