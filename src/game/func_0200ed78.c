/* Converted from lsw2-cpp (func_0200ed78) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_0200ed78(ds_ptr arg0, s32 arg1) {
    ds_ptr temp_r1;
    ds_ptr temp_r1_2;

    if ((DS_FIELD_R(s8, DS_FIELD_R(ds_ptr, DS_ADDR(data_02106d90), 0xAD0), 0x41) == DS_FIELD_R(u8, arg0, 0x5DA)) &&
        (DS_GLOBAL(s32, data_027e02a8) & 0x40) &&
        (DS_ICALL(DS_FIELD_R(ds_ptr, DS_FIELD_R(ds_ptr, DS_GLOBAL(ds_ptr, data_021092f4), 0), 0x1C),
                  s32 (*)(ds_ptr), DS_GLOBAL(ds_ptr, data_021092f4)) == 0)) {
        func_020b04f0(DS_ADDR(data_0210794c), 0x1C, 0, 0xFF);
    }
    temp_r1 = DS_FIELD_R(ds_ptr, arg0, 0x814);
    if (temp_r1 != 0) {
        DS_FIELD_W(s32, temp_r1, 8, DS_FIELD_R(s32, temp_r1, 8) & ~1);
    }
    temp_r1_2 = DS_FIELD_R(ds_ptr, arg0, 0x818);
    if (temp_r1_2 != 0) {
        DS_FIELD_W(s32, temp_r1_2, 8, DS_FIELD_R(s32, temp_r1_2, 8) & ~1);
    }
    func_02004dec(arg0, arg1);
}
