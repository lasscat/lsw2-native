/* Converted from lsw2-cpp (func_020ba798) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

s32 game_audio_read_archive(s32 arg0, s32 arg1) {
    if (func_020d2cbc(DS_ADDR(data_0210db88), arg0, arg1) < 0) {
        game_card_halt_on_rom_mismatch();
    }
    return arg0;
}
