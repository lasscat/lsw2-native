/* Converted from lsw2-cpp (func_02070ec4) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    u16 v;} HalfWord;

void func_02070ec4(ds_ptr arg0) {
    func_02087088(DS_ADDR(data_02104d90));
    func_02053ee8(DS_ADDR(data_02101b98), 0, 0);
    func_02053f44(DS_ADDR(data_02101b98), 0x1000);
    func_0206d6cc(arg0 + 0x30);
    func_0206d7fc(arg0 + 0x30, 1);
    func_020534f4(arg0 + 0x28, 1, 0, DS_PTR(HalfWord, DS_ADDR(data_020edf30))->v);
    func_0205365c(arg0 + 0x28, 0);
    func_020867a4(DS_ADDR(data_02104d90));
    func_02065600(arg0 + 0x5c, 4);
    func_02065658(arg0 + 0x5c, arg0 + 0x28);
    func_0206574c(arg0 + 0x5c, 3, -1);
    func_0206653c(1, 0, 1, 3, 7, 7, 0);
    func_02055a18(0x8f9, 4, 3, 3, 6, 15);
    func_0206574c(arg0 + 0x5c, 0, -2);
    if (DS_FIELD_R(s32, arg0, 0xc) == 1) {
        DS_FIELD_W(u8, DS_ADDR(data_02104d2c), 7, 0);
        DS_FIELD_W(u16, DS_ADDR(data_02104d2c), 0, 0);
        DS_FIELD_W(u8, DS_ADDR(data_02104d2c), 6, 0);
    }
    DS_FIELD_W(s32, arg0, 0x90, 0);
    func_02071184(arg0);
    func_02072e68(DS_GLOBAL(u32, data_027e02a4));
    DS_FIELD_W(s32, arg0, 0x8c, DS_FIELD_R(s32, arg0, 0x10));
}
