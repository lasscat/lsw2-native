/* Converted from lsw2-cpp (func_0208fd4c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_0208fd4c(ds_ptr arg0) {
    u32 var_r5;
    s32 var_r6;
    ds_ptr var_r7;
    s32 temp_r8;
    u32 var_r9;
    u16 temp_r0_3;
    u16 temp_r0_5;
    ds_ptr temp_r0_2;
    ds_ptr temp_r0_4;
    ds_ptr var_r5_2;

    temp_r8 = (s32) func_02093ffc(DS_FIELD_R(u8, arg0, 0x479));
    var_r6  = func_02094024(DS_FIELD_R(u8, arg0, 0x479));
    var_r9  = (u32) func_02093fbc(DS_FIELD_R(u8, arg0, 0x479));
    DS_FIELD_W(u32, arg0, 0x3C8, var_r9);
    var_r5 = 0u;
    if (var_r9 != 0u) {
        var_r7 = arg0;
        do {
            func_0208f14c(var_r7, (ds_ptr) func_02093fe4(DS_FIELD_R(u8, arg0, 0x479), (s32) var_r5), temp_r8, var_r6, var_r9);
            var_r9 = DS_FIELD_R(u32, arg0, 0x3C8);
            var_r5 += 1u;
            var_r6 += 8;
            var_r7 += 0x24u;
        } while (var_r5 < var_r9);
    }
    if (func_02093f44(DS_FIELD_R(u8, arg0, 0x479)) != 0xFFFFu) {
        temp_r0_2 = func_0205e80c(0x14u, 0u, 4);
        if (temp_r0_2 != 0u) {
            temp_r0_3 = func_02093f44(DS_FIELD_R(u8, arg0, 0x479));
            DS_FIELD_W(s32, temp_r0_2, 8, 0);
            DS_FIELD_W(s32, temp_r0_2, 0xC, 0);
            DS_FIELD_W(s32, temp_r0_2, 0x10, 0);
            func_0204c88c(temp_r0_2, temp_r0_3);
        }
        DS_FIELD_W(ds_ptr, arg0, 0x388, temp_r0_2);
    }
    if (func_02093f30(DS_FIELD_R(u8, arg0, 0x479)) != 0xFFFFu) {
        temp_r0_4 = func_0205e80c(0x14u, 0u, 4);
        if (temp_r0_4 != 0u) {
            temp_r0_5 = func_02093f30(DS_FIELD_R(u8, arg0, 0x479));
            DS_FIELD_W(s32, temp_r0_4, 8, 0);
            DS_FIELD_W(s32, temp_r0_4, 0xC, 0);
            DS_FIELD_W(s32, temp_r0_4, 0x10, 0);
            func_0204c88c(temp_r0_4, temp_r0_5);
        }
        DS_FIELD_W(ds_ptr, arg0, 0x384, temp_r0_4);
    }
    if (func_02093f58(DS_FIELD_R(u8, arg0, 0x479)) == 0xFFFFu) {
        return;
    }
    var_r5_2 = func_0205e80c(0xC1Cu, 0u, 4);
    if (var_r5_2 != 0u) {
        var_r5_2 = func_02066d30(var_r5_2, (s32) func_0205ab1c(func_02093f58(DS_FIELD_R(u8, arg0, 0x479))), (s16) DS_FIELD_R(u8, arg0, 0x47B));
    }
    DS_FIELD_W(ds_ptr, arg0, 0x38C, var_r5_2);
}
