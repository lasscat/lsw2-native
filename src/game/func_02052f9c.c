/* Converted from lsw2-cpp (func_02052f9c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

s32 game_save_acquire_backup_lock(void) {
    s32 temp_r0;

    func_020b8df0();
    temp_r0       = func_020ccec8();
    DS_GLOBAL(s32, data_02101b74) = temp_r0;
    if (temp_r0 == -3) {
        return 0;
    }
    CARD_LockBackup((u16) temp_r0);
    return 1;
}
