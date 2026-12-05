/* Converted from lsw2-cpp (func_020709d4) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_020709d4(ds_ptr self) {
    s32 temp_r0;
    s32 temp_r2;
    s32 temp_r3;
    s32 var_ip;
    (void)self;

    if (DS_ICALL(DS_FIELD_R(ds_ptr, DS_FIELD_R(ds_ptr, DS_GLOBAL(ds_ptr, data_0210b348), 0), 0x5C), s32 (*)(ds_ptr), DS_GLOBAL(ds_ptr, data_0210b348)) == 0) {
        return;
    }
    temp_r0 = DS_ICALL(DS_FIELD_R(ds_ptr, DS_FIELD_R(ds_ptr, DS_GLOBAL(ds_ptr, data_0210b348), 0), 0x58), s32 (*)(ds_ptr), DS_GLOBAL(ds_ptr, data_0210b348));
    var_ip  = 0;
    do {
        temp_r3 = (var_ip * 0xC4) + temp_r0;
        temp_r2 = DS_FIELD_R(s32, temp_r3, 0xC0);
        var_ip += 1;
        if (temp_r2 != 0) {
            DS_FIELD_W(s32, temp_r3, 0xC0, (s32) (temp_r2 - 1));
        }
    } while (var_ip < 0x10);
}
