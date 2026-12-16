/* Converted from lsw2-cpp (func_0207df90) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

s32 func_0207df90(ds_ptr arg0) {
    s32 i;
    s32 v;

    func_0205365c(DS_FIELD_R(s32, arg0, 0x10), 0);
    if (DS_FIELD_R(s32, arg0, 0) != 0) {
        goto fail;
    }
    if (func_02086f20(DS_ADDR(data_02104d90), DS_FIELD_R(s32, arg0, 0)) != 0) {
        return 0;
    }
    DS_FIELD_W(s32, arg0, 0x2c, 0x8c);
    func_0206574c(DS_FIELD_R(s32, arg0, 8), 6, -1);
    i = 0;
    v = 0x45;
    for (; i < 2; i++) {
        ds_ptr tmp = game_text_decode_string(i + 0x151);
        DS_FIELD_W(s32, arg0, 0x2c, func_02065be8(DS_FIELD_R(s32, arg0, 8), DS_FIELD_R(s32, arg0, 0x2c), 0x80, v, tmp, 1));
        v += 0x21;
    }
    DS_FIELD_W(u8, arg0, 0x27, 0xa);
    return 1;
fail:
    return 0;
}
