/* Converted from lsw2-cpp (func_0207ee68) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_0207ee68(ds_ptr arg0) {
    s32 v;
    s32 level;

    v     = DS_FIELD_R(s32, arg0, 0x30);
    level = 0;
    if (v / 10000000 > 0) {
        level = 9;
    } else if (v / 1000000 > 0) {
        level = 8;
    } else if (v / 100000 > 0) {
        level = 7;
    } else if (v / 10000 > 0) {
        level = 6;
    } else if (v / 1000 > 0) {
        level = 5;
    } else if (v / 100 > 0) {
        level = 4;
    } else if (v / 10 > 0) {
        level = 3;
    } else if (v > 0) {
        level = 2;
    }

    func_0201c1e4(DS_FIELD_R(ds_ptr, DS_FIELD_R(ds_ptr, arg0, 0x14), 0x20), 0x6b - level * 4, 0x58);
    func_0201c1e4(DS_FIELD_R(ds_ptr, DS_FIELD_R(ds_ptr, arg0, 0x14), 0x24), 0x89 + level * 4, 0x58);
}
