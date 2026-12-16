/* Converted from lsw2-cpp (func_0206b628) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x0206b628 (204 bytes).
 * DS_GLOBAL(s32, data_02104364) is a shared state block; bytes 9 and 0xa hold two volume
 * level bytes.  The function nudges one of them up or down and reports
 * whether the level changed.
 */

s32 func_0206b628(ds_ptr arg0, s32 arg1, s32 arg2) {
    s32 mode    = DS_FIELD_R(s32, arg0, 0x18);
    s32 v       = DS_FIELD_R(u8, DS_ADDR(data_02104364), 0xa);
    s32 changed = 0;

    if (mode == 1) {
        v = DS_FIELD_R(u8, DS_ADDR(data_02104364), 0x9);
    }
    if (arg1 != 0) {
        if (v != 0) {
            game_audio_play_sfx(0xb6, 0);
            if (arg2 == 0) {
                v = v - 1;
            } else {
                v = 0;
            }
            changed = 1;
        }
    } else {
        if (v < 0x7f) {
            game_audio_play_sfx(0xb6, 0);
            if (arg2 == 0) {
                v = v + 1;
            } else {
                v = 0x7f;
            }
            changed = 1;
        }
    }
    if (DS_FIELD_R(s32, arg0, 0x18) == 0) {
        if (DS_FIELD_R(u8, DS_ADDR(data_02104364), 0xa) != (u8) v) {
            DS_FIELD_W(u8, DS_ADDR(data_02104364), 0xa, (u8) v);
            func_020b8f48((u8) v);
        }
    } else {
        if (DS_FIELD_R(u8, DS_ADDR(data_02104364), 0x9) != (u8) v) {
            DS_FIELD_W(u8, DS_ADDR(data_02104364), 0x9, (u8) v);
            func_020b8f20((u8) v);
        }
    }
    return changed;
}
