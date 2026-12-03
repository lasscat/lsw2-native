/* Converted from lsw2-cpp (func_02033484) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Builds the compact configuration record that func_0202da2c associates
 * with its parent at +0x5E0. The upstream func_02057ee4 path obtains the
 * inputs from a byte descriptor and derives a fixed-point value for the
 * final parameter. This routine stores those supplied parameters and
 * initializes the record's pointer/flag fields; the individual byte fields
 * are still unknown, so their game-specific meanings are not named.
 */
s32 func_02033484(s32 object, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7, s32 arg8, s32 arg9) {
    DS_FIELD_W(ds_ptr, object, 0, DS_ADDR(data_020fdbc4));
    DS_FIELD_W(s32, object, 4, arg1);
    DS_FIELD_W(s8, object, 0xC, 0);
    DS_FIELD_W(s8, object, 0xD, 0);
    DS_FIELD_W(ds_ptr, object, 0, DS_ADDR(data_020fde80));
    DS_FIELD_W(s16, object, 0xE, 0);
    DS_FIELD_W(s32, object, 0x10, 0);
    DS_FIELD_W(s32, object, 0x14, 0);
    DS_FIELD_W(s32, object, 0x18, 0);
    DS_FIELD_W(s32, object, 0x1C, arg9);
    DS_FIELD_W(s32, object, 0x20, 0);
    DS_FIELD_W(s32, object, 0x24, arg8);
    DS_FIELD_W(s8, object, 0x28, 0);
    DS_FIELD_W(s8, object, 0x29, (s8) arg2);
    DS_FIELD_W(u8, object, 0x2A, (u8) arg3);
    DS_FIELD_W(s8, object, 0x2B, (s8) arg4);
    DS_FIELD_W(s8, object, 0x2C, (s8) arg5);
    DS_FIELD_W(s8, object, 0x2D, (s8) arg6);
    DS_FIELD_W(s8, object, 0x2E, (s8) arg7);
    DS_FIELD_W(s8, object, 0x2F, 0);
    DS_FIELD_W(u8, object, 0x30, (u8) arg3);
    DS_FIELD_W(s8, object, 0x31, 1);
    DS_FIELD_W(s8, object, 0xD, 0);
    return object;
}
