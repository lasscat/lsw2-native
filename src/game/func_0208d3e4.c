/* Converted from lsw2-cpp (func_0208d3e4) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Constructor of the 0x10-byte sub-object embedded at +0x94 of the parent object. */
s32 func_0208d3e4(s32 arg0) {
    func_020534e0(arg0);
    DS_FIELD_W(s8, arg0, 8, 3);
    DS_FIELD_W(u16, arg0, 0xa, 0xffff);
    DS_FIELD_W(s8, arg0, 0xc, 0);
    DS_FIELD_W(s8, arg0, 0xd, 0);
    DS_FIELD_W(s8, arg0, 0xe, 0);
    return arg0;
}
