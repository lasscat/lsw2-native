/* Converted from lsw2-cpp (func_02069a8c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_02069a8c(s32 arg0, s32 arg1) {
    s32 r5;
    s32 i;
    s32 v;
    u8 *b;
    s32 r9;
    if (arg1 != 0) {
        v = (DS_FIELD_R(u8, arg0, 0x28) == 1) ? 0x2C : 0x28;
        func_0206574c(DS_FIELD_R(s32, arg0, 0x18), 6, -2);
        func_02065be8(DS_FIELD_R(s32, arg0, 0x18), 1, 0x80, 0x14, game_text_decode_string(v), 1);
    }
    r5 = 0x32;
    func_02065600(DS_FIELD_R(s32, arg0, 0x18), 3);
    b  = DS_PTR(u8, DS_ADDR(data_02104364));
    i  = 0;
    r9 = 0x2B;
    while (i < 3) {
        u32 *w = DS_PTR(u32, DS_ADDR(data_02104364));
        func_020661c4(DS_FIELD_R(s32, arg0, 0x18), w[i + 4]);
        func_020661d4(DS_FIELD_R(s32, arg0, 0x18), b[0xB]);
        v = 0x27;
        if (game_save_is_slot_empty(DS_ADDR(data_02104d90), i)) {
            func_0206574c(DS_FIELD_R(s32, arg0, 0x18), 0xC, -2);
            v = 0x2B;
        } else {
            func_0206574c(DS_FIELD_R(s32, arg0, 0x18), 6, -1);
        }
        r5 = func_02065a78(DS_FIELD_R(s32, arg0, 0x18), r5, r9, 0x68, 0x46, game_text_decode_string(v), 1);
        b++;
        r9 += 0x56;
        i++;
    }
    func_02065600(DS_FIELD_R(s32, arg0, 0x18), 4);
    func_0206574c(DS_FIELD_R(s32, arg0, 0x18), 6, 0);
    func_02069be8(arg0, DS_FIELD_R(s32, arg0, 0x1C));
}
