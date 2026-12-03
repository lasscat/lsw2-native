/* Converted from lsw2-cpp (func_02005654) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_02005654(ds_ptr obj, s32 index) {
    u8 group = DS_FIELD_R(u8, obj, 0x6c3);
    u32 row;
    u16 value;
    if (group == 0x28) {
        return;
    }
    row = DS_FIELD_R(u32, DS_ADDR(data_020f6bbc), group * 0x24u);
    value = DS_FIELD_R(u16, row, (u32)index * 2u);
    if (value == 0xc9) {
        return;
    }
    func_020b95bc(value, obj);
}
