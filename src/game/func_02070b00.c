/* Converted from lsw2-cpp (func_02070b00) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    u16 v;} HalfWord;

void func_02070b00(s32 a0) {
    func_02053ee8(DS_ADDR(data_02101b98), 0, 0);
    func_02053f44(DS_ADDR(data_02101b98), 0x1000);
    func_0206d6cc(a0 + 0x30);
    func_0206d7fc(a0 + 0x30, 1);
    func_020534f4(a0 + 0x28, 1, 0, DS_FIELD_R(u16, DS_ADDR(data_020edf2c), 0));
    func_0205365c(a0 + 0x28, 0);
    func_02065600(a0 + 0x5c, 4);
    func_02065658(a0 + 0x5c, a0 + 0x28);
    func_0206574c(a0 + 0x5c, 3, -1);
    func_0206653c(1, 0, 1, 3, 6, 7, 0);
    func_02055a18(0x8f9, 4, 3, 3, 6, 15);
    func_0206574c(a0 + 0x5c, 0, -2);
    func_02070c28(a0);
    func_02072f30(DS_GLOBAL(s32, data_027e02a4), 0xee, 4, 0);
}
