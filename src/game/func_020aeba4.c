/* Converted from lsw2-cpp (func_020aeba4) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_020aeba4(ds_ptr arg0) {
    u16 v = DS_FIELD_R(u16, arg0, 2);
    if (v != 0) {
        if (v == 0xf || v == 9 || v == 0xd) {
            return;
        }
        func_020ad8b4(v);
        return;
    }
    switch (DS_FIELD_R(u16, arg0, 4) - 10) {
        case 0:
            if (DS_FIELD_R(s32, DS_ADDR(data_0210b320), 0x44) == 3) {
                if (DS_FIELD_R(s32, DS_ADDR(data_0210b320), 0x20) == 6) {
                    return;
                }
                if (DS_FIELD_R(s32, DS_ADDR(data_0210b320), 0x20) == 4) {
                    if (func_020aeca8() != 0) {
                        return;
                    }
                    func_020ad528(DS_ADDR(data_0210035c));
                    return;
                }
            } else if (DS_FIELD_R(s32, DS_ADDR(data_0210b320), 0x44) == 5) {
                s32 r = WM_StartDataSharing(DS_ADDR(data_0210b720), 0xd, 0xf, 0x7c, DS_FIELD_R(u8, DS_ADDR(data_0210b320), 0));
                if (r != 0) {
                    func_020ad8b4(r);
                    return;
                }
                func_020ad528(DS_ADDR(data_02100384));
                func_020ad7a4(5);
                return;
            }
            func_020ad7a4(4);
            return;
        case 2:
        case 3:
            break;
        case 1:
        default:
            func_020ad528(DS_ADDR(data_0210014c), DS_FIELD_R(u16, arg0, 4));
            break;
    }
}
