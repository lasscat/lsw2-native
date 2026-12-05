/* Converted from lsw2-cpp (func_02072444) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_02072444(ds_ptr arg0) {
    switch (func_020b01bc()) {
        case 1:
            func_020afd7c(arg0 + 0xBC, (u16) DS_FIELD_R(s32, arg0, 0xA8));
            return;
        case 7:
            func_020b01a8();
            return;
        case 0:
            switch (func_020ad310()) {
                case 1:
                    DS_VCALL(DS_GLOBAL(ds_ptr, data_0210b348), 0x50, s32 (*)(ds_ptr), DS_GLOBAL(ds_ptr, data_0210b348));
                    return;
                case 0:
                    return;
                case 3:
                    return;
                default:
                    OS_Terminate();
                    return;
            }
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
            return;
    }
}
