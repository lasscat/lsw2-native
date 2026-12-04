/* Converted from lsw2-cpp (func_0206e990) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* One halfword struct passed by value (see func_020534f4). */
typedef struct {
    u16 v;} HalfWord;

void func_0206e990(ds_ptr self) {
    func_02053ee8(DS_ADDR(data_02101b98), 0, 0);
    func_02053f44(DS_ADDR(data_02101b98), 0x1000);
    func_020534f4(self + 0x28, 1, 0, DS_GLOBAL(u16, data_020edec4));
    func_0205365c(self + 0x28, 0);
    func_02065600(self + 0x38, 4);
    func_02065658(self + 0x38, self + 0x28);
    func_0206574c(self + 0x38, 3, -1);
    func_0206653c(1, 6, 1, 3, 7, 7, 0);
    func_02055a18(0x8f9, 4, 3, 3, 6, 15);
    func_0206d6cc(self + 0x70);
    func_0206d7fc(self + 0x70, 1);
    func_0206ebe8(self);
    DS_FIELD_W(s32, self, 0x68, 0);
}
