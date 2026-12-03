/* Converted from lsw2-cpp (func_0209b7cc) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_0209b7cc(ds_ptr arg0) {
    s32 sp[3];
    s32 *src;

    sp[0] = 0;
    sp[1] = 0;
    sp[2] = 0;
    src   = sp;
    if ((arg0 + 0x44) != (u8 *) src) {
        DS_FIELD_W(s32, arg0, 0x44, 0);
        DS_FIELD_W(s32, arg0, 0x48, src[1]);
        DS_FIELD_W(s32, arg0, 0x4c, src[2]);
    }
    DS_FIELD_W(u8, arg0, 0x40, 5);
    DS_FIELD_W(s32, arg0, 0x34, 0);
    DS_FIELD_W(s8, arg0, 0x41, -1);
    DS_FIELD_W(s8, arg0, 0x42, 0);
    DS_FIELD_W(s8, arg0, 0x50, 0);
    DS_FIELD_W(s8, arg0, 6, 0);
    DS_FIELD_W(s32, arg0, 8, 0);
    DS_FIELD_W(u16, arg0, 0xb2, 0);
    func_0205e624(arg0 + 0x14, 0, 8);
    func_0205e624(arg0 + 0x1c, 0, 8);
    func_0205e624(arg0 + 0x24, 0, 8);
    func_0205e624(arg0 + 0x51, 0, 0x60);
    DS_FIELD_W(s32, arg0, 0x3c, 0x12c);
    func_0209b6e4(arg0);
}
