/* Converted from lsw2-cpp (func_0206e098) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

s32 func_0206e098(ds_ptr arg0) {
    s32 value;

    switch (DS_FIELD_R(s32, arg0, 0x38)) {
        case 0:
            func_02067ca0(arg0 + 0x2C, 0, 0, (u8) DS_FIELD_R(s32, arg0, 0x34), 0xC0);
            if (DS_FIELD_R(s32, arg0, 0x34) >= 0xFF) {
                return 1;
            }
            break;
        case 1:
            func_02067ca0(arg0 + 0x2C, 0xFF - DS_FIELD_R(s32, arg0, 0x34), 0, 0xFF, 0xC0);
            if (DS_FIELD_R(s32, arg0, 0x34) >= 0xFF) {
                return 1;
            }
            break;
        case 2:
            func_02067ca0(arg0 + 0x2C, 0, 0, 0xFF, (u8) DS_FIELD_R(s32, arg0, 0x34));
            if (DS_FIELD_R(s32, arg0, 0x34) >= 0xC0) {
                return 1;
            }
            break;
        case 3:
            value = DS_FIELD_R(s32, arg0, 0x34);
            func_02067ca0(arg0 + 0x2C, 0, (u8) (0xC0 - value), 0xFF, 0xC0);
            if (DS_FIELD_R(s32, arg0, 0x34) >= 0xC0) {
                return 1;
            }
            break;
    }
    return 0;
}
