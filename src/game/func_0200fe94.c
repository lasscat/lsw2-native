/* Converted from lsw2-cpp (func_0200fe94) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

ds_ptr func_0200fe94(ds_ptr arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    s32 temp_r3;

    func_02017908(arg0, arg1, arg3, arg4);
    DS_FIELD_W(ds_ptr, arg0, 0, DS_ADDR(data_020fcf78));
    func_0209f404(arg0 + 0xD4);
    DS_FIELD_W(s32, arg0, 0x190, 0);
    DS_FIELD_W(s32, arg0, 0x194, 0);
    DS_FIELD_W(s32, arg0, 0x1A4, 0);
    DS_FIELD_W(s16, arg0, 0x1A8, 0);
    DS_FIELD_W(s16, arg0, 0x1AA, 0x3C);
    DS_FIELD_W(s8, arg0, 0x1AC, 0x32);
    DS_FIELD_W(s8, arg0, 0x1AD, 0);
    DS_FIELD_W(s8, arg0, 0x1AE, 0x1F);
    DS_FIELD_W(s8, arg0, 0x1AF, 1);
    DS_FIELD_W(s8, arg0, 0x1B2, 3);
    DS_FIELD_W(s32, arg0, 0x1B8, 0);
    DS_FIELD_W(s32, arg0, 8, (s32) (DS_FIELD_R(s32, arg0, 8) | 0x100001));
    if (arg2 != 0x276) {
        func_020101cc(arg0, arg2);
    }
    temp_r3                       = DS_GLOBAL(s32, data_02101ad4);
    DS_GLOBAL(s32, data_02101ad4)                 = temp_r3 + 1;
    DS_FIELD_W(s32, arg0, 0x1B4, temp_r3);
    return arg0;
}
