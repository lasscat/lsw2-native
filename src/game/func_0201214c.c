/* Converted from lsw2-cpp (func_0201214c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x0201214c (368 bytes).
 * Names and types are inferred from the binary.
 */

void func_0201214c(ds_ptr arg0, ds_ptr arg1) {
    u32 temp_r2;
    void **var_r1;
    void **var_r3;
    void **var_r3_2;
    ds_ptr temp_r2_2;
    ds_ptr temp_r2_3;
    void *var_ip;
    void *var_ip_2;

    var_r1  = arg1;
    temp_r2 = DS_FIELD_R(u32, arg0, 0x194);
    switch (temp_r2) {
        case 0x8600:
        case 0x600:
        case 0x400:
        case 0x200:
            DS_FIELD_W(u16, arg0, 0x210, (u16) (DS_FIELD_R(u16, arg0, 0x210) | 1));
            DS_FIELD_W(s8, arg0, 0x214, 5);
            DS_FIELD_W(s8, arg0, 0x1AD, 1);
            var_r3                        = DS_FIELD_R(ds_ptr, arg0, 0x1D0);
            if (var_r1 != NULL) {
                var_r1 += 1;
            }
            if (var_r3 != NULL) {
                var_ip    = *var_r3;
                temp_r2_2 = arg0 + 0x1D0;
                if (var_ip != temp_r2_2) {
                    do {
                        var_r3 = var_ip + 4;
                        var_ip = DS_FIELD_R(ds_ptr, var_ip, 4);
                    } while (var_ip != temp_r2_2);
                }
                *var_r3 = DS_FIELD_R(ds_ptr, arg0, 0x1D4);
            }
            if (var_r1 != NULL) {
                DS_FIELD_W(ds_ptr, arg0, 0x1D0, var_r1);
                DS_FIELD_W(ds_ptr, arg0, 0x1D4, (void *) *var_r1);
                *var_r1                          = arg0 + 0x1D0;
                return;
            }
            DS_FIELD_W(ds_ptr, arg0, 0x1D0, NULL);
            DS_FIELD_W(ds_ptr, arg0, 0x1D4, NULL);
            return;
        case 0x800:
            DS_FIELD_W(u16, arg0, 0x210, (u16) (DS_FIELD_R(u16, arg0, 0x210) | 1));
            DS_FIELD_W(s8, arg0, 0x214, 0x12);
            DS_FIELD_W(s8, arg0, 0x1AD, 1);
            var_r3_2                      = DS_FIELD_R(ds_ptr, arg0, 0x1D0);
            if (var_r1 != NULL) {
                var_r1 += 1;
            }
            if (var_r3_2 != NULL) {
                var_ip_2  = *var_r3_2;
                temp_r2_3 = arg0 + 0x1D0;
                if (var_ip_2 != temp_r2_3) {
                    do {
                        var_r3_2 = var_ip_2 + 4;
                        var_ip_2 = DS_FIELD_R(ds_ptr, var_ip_2, 4);
                    } while (var_ip_2 != temp_r2_3);
                }
                *var_r3_2 = DS_FIELD_R(ds_ptr, arg0, 0x1D4);
            }
            if (var_r1 != NULL) {
                DS_FIELD_W(ds_ptr, arg0, 0x1D0, var_r1);
                DS_FIELD_W(ds_ptr, arg0, 0x1D4, (void *) *var_r1);
                *var_r1                          = arg0 + 0x1D0;
                return;
            }
            DS_FIELD_W(ds_ptr, arg0, 0x1D0, NULL);
            DS_FIELD_W(ds_ptr, arg0, 0x1D4, NULL);
            return;
        case 0x20:
            func_0201511c();
            return;
    }
}
