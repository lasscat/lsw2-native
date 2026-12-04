/* Converted from lsw2-cpp (func_0209f5d0) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

u32 func_0209f5d0(ds_ptr arg0) {
    s32 var_r5;
    s32 slot;
    u32 var_r0;
    ds_ptr var_r6;
    u16 temp_r0;

    var_r0 = (u32) (DS_FIELD_R(u16, arg0, 0xB2) << 0x1F) >> 0x1F;
    if (var_r0 == 0) {
        return var_r0;
    }
    var_r6 = arg0 + 0x74;
    var_r5 = 0;
    do {
        slot = DS_FIELD_R(s32, arg0 + ((u32)var_r5 << 3), 0x74);
        if (slot != 0) {
            NNS_G3dRenderObjRemoveAnmObj(arg0 + 0x20, slot);
            func_0209f2cc(var_r6);
        }
        var_r5 += 1;
        var_r6 += 8;
    } while (var_r5 < 5);
    func_0209f8d4(arg0);
    DS_FIELD_W(s32, arg0, 0xA8, 0);
    temp_r0                      = DS_FIELD_R(u16, arg0, 0xB2) | 2;
    DS_FIELD_W(u16, arg0, 0xB2, temp_r0);
    return (u32) temp_r0;
}
