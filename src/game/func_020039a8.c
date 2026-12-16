/* Converted from lsw2-cpp (func_020039a8) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x020039a8 (284 bytes).
 * Names and types are inferred from the binary.
 */
u8 func_020039a8(ds_ptr arg0) {
    u8 temp_r0;
    u8 temp_r0_2;
    u8 temp_r2;
    u8 var_r4;
    u16 id;

    temp_r0 = DS_FIELD_R(u8, arg0, 0x6F4);
    var_r4  = 0xA;
    if (temp_r0 != 0xA) {
        return temp_r0;
    }
    temp_r2 = DS_FIELD_R(u8, arg0, 0x6BB);
    if (((DS_FIELD_R(u16, DS_ADDR(data_020ef58a), (u32) temp_r2 * 0x18u) != 0xB) &&
         ((DS_FIELD_R(u16, arg0, 0x6EE) == DS_FIELD_R(u8, DS_ADDR(data_020eebbb), (u32) temp_r2 * 5u)) ||
          (game_save_is_extra_enabled(DS_ADDR(data_02104d90), 9) != 0) || (game_save_is_extra_enabled(DS_ADDR(data_02104d90), 8) != 0) ||
          (game_save_is_extra_enabled(DS_ADDR(data_02104d90), 7) != 0) || (game_save_is_extra_enabled(DS_ADDR(data_02104d90), 0x13) != 0))) ||
        ((temp_r0_2 = DS_FIELD_R(u8, arg0, 0x6BB), ((u32) temp_r0_2 >= 0x50U)) && ((u32) temp_r0_2 <= 0x53U))) {
        return (u8) DS_FIELD_R(u16, DS_ADDR(data_020ef58a), (u32) DS_FIELD_R(u8, arg0, 0x6BB) * 0x18u);
    }
    id = DS_FIELD_R(u16, arg0, 0x6EE);
    if (id != 0xFA) {
        var_r4 = DS_FIELD_R(u8, func_0208dad8((u32) id), 0x26);
    }
    if (var_r4 == 0xA) {
        id = DS_FIELD_R(u16, arg0, 0x6E8);
        if (id != 0xFA) {
            var_r4 = DS_FIELD_R(u8, func_0208dad8((u32) id), 0x20);
        }
    }
    return var_r4;
}
