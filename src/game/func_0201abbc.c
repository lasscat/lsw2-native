/* Converted from lsw2-cpp (func_0201abbc) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Initialize the object header with the selector-driven common setup, then
 * clear 0x3C bytes at +0x10. The explicit stores reset additional state,
 * set two halfwords to 0xFFFF, and preserve the existing flags while ORing
 * in 0x401401; the object pointer is returned.
 */
ds_ptr func_0201abbc(ds_ptr object, s32 initializerSelector) {
    u16 v;
    func_02001778(object, 0x100, initializerSelector);
    DS_FIELD_W(ds_ptr, object, 0, DS_ADDR(data_020fd0f0));
    DS_FIELD_W(s32, object, 0x2C, 0);
    DS_FIELD_W(s32, object, 0x30, 0);
    DS_FIELD_W(s32, object, 0x34, 0);
    DS_FIELD_W(s32, object, 0x38, 0);
    DS_FIELD_W(s32, object, 0x4C, 0);
    DS_FIELD_W(s32, object, 0x50, 0);
    DS_FIELD_W(s32, object, 0x54, 0);
    DS_FIELD_W(s32, object, 0x58, 0);
    DS_FIELD_W(s32, object, 0x5C, 0);
    DS_FIELD_W(s32, object, 0x60, 0);
    DS_FIELD_W(s32, object, 0x64, 0);
    DS_FIELD_W(s32, object, 0x68, 0);
    DS_FIELD_W(s32, object, 0x6C, 0);
    DS_FIELD_W(s32, object, 0x70, 0);
    DS_FIELD_W(s16, object, 0x78, 0);
    DS_FIELD_W(s32, object, 0x7C, 0);
    MIi_CpuClear16(0, object + 0x10, 0x3C);
    v                              = 0xFFFF;
    DS_FIELD_W(u16, object, 0x1E, v);
    DS_FIELD_W(u16, object, 0x42, v);
    DS_FIELD_W(s32, object, 8, (s32) (DS_FIELD_R(s32, object, 8) | 0x401401));
    return object;
}
