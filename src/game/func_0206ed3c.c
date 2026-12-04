/* Converted from lsw2-cpp (func_0206ed3c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    u16 v;} HalfWord;

void func_0206ed3c(ds_ptr arg0) {
    ds_ptr p;
    u32 f;
    u8 i;

    func_02053ee8(DS_ADDR(data_02101b98), 0, 0);
    func_02053f44(DS_ADDR(data_02101b98), 0x1000);
    func_0206d6cc(arg0 + 0x28);
    func_0206d7fc(arg0 + 0x28, 1);
    DS_FIELD_W(u8, arg0, 0x91, 0);
    DS_FIELD_W(u16, arg0, 0x92, 0);
    func_020534f4(arg0 + 0x84, 1, 0, DS_PTR(u16, DS_ADDR(data_020edec8))[0]);
    func_0205365c(arg0 + 0x84, 0);
    func_02065600(arg0 + 0x54, 4);
    func_02065658(arg0 + 0x54, arg0 + 0x84);
    func_02055a18(0x8f9, 4, 3, 3, 6, 0xf);
    func_0206653c(1, 0, 1, 3, 7, 7, 0);
    func_0206574c(arg0 + 0x54, 6, -1);
    func_02072f30(DS_GLOBAL(u32, data_027e02a4), 0xee, 4, 0);
    func_02093c9c(DS_ADDR(data_0210930c), 1);
    DS_FIELD_W(s32, arg0, 0x8c, 1);
    func_02066168(arg0 + 0x54, *(s32 *) (DS_ADDR(data_02106d90) + 0xad0) + 0x69);
    i                           = 0;
    DS_FIELD_W(u8, arg0, 0x90, 0);
    p                           = func_02066708(0x7c);
    f                           = 0x7FFFFFFF;
    while (DS_PTR(u8, p)[0] != 0) {
        DS_FIELD_W(s32, arg0, 0x8c, func_02065af8(arg0 + 0x54, DS_FIELD_R(s32, arg0, 0x8c), 0x80, i * 0x19 + 8, 0xff, ds_host_to_va(&p), 1, ds_host_to_va(&f)));
        i = (u8) (i + 1);
    }
    func_0206f200(arg0);
}
