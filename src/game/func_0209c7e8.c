/* Converted from lsw2-cpp (func_0209c7e8) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* One halfword struct passed by value (see src/auto/func_020534f4.c). */
typedef struct {
    u16 v;} HalfWord;

void func_0209c7e8(ds_ptr self) {
    func_02053ee8(DS_ADDR(data_02101b98), 0, 0);
    func_02053f44(DS_ADDR(data_02101b98), 0x1000);
    func_020534f4(self + 0x28, 1, 0, DS_FIELD_R(u16, DS_ADDR(data_020f7734), 0));
    func_0205365c(self + 0x28, 0);
    func_02065600(self + 0x30, 4);
    func_02065658(self + 0x30, self + 0x28);
    func_0206574c(self + 0x30, 3, -1);
    func_0206653c(1, 0, 1, 7, 7, 7, 0);
    func_02055a18(0x8f9, 4, 3, 3, 6, 15);
    func_0206d6cc(self + 0x60);
    func_0206d7fc(self + 0x60, 1);
    func_02072f30(DS_FIELD_R(s32, DS_ADDR(data_027e02a4), 0), 0xd9, 0x9f, 0);
    DS_FIELD_W(u8, self, 0x8c, 0);
    func_0209cadc(self);
}
