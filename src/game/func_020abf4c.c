/* Converted from lsw2-cpp (func_020abf4c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x020abf4c (76 bytes).
 * Names and types are inferred from the binary.
 */
void func_020abf4c(ds_ptr arg0) {
    ds_ptr var_ip;

    var_ip = arg0;
    do {
        DS_FIELD_W(s32, var_ip, 0, 0);
        DS_FIELD_W(s32, var_ip, 4, 0);
        DS_FIELD_W(s32, var_ip, 8, 0);
        DS_FIELD_W(u16, var_ip, 0xC, 0xFFFF);
        var_ip += 0x10;
    } while ((u32) var_ip < (u32) (arg0 + 0x40));
    DS_FIELD_W(u16, arg0, 0x52, 0);
    DS_FIELD_W(u16, arg0, 0x50, 0);
    DS_FIELD_W(u16, arg0, 0x54, 0);
    DS_FIELD_W(s32, arg0, 0x4C, -1);
    DS_FIELD_W(u16, arg0, 0x56, 0);
}
