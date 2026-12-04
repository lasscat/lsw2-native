/* Converted from lsw2-cpp (func_02087088) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x02087088 (72 bytes).
 * Names and types are inferred from the binary.
 */
void func_02087088(ds_ptr self) {
    u32 var_r3;
    ds_ptr temp_r1;
    DS_UNUSED(self);

    var_r3 = 0u;
    DS_FIELD_W(s32, DS_ADDR(data_02104d84), 0xC,
               (s32)((DS_FIELD_R(u32, DS_ADDR(data_02104d84), 0xC) & ~1u) | 1u));
    do {
        temp_r1 = DS_FIELD_R(ds_ptr, DS_ADDR(data_0210930c), (0x13u + var_r3) * 4u);
        var_r3 += 1u;
        if (temp_r1 != 0u) {
            DS_FIELD_W(s8, temp_r1, 0x5D6, 1);
        }
    } while (var_r3 < 4u);
}
