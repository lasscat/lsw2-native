/* Converted from lsw2-cpp (func_020adca4) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x020adca4 (212 bytes).
 * Names and types are inferred from the binary.
 */
void func_020adca4(s32 arg0) {
    ds_ptr var_r1;
    s32 temp_r5;
    s32 var_r2;
    s32 var_r6;
    ds_ptr var_r7;

    var_r7 = DS_ADDR(data_0210bf40);
    var_r6 = 0;
loop_1:
    if ((ds_memcmp(var_r7 + 4, arg0 + 4, 0xC) == 0) && (DS_FIELD_R(s32, var_r7, 0xC0) != 0)) {
        DS_FIELD_W(s32, DS_ADDR(data_0210c000), (u32)var_r6 * 0xC4u, 0x5A);
        func_020ad528(DS_ADDR(data_02100030));
        return;
    }
    var_r6 += 1;
    var_r7 += 0xC4;
    if (var_r6 >= 0x10) {
        var_r1 = DS_ADDR(data_0210bf40);
        var_r2 = 0;
    loop_6:
        if (DS_FIELD_R(s32, var_r1, 0xC0) == 0) {
            temp_r5 = var_r2 * 0xC4;
            ds_memcpy(DS_ADDR(data_0210bf40) + (u32)temp_r5, (ds_ptr)arg0, 0xC0);
            DS_FIELD_W(s32, DS_ADDR(data_0210c000), (u32)temp_r5, 0x5A);
        } else {
            var_r2 += 1;
            var_r1 += 0xC4;
            if (var_r2 < 0x10) {
                goto loop_6;
            }
        }
        func_020ad528(DS_ADDR(data_02100064));
        return;
    }
    goto loop_1;
}
