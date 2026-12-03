/* Converted from lsw2-cpp (func_020acd10) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Copy bytes 0x00..0x45 of the 0x48-byte transform record into embedded
 * storage; the final two bytes are untouched. */
ds_ptr func_020acd10(ds_ptr destination_transform, ds_ptr source_transform) {
    MI_Copy36B(source_transform, destination_transform);
    DS_FIELD_W(s32, destination_transform, 0x24, (s32) DS_FIELD_R(s32, source_transform, 0x24));
    DS_FIELD_W(s32, destination_transform, 0x28, (s32) DS_FIELD_R(s32, source_transform, 0x28));
    DS_FIELD_W(s32, destination_transform, 0x2C, (s32) DS_FIELD_R(s32, source_transform, 0x2C));
    DS_FIELD_W(s32, destination_transform, 0x30, (s32) DS_FIELD_R(s32, source_transform, 0x30));
    DS_FIELD_W(s32, destination_transform, 0x34, (s32) DS_FIELD_R(s32, source_transform, 0x34));
    DS_FIELD_W(s32, destination_transform, 0x38, (s32) DS_FIELD_R(s32, source_transform, 0x38));
    DS_FIELD_W(u16, destination_transform, 0x3C, (u16) DS_FIELD_R(u16, source_transform, 0x3C));
    DS_FIELD_W(u16, destination_transform, 0x3E, (u16) DS_FIELD_R(u16, source_transform, 0x3E));
    DS_FIELD_W(u16, destination_transform, 0x40, (u16) DS_FIELD_R(u16, source_transform, 0x40));
    DS_FIELD_W(u16, destination_transform, 0x42, (u16) DS_FIELD_R(u16, source_transform, 0x42));
    DS_FIELD_W(u8, destination_transform, 0x44, (u8) DS_FIELD_R(u8, source_transform, 0x44));
    DS_FIELD_W(u8, destination_transform, 0x45, (u8) DS_FIELD_R(u8, source_transform, 0x45));
    return destination_transform;
}
