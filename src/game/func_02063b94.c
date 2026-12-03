/* Converted from lsw2-cpp (func_02063b94) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_02063b94(ds_ptr arg0) {
    s32 sp[3];
    void *temp_r2;
    void *var_r5;

    temp_r2 = *((s32 *) (DS_ADDR(data_02109358) + (DS_FIELD_R(u8, DS_ADDR(data_021027f8), 0x2A) * 4)));
    if (temp_r2 == NULL) {
        return;
    }
    sp[0]                                = DS_FIELD_R(s32, temp_r2, 0xB0);
    sp[1]                                = DS_FIELD_R(s32, temp_r2, 0xB4);
    sp[2]                                = DS_FIELD_R(s32, temp_r2, 0xB8);
    DS_FIELD_W(u8, arg0, 0x60, (u8) (DS_FIELD_R(u8, arg0, 0x60) + 1));
    var_r5                               = DS_FIELD_R(ds_ptr, arg0, 4);
    if (var_r5 == NULL) {
        return;
    }
    do {
        func_02063df8(DS_FIELD_R(s32, var_r5, 0), sp);
        var_r5 = DS_FIELD_R(ds_ptr, var_r5, 4);
    } while (var_r5 != NULL);
}
