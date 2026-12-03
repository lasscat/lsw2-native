/* Converted from lsw2-cpp (func_0207f2b0) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_0207f2b0(ds_ptr arg0) {
    func_02086ea0(DS_ADDR(data_02104d90), func_02093fd0(DS_FIELD_R(s32, arg0, 4)));
    if (func_02093fd0(DS_FIELD_R(s32, arg0, 4)) == 0) {
        func_02086e1c(DS_ADDR(data_02104d90), 1);
        func_02086e1c(DS_ADDR(data_02104d90), 5);
        func_02086e1c(DS_ADDR(data_02104d90), 0xA);
        return;
    }
    if ((func_02093fd0(DS_FIELD_R(s32, arg0, 4)) == 4) || (func_02093fd0(DS_FIELD_R(s32, arg0, 4)) == 9) ||
        (func_02093fd0(DS_FIELD_R(s32, arg0, 4)) == 0xE)) {
        if (func_02086e4c(DS_ADDR(data_02104d90), func_02093fd0(DS_FIELD_R(s32, arg0, 4))) != 1) {
            return;
        }
        if (func_02086e4c(DS_ADDR(data_02104d90), func_02093fd0(DS_FIELD_R(s32, arg0, 4))) != 1) {
            return;
        }
        if (func_02086e4c(DS_ADDR(data_02104d90), func_02093fd0(DS_FIELD_R(s32, arg0, 4))) != 1) {
            return;
        }
        func_02086e1c(DS_ADDR(data_02104d90), 0xF);
        return;
    }
    if (func_02093fd0(DS_FIELD_R(s32, arg0, 4)) == 0xF) {
        return;
    }
    func_02086e1c(DS_ADDR(data_02104d90), func_02093fd0(DS_FIELD_R(s32, arg0, 4)) + 1);
}
