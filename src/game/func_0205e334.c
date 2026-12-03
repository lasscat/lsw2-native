/* Converted from lsw2-cpp (func_0205e334) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x0205e334 (156 bytes).
 * Names and types are inferred from the binary.
 */
void func_0205e334(ds_ptr arg0) {
    s32 var_r0;
    u16 var_r4;

    var_r4 = DS_FIELD_R(u16, arg0, 0x1C);
    if (var_r4 == 0) {
        var_r4 = (u16) DS_FIELD_R(u8, arg0, 0x21);
    }
    var_r0 = func_0205e818((var_r4 * 0x18) + 8, DS_FIELD_R(u8, arg0, 0x20), 4);
    if (var_r0 != 0) {
        var_r0 = func_020e4600(var_r0, var_r4, 0x18, 8, DS_ADDR(func_0205e3d0), DS_ADDR(func_0205ded0));
    }
    DS_FIELD_W(s32, (arg0 + (DS_FIELD_R(u8, arg0, 0x22) * 4)), 0x24, var_r0);
    func_0205e3f4(arg0, DS_FIELD_R(u8, arg0, 0x22), var_r4);
    DS_FIELD_W(u16, arg0, 0x1C, (u16) (DS_FIELD_R(u16, arg0, 0x1C) + var_r4));
    DS_FIELD_W(u8, arg0, 0x22, (u8) (DS_FIELD_R(u8, arg0, 0x22) + 1));
}
