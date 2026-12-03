/* Converted from lsw2-cpp (func_02004388) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_02004388(ds_ptr arg0) {
    if (DS_FIELD_R(u16, arg0, 0x1A8) & 8) {
        DS_FIELD_W(s32, arg0, 0xF4, (s32) (DS_FIELD_R(s32, arg0, 0xF4) | 4));
        DS_FIELD_W(u16, arg0, 0x1A8, (u16) (DS_FIELD_R(u16, arg0, 0x1A8) & ~8));
        func_0200c66c(arg0);
        func_02010644(arg0);
        func_0200c38c(arg0);
        DS_FIELD_W(u16, arg0, 0x1A8, (u16) (DS_FIELD_R(u16, arg0, 0x1A8) | 8));
        DS_FIELD_W(s32, arg0, 0xF4, (s32) (DS_FIELD_R(s32, arg0, 0xF4) & ~4));
        return;
    }
    func_0200c440(arg0);
}
