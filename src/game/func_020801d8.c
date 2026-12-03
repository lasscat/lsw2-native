/* Converted from lsw2-cpp (func_020801d8) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x020801d8 (156 bytes).
 * Names and types are inferred from the binary.
 */
ds_ptr func_020801d8(ds_ptr arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    u8 var_r3;
    s32 var;

    DS_FIELD_W(ds_ptr, arg0, 0, DS_ADDR(data_020fe6d0));
    DS_FIELD_W(s32, arg0, 4, arg1);
    DS_FIELD_W(s32, arg0, 8, arg2);
    DS_FIELD_W(s32, arg0, 0xC, arg3);
    DS_FIELD_W(s32, arg0, 0x10, arg4);
    DS_FIELD_W(s32, arg0, 0x14, 0);
    DS_FIELD_W(s32, arg0, 0x18, 0);
    DS_FIELD_W(s32, arg0, 0x1C, 0);
    DS_FIELD_W(s32, arg0, 0x20, 0);
    DS_FIELD_W(s32, arg0, 0x24, 0);
    DS_FIELD_W(ds_ptr, arg0, 0, DS_ADDR(data_020ff320));
    func_020534e0(arg0 + 0x48);
    func_020534e0(arg0 + 0x50);
    func_020534e0(arg0 + 0x58);
    func_02067bc0(arg0 + 0x60);
    func_02067bc0(arg0 + 0x68);
    func_0206549c(arg0 + 0x70);
    var_r3 = 0;
    var    = 0;
    do {
        DS_FIELD_W(s32, arg0 + (var_r3 * 4), 0x28, var);
        var_r3 += 1;
    } while ((u32) var_r3 < 8U);
    return arg0;
}
