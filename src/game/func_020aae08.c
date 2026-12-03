/* Converted from lsw2-cpp (func_020aae08) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

u8 func_020aae08(s32 arg0, s32 arg1) {
    if (DS_GLOBAL(s32, data_027e02a8) & 0x40) {
        return DS_FIELD_R(u8, (arg0 + arg1), 0x208);
    }
    if (arg1 == 0) {
        return DS_FIELD_R(u8, (arg0 + arg1), 0x208);
    }
    return DS_FIELD_R(u8, (arg0 + DS_FIELD_R(u8, DS_ADDR(data_021027f8), 0x2A)), 0x208);
}
