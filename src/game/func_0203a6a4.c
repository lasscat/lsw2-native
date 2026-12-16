/* Converted from lsw2-cpp (func_0203a6a4) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_0203a6a4(ds_ptr arg0) {
    DS_FIELD_W(s8, arg0, 0xD, 0);
    DS_FIELD_W(s8, DS_FIELD_R(ds_ptr, arg0, 4), 0x6BA, 1);
    func_02004acc(DS_FIELD_R(ds_ptr, arg0, 4));
    const u8 result = DS_FIELD_R(u8, DS_FIELD_R(ds_ptr, arg0, 4), 0x5DA);
    DS_FIELD_W(s32, arg0, 0x14, (s32) result);
    DS_FIELD_W(s32, arg0, 0x18, game_input_get_held(DS_ADDR(data_021027f8), (s32) result));
}
