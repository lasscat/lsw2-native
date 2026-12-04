/* Converted from lsw2-cpp (func_0205df94) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_0205df94(ds_ptr arg0) {
    s32 i = 0;
    if ((s32) DS_FIELD_R(u8, arg0, 0x22) > 0) {
        do {
            u32 off = (u32)(i + 1) * 4u;
            s32 v = DS_FIELD_R(s32, arg0, off);
            if (v != 0) {
                func_0205e860(v);
            }
            DS_FIELD_W(s32, arg0, off, 0);
            i += 1;
        } while (i < (s32) DS_FIELD_R(u8, arg0, 0x22));
    }
    func_0205dfe8(arg0);
}
