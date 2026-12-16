/* Converted from lsw2-cpp (func_020ba7e0) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void game_card_halt_on_rom_mismatch(void) {
    u32 v;
    s32 r0;
    if (DS_FIELD_R(u32, DS_ADDR(data_027e02a8), 0) & 0x800) {
        MIi_LockCard();
        v = CARDi_ReadRomID();
        MIi_UnlockCard();
        if (v != DS_FIELD_R(u32, DS_ADDR(data_02101d7c), 0)) {
            r0 = 1;
            goto L1;
        }
    }
    r0 = 0;
L1:
    if (r0 != 0) {
        game_error_show_message(0);
        for (;;) {
        }
    }
}
