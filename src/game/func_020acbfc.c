/* Converted from lsw2-cpp (func_020acbfc) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_020acbfc(ds_ptr arg0) {
    ds_ptr dst;
    ds_ptr src;

    func_020c4234();
    if (DS_FIELD_R(u16, arg0, 0x18) & 1) {
        dst    = DS_FIELD_R(ds_ptr, arg0, 0x10);
        src    = DS_FIELD_R(ds_ptr, arg0, 0xC);
        DS_FIELD_W(s32, dst, 0x8, DS_FIELD_R(s32, src, 0));
        DS_FIELD_W(s32, dst, 0x18, DS_FIELD_R(s32, src, 4));
        DS_FIELD_W(s32, dst, 0x2C, DS_FIELD_R(s32, src, 8));
        func_020ab958((ds_ptr)((u32)arg0 + 4));
    }
    NNS_G3dDraw((ds_ptr)((u32)arg0 + 0x20));
}
