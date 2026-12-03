/* Converted from lsw2-cpp (func_0209f590) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_0209f590(ds_ptr arg0) {
    if (((u32) (DS_FIELD_R(u16, arg0, 0xB2) << 0x1F) >> 0x1F) == 0) {
        return;
    }
    func_0209f5d0(arg0);
    func_020acba8(arg0);
    DS_FIELD_W(s16, arg0, 0xAC, 0x276);
    DS_FIELD_W(u16, arg0, 0xB2, (u16) (DS_FIELD_R(u16, arg0, 0xB2) & ~1));
}
