/* Converted from lsw2-cpp (func_02073f54) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_02073f54(ds_ptr arg0) {
    s32 var_r0;
    u8 temp_r1;

    if (DS_FIELD_R(s32, arg0, 0x24) == 0) {
        temp_r1 = DS_FIELD_R(u8, arg0, 0xA9);
        switch (temp_r1) {
            default:
                break;
            case 0:
                func_0205365c(arg0 + 0x30, 0);
                func_020743c4(arg0, (u8) DS_FIELD_R(s32, arg0, 0x70));
                DS_FIELD_W(u8, arg0, 0xA9, 2U);
                break;
            case 1:
                func_020743c4(arg0, 0U);
                DS_FIELD_W(u8, arg0, 0xA9, 2U);
                break;
            case 2:
                func_0207411c(arg0);
                break;
            case 3:
                if (DS_FIELD_R(s32, DS_ADDR(data_02102900), 0x68) == 0) {
                    if (DS_FIELD_R(ds_ptr, DS_ADDR(data_02102900), 4) != 0) {
                        var_r0 = DS_FIELD_R(s32, DS_FIELD_R(ds_ptr, DS_ADDR(data_02102900), 4), 4);
                    } else {
                        var_r0 = 0;
                    }
                    if ((var_r0 == 0xF) && !(DS_GLOBAL(s32, data_027e02a8) & 0x30)) {
                        func_0205365c(arg0 + 0x30, 0);
                        DS_FIELD_W(s32, arg0, 0x70, 0);
                        DS_FIELD_W(u8, arg0, 0xA9, 1U);
                    }
                }
                break;
        }
    }
    func_02074490(arg0);
}
