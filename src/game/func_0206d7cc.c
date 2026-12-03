/* Converted from lsw2-cpp (func_0206d7cc) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_0206d7cc(s32 arg0, s32 arg1) {
    MI_DmaCopy16(3, (arg1 * 0x600) + DS_FIELD_R(s32, arg0, 0x18), func_02053b14(arg0 + 8), 0x600);
}
