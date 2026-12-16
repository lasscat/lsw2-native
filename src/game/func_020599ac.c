/* Converted from lsw2-cpp (func_020599ac) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x020599ac (96 bytes).
 * Names and types are inferred from the binary.
 */
void func_020599ac(s32 arg0, ds_ptr arg1_va) {
    u8 *arg1 = (arg1_va != 0u) ? DS_PTR(u8, arg1_va) : NULL;
    u8 temp_r0;
    u8 *p;

    if (game_save_is_character_unlocked(DS_ADDR(data_02104d90), (s32)*arg1) != 0) {
        return;
    }
    p = DS_PTR(u8, DS_ADDR(data_020eedad));
    p += (u32)*arg1 * 0x14u;
    temp_r0 = *p;
    if (temp_r0 == 1u) {
        game_save_unlock_character(DS_ADDR(data_02104d90), (s32)*arg1);
        return;
    }
    if (temp_r0 == 0u) {
        game_save_set_character_purchasable(DS_ADDR(data_02104d90), (s32)*arg1);
        return;
    }
}
