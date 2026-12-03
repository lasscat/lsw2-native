/* Converted from lsw2-cpp (func_0200c9e4) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x0200c9e4 (60 bytes).
 * Names and types are inferred from the binary.
 */
void func_0200c9e4(s32 arg0, s32 arg1, ds_ptr arg2) {
    s32 *temp_ip;
    s32 temp_lr;

    temp_lr = arg1 * 0x28;
    temp_ip = arg0 + 0x1BC + temp_lr;
    if (temp_ip == arg2) {
        return;
    }
    *temp_ip                                = DS_FIELD_R(s32, arg2, 0);
    DS_FIELD_W(s32, arg0 + temp_lr, 0x1C0, (s32) DS_FIELD_R(s32, arg2, 4));
    DS_FIELD_W(s32, arg0 + temp_lr, 0x1C4, (s32) DS_FIELD_R(s32, arg2, 8));
}
