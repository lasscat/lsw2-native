/* Converted from lsw2-cpp (func_0201b2b8) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_0201b2b8(ds_ptr arg0, s16 arg1, s32 arg2) {
    DS_FIELD_W(s16, arg0, 0x1E, arg1);
    DS_FIELD_W(s32, arg0, 0x28, 0);
    DS_FIELD_W(s32, arg0, 0x24, 0);
    if ((u16)arg1 == 0xFFFFu) {
        return;
    }
    DS_FIELD_W(s32, arg0, 0x28, (s32) (DS_FIELD_R(s32, arg0, 0x28) + arg2));
    DS_FIELD_W(s32, arg0, 0x24, (s32) (DS_FIELD_R(s32, arg0, 0x24) + arg2));
    func_0201b07c(arg0);
    if (DS_FIELD_R(u8, arg0, 0x1A) != DS_FIELD_R(u8, arg0, 0x1B)) {
        DS_FIELD_W(s32, arg0, 8, (s32) (DS_FIELD_R(s32, arg0, 8) | 0x40));
    }
}
