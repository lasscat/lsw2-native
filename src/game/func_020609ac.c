/* Converted from lsw2-cpp (func_020609ac) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x020609ac (128 bytes).
 * Names and types are inferred from the binary.
 */
void func_020609ac(u16 arg0, s32 arg1) {
    u32 ip = (u32)arg1 * 0x724u;
    ds_ptr temp_r2;
    u16 var_r0 = arg0;

    DS_FIELD_W(u8, (u32)DS_ADDR(data_02103a74) + ip, var_r0, 0);
    if (var_r0 != DS_FIELD_R(u8, (u32)DS_ADDR(data_02103a94) + ip, 0) - 1) {
        return;
    }
    temp_r2 = (u32)DS_ADDR(data_02103374) + ip;
    while ((DS_FIELD_R(u8, temp_r2, 0x720) != 0) &&
           (DS_FIELD_R(u8, (u32)temp_r2 + var_r0, 0x700) == 0)) {
        DS_FIELD_W(u8, temp_r2, 0x720, (u8) (DS_FIELD_R(u8, temp_r2, 0x720) - 1));
        var_r0 = (u16) (var_r0 - 1);
    }
}
