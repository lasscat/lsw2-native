/* Converted from lsw2-cpp (func_0206d06c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x0206d06c (60 bytes).
 * Names and types are inferred from the binary.
 */

void func_0206d06c(ds_ptr arg0) {
    u16 temp_r0;

    temp_r0 = DS_FIELD_R(u16, arg0, 0x886);
    if (temp_r0 == 0) {
        game_audio_play_sfx(0xB5, 0);
        return;
    }
    if (temp_r0 != 1) {
        return;
    }
    game_audio_play_sfx(0xB4, 0);
}
