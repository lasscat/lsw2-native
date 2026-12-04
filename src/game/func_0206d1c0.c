/* Converted from lsw2-cpp (func_0206d1c0) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    u16 v;} HalfWord;

void func_0206d1c0(s32 arg0) {
    s32 t;
    func_02053f80(DS_ADDR(data_02101b98));
    func_02053ee8(DS_ADDR(data_02101b98), 0, 0);
    func_02053f44(DS_ADDR(data_02101b98), 0x1000);
    func_0206d6cc(arg0 + 0x60);
    func_0206d7fc(arg0 + 0x60, 1);
    func_020534f4(arg0 + 0x58, 1, 0, DS_PTR(HalfWord, DS_ADDR(data_020edeb4))->v);
    func_0205365c(arg0 + 0x58, 0);
    func_02065600(arg0 + 0x28, 3);
    func_02065658(arg0 + 0x28, arg0 + 0x58);
    func_0206574c(arg0 + 0x28, 0, 0);
    func_02055a18(0x8f9, 4, 3, 3, 6, 15);
    func_02087088(DS_ADDR(data_02104d90));
    t = func_0205e80c(0x2c, 3, 4);
    if (t != 0) {
        t = func_02069350(t, arg0, arg0 + 0x28, arg0 + 0x58, 1);
    }
    func_0205eb6c(arg0, t, 1);
}
