/* Converted from lsw2-cpp (func_02037128) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Initialize a behavior object with its owning actor and copied behavior
 * parameters. */
void func_02037128(ds_ptr behavior, s32 actor, ds_ptr params) {
    DS_FIELD_W(ds_ptr, behavior, 0, DS_ADDR(data_020fdbc4));
    DS_FIELD_W(s32, behavior, 4, actor);
    DS_FIELD_W(s8, behavior, 0xC, 0);
    DS_FIELD_W(s8, behavior, 0xD, 0);
    DS_FIELD_W(ds_ptr, behavior, 0, DS_ADDR(data_020fdfdc));
    DS_FIELD_W(u16, behavior, 0x10, (u16) DS_FIELD_R(u16, params, 0));
    DS_FIELD_W(u16, behavior, 0x12, (u16) DS_FIELD_R(u16, params, 2));
    DS_FIELD_W(u8, behavior, 0x14, (u8) DS_FIELD_R(u8, params, 4));
    DS_FIELD_W(u8, behavior, 0x15, (u8) DS_FIELD_R(u8, params, 5));
    DS_FIELD_W(s32, behavior, 0x18, (s32) DS_FIELD_R(s32, params, 8));
    DS_FIELD_W(u8, behavior, 0x1C, (u8) DS_FIELD_R(u8, params, 0xC));
    DS_FIELD_W(u8, behavior, 0x1D, (u8) DS_FIELD_R(u8, params, 0xD));
    DS_FIELD_W(u8, behavior, 0x1E, (u8) DS_FIELD_R(u8, params, 0xE));
    DS_FIELD_W(u8, behavior, 0x1F, (u8) DS_FIELD_R(u8, params, 0xF));
    DS_FIELD_W(u8, behavior, 0x20, (u8) DS_FIELD_R(u8, params, 0x10));
    DS_FIELD_W(s32, behavior, 0x24, (s32) DS_FIELD_R(s32, params, 0x14));
}
