/* Converted from lsw2-cpp (func_0209cc5c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

ds_ptr func_0209cc5c(ds_ptr arg0) {
    ds_ptr var_r1;
    ds_ptr var_r1_2;
    ds_ptr var_r2;
    ds_ptr var_r2_2;
    ds_ptr var_r3;
    ds_ptr var_r2_3;

    func_02062694(arg0, 0, 0);
    DS_FIELD_W(ds_ptr, arg0, 0, DS_ADDR(data_020ffb04));
    var_r1             = arg0 + 0x24;
    var_r2             = arg0 + 0x34;
    do {
        DS_FIELD_W(s32, var_r1, 0, 0);
        var_r1 += 4;
    } while (var_r1 < var_r2);
    var_r1_2 = arg0 + 0x64;
    do {
        DS_FIELD_W(s32, var_r2, 0, 0);
        DS_FIELD_W(s32, var_r2, 4, 0);
        DS_FIELD_W(s32, var_r2, 8, 0);
        var_r2 += 0xC;
    } while (var_r2 < var_r1_2);
    var_r2_2 = arg0 + 0x74;
    do {
        DS_FIELD_W(s32, var_r1_2, 0, 0x80000000);
        var_r1_2 += 4;
    } while (var_r1_2 < var_r2_2);
    var_r3 = arg0 + 0x84;
    do {
        DS_FIELD_W(s32, var_r2_2, 0, 0x80000000);
        var_r2_2 += 4;
    } while (var_r2_2 < var_r3);
    do {
        DS_FIELD_W(s32, var_r3, 0, 0x80000000);
        var_r3 += 4;
    } while (var_r3 < (arg0 + 0x94));
    var_r2_3 = arg0 + 0x9C;
    do {
        DS_FIELD_W(s32, var_r2_3, 0, 0x80000000);
        var_r2_3 += 4;
    } while (var_r2_3 < (arg0 + 0xAC));
    func_0209cd18(arg0);
    return arg0;
}
