/* Converted from lsw2-cpp (func_02052fd8) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void game_save_release_backup_lock(void) {
    CARD_UnlockBackup((u16) DS_GLOBAL(s32, data_02101b74));
    func_020ccf20((u16) DS_GLOBAL(s32, data_02101b74));
    func_020b8e18();
}
