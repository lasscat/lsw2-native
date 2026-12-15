/* Converted from lsw2-cpp (func_02085d94) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x02085d94 (60 bytes).
 * Names and types are inferred from the binary.
 */
void game_save_init_slot_record(s32 arg0, ds_ptr arg1) {
    u32 i;

    DS_FIELD_W(u32, arg1, 0, 0x88CC44FFu);
    for (i = 0; i < 2U; i++) {
        DS_FIELD_W(u16, arg1, (i + 2u) * 2u, 0x64);
    }
    DS_FIELD_W(u8, arg1, 8, 0x4A);
    DS_FIELD_W(u8, arg1, 9, 0);
}
