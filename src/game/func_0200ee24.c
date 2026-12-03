/* Converted from lsw2-cpp (func_0200ee24) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_0200ee24(ds_ptr arg0) {
    void *var_r1;
    void *var_r1_2;
    void *var_r2;
    void *var_r2_2;

    var_r2 = DS_FIELD_R(ds_ptr, arg0, 0x820);
    var_r1 = var_r2;
    if (var_r2 != NULL) {
        var_r1 = var_r2 - 4;
    }
    if (var_r1 != NULL) {
        if (var_r2 != NULL) {
            var_r2 -= 4;
        }
        DS_FIELD_W(s32, var_r2, 8, (s32) (DS_FIELD_R(s32, var_r2, 8) | 2));
    }
    var_r2_2 = DS_FIELD_R(ds_ptr, arg0, 0x828);
    var_r1_2 = var_r2_2;
    if (var_r2_2 != NULL) {
        var_r1_2 = var_r2_2 - 4;
    }
    if (var_r1_2 != NULL) {
        if (var_r2_2 != NULL) {
            var_r2_2 -= 4;
        }
        DS_FIELD_W(s32, var_r2_2, 8, (s32) (DS_FIELD_R(s32, var_r2_2, 8) | 2));
    }
    DS_FIELD_W(s32, arg0, 0x830, 0);
}
