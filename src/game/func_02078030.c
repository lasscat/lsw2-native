/* Converted from lsw2-cpp (func_02078030) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    u8 pad[0xC];} T3;

s32 func_02078030(s32 arg0, s32 arg1) {
    if (game_save_get_studs(DS_ADDR(data_02104d94) + (u32)DS_FIELD_R(u8, DS_ADDR(data_021027f8), 0x2A) * 0xC) >= arg1) {
        game_save_add_studs(DS_ADDR(data_02104d94) + (u32)DS_FIELD_R(u8, DS_ADDR(data_021027f8), 0x2A) * 0xC, 0 - arg1);
        game_audio_play_sfx(0x1A, 0);
        return 1;
    }
    game_audio_play_sfx(0xB7, 0);
    return 0;
}
