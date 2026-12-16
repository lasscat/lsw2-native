/* Converted from lsw2-cpp (func_0207e050) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

s32 func_0207e050(ds_ptr arg0) {
    if (((s32) DS_FIELD_R(s32, DS_ADDR(data_02104d50), 0x10) > 0) || (DS_GLOBAL(s32, data_027e02a8) & 0x40)) {
        func_0205365c(DS_FIELD_R(s32, arg0, 0x10), 0);
        func_0206574c(DS_FIELD_R(s32, arg0, 0xC), 9, -2);
        func_02065be8(DS_FIELD_R(s32, arg0, 0xC), 0x8C, 0x80, 0x38, game_text_decode_string(0x153), 1);
        if (DS_FIELD_R(s32, DS_ADDR(data_02104d50), 0x10) == 0) {
            func_0207e8ac(arg0, 0);
        }
        DS_FIELD_W(s8, arg0, 0x27, 0xB);
        return 1;
    }
    return 0;
}
