/* Converted from lsw2-cpp (func_0200c868) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_0200c868(s32 a0, s32 a1) {
    s32 off = a1 * 0x38;

    DS_FIELD_W(s8, a0, off + 0x3CD, 1);
    DS_FIELD_W(s8, a0, off + 0x3CC, 1);
    DS_FIELD_W(s8, (a0 + 0x3D0), off, DS_FIELD_R(s8, (a0 + 0x3D0), off) + 1);
}
