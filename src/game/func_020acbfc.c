/* Converted from lsw2-cpp (func_020acbfc) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_020acbfc(ds_ptr arg0) {
    s32 *dst;
    s32 *src;

    func_020c4234();
    if (DS_FIELD_R(u16, arg0, 0x18) & 1) {
        dst      = DS_FIELD_R(ds_ptr, arg0, 0x10);
        src      = DS_FIELD_R(ds_ptr, arg0, 0xC);
        dst[2]   = src[0];
        dst[6]   = src[1];
        dst[0xB] = src[2];
        func_020ab958((char *) arg0 + 4);
    }
    NNS_G3dDraw((char *) arg0 + 0x20);
}
