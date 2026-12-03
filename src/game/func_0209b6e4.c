/* Converted from lsw2-cpp (func_0209b6e4) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

s32 func_0209b6e4(ds_ptr arg0) {
    s32 sp[3];
    s32 temp_r5;
    u8 var_r2;

    DS_FIELD_W(s8, arg0, 6, 0);
    DS_FIELD_W(s32, arg0, 8, 0);
    func_0205e624(arg0 + 0x14, 0, 8);
    func_0205e624(arg0 + 0x1C, 0, 8);
    func_0205e624(arg0 + 0x24, 0, 8);
    var_r2 = 0;
    do {
        DS_FIELD_W(u8, (arg0 + var_r2), 0x30, var_r2);
        var_r2 += 1;
    } while ((u32) var_r2 < 4U);
    DS_FIELD_W(s8, arg0, 0x41, -1);
    DS_FIELD_W(s8, arg0, 0x42, 0);
    temp_r5                     = DS_FIELD_R(s32, arg0, 0x10);
    if (temp_r5 != 0) {
        if (temp_r5 != 0) {
            func_0209ce44(temp_r5);
            func_0205e84c(temp_r5);
        }
        DS_FIELD_W(s32, arg0, 0x10, 0);
    }
    sp[0] = 0;
    sp[1] = 0;
    sp[2] = 0;
    {
        s32 *src;
        src = sp;
        if ((arg0 + 0x44) != (s8 *) src) {
            DS_FIELD_W(s32, arg0, 0x44, 0);
            DS_FIELD_W(s32, arg0, 0x48, src[1]);
            DS_FIELD_W(s32, arg0, 0x4C, src[2]);
        }
    }
    DS_FIELD_W(s8, arg0, 0x41, -1);
    DS_FIELD_W(s8, arg0, 0x42, 0);
    DS_FIELD_W(s8, arg0, 6, 0);
    return 0;
}
