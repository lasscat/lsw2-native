/* Converted from lsw2-cpp (func_0207dee4) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

s32 func_0207dee4(ds_ptr arg0) {
    if (DS_GLOBAL(s32, data_027e02a8) & 0x40) {
        return 0;
    }
    if (func_02086204(DS_ADDR(data_02104d90), 0xA) == 0) {
        if (func_02086f20(DS_ADDR(data_02104d90), DS_FIELD_R(s32, arg0, 0)) != 0) {
            return 0;
        }
        DS_FIELD_W(s32, arg0, 0x2C, func_02065be8(DS_FIELD_R(s32, arg0, 8), DS_FIELD_R(s32, arg0, 0x2C), 0x80, 0x45, func_02066708(0x12A), 1));
        DS_FIELD_W(s8, arg0, 0x27, 8);
        return 1;
    }
    return 0;
}
