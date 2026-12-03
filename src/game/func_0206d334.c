/* Converted from lsw2-cpp (func_0206d334) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_0206d334(ds_ptr arg0) {
    u8 *p;

    if (DS_ADDR(data_02106d90)[0xbb5] != 0) {
        p = DS_ADDR(data_02107942)[0];
        if (func_02093fd0(p[0]) != func_02093fd0(0xe)) {
            func_0205ecc4(DS_ADDR(data_02102900), 0xf, 0, 0, 0, 0);
            func_0205ecc4(DS_ADDR(data_02102900), 0x1c, 1, func_02093fd0(p[0]), p[0], DS_ADDR(data_02106d90)[0xbb3]);
            return;
        } else {
            func_0205ecc4(DS_ADDR(data_02102900), 4, 0, 4, p[0], DS_ADDR(data_02106d90)[0xbb3]);
        }
    } else {
        p = DS_ADDR(data_02107942)[0];
        if (func_02093fd0(p[0]) != func_02093fd0(0xe)) {
            func_0205ecc4(DS_ADDR(data_02102900), 4, 0, 0x12, p[0], DS_FIELD_R(s32, arg0, 8));
        } else {
            func_0205ecc4(DS_ADDR(data_02102900), 4, 0, 4, p[0], DS_ADDR(data_02106d90)[0xbb3]);
        }
    }
    func_0205ecc4(DS_ADDR(data_02102900), 0x30, 1, 0, 0, 0);
}
