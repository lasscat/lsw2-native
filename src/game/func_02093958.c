/* Converted from lsw2-cpp (func_02093958) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x02093958 (84 bytes).
 * Names and types are inferred from the binary.
 */
typedef struct {
    ds_ptr f0;
    ds_ptr f4;
    u8 pad[0x30];} Ent;

u16 func_02093958(s32 arg0, s32 arg1) {
    ds_ptr temp_r2;
    ds_ptr var_r3;
    u16 var_r0;
    ds_ptr base;

    base = (ds_ptr)((u32)DS_ADDR(data_021019f4) +
                    (u32)DS_GLOBAL(s32, data_027e02a4) * 0x38u);
    var_r3 = DS_FIELD_R(ds_ptr, base, 4);
    var_r0 = 0;
    if (var_r3 == 0) {
        return var_r0;
    }
    do {
        temp_r2 = DS_FIELD_R(ds_ptr, var_r3, 0);
        if (arg1 & DS_FIELD_R(u16, temp_r2, 0xC)) {
            var_r0 += 1;
        }
        var_r3 = DS_FIELD_R(ds_ptr, var_r3, 4);
    } while (var_r3 != 0);
    return var_r0;
}
