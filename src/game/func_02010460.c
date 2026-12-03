/* Converted from lsw2-cpp (func_02010460) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x02010460 (112 bytes).
 * Names and types are inferred from the binary.
 */
void func_02010460(ds_ptr arg0) {
    void *var_lr = DS_FIELD_R(ds_ptr, arg0, 0x188);
    void *temp_ip;
    s32 *src;

    if (var_lr == NULL) {
        return;
    }
loop_3:
    temp_ip = DS_FIELD_R(ds_ptr, var_lr, 0);
    if (DS_FIELD_R(s32, temp_ip, 8) != DS_FIELD_R(s32, arg0, 0x18C)) {
        return;
    }
    if (DS_FIELD_R(u16, temp_ip, 0xC) != DS_FIELD_R(u16, DS_FIELD_R(ds_ptr, arg0, 0x170), 8)) {
        return;
    }
    src = (s32 *) (arg0 + 0xB0);
    if ((temp_ip + 0x10) != (void *) src) {
        DS_FIELD_W(s32, temp_ip, 0x10, DS_FIELD_R(s32, src, 0));
        DS_FIELD_W(s32, temp_ip, 0x14, DS_FIELD_R(s32, src, 4));
        DS_FIELD_W(s32, temp_ip, 0x18, DS_FIELD_R(s32, src, 8));
    }
    var_lr = DS_FIELD_R(ds_ptr, var_lr, 4);
    if (var_lr == NULL) {
        return;
    }
    goto loop_3;
}
