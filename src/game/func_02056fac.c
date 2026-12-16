/* Converted from lsw2-cpp (func_02056fac) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x02056fac (184 bytes).
 * Names and types are inferred from the binary.
 */
void func_02056fac(void) {
    s32 var_r5;

    for (var_r5 = 0; var_r5 < 3; var_r5++) {
        if (game_save_is_character_unlocked(DS_ADDR(data_02104d90), var_r5 + 0x49) != 0) {
            game_state_request_transition(DS_ADDR(data_02102900), 0x1F, 0, 0, 0, 0);
            game_state_request_transition(DS_ADDR(data_02102900), 0xB, 1, 0, 0, 0);
            return;
        }
    }
    game_state_request_transition(DS_ADDR(data_02102900), 9, 0, 0, 0, 0);
    game_state_request_transition(DS_ADDR(data_02102900), 0xA, 1, 0, 0, 0);
}
