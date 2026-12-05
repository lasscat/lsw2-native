/* Converted from lsw2-cpp (func_02053888) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    u32 field_00;
    u32 field_04;
    u8 pad[0x10];
    u32 field_18;} TableEntry;

void func_02053888(ds_ptr indices, u32 value) {
    ds_ptr entry = func_020531d8(indices);
    DS_FIELD_W(u32, entry, 0x18, value);
    entry = func_020531d8(indices);
    DS_FIELD_W(u32, entry, 0x4, DS_FIELD_R(u32, entry, 0x4) | 1u);
}
