/* Converted from lsw2-cpp (func_02052f0c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

s32 game_save_write_backup(s32 arg0, s32 arg1, s32 arg2) {
    s32 var_r7;
    s32 var_r6;

    if (game_save_acquire_backup_lock() == 0) {
        return 0;
    }
    var_r6 = 2;
    do {
        var_r7 = CARDi_RequestStreamCommand(arg2, arg0, arg1, 0, 0, 0, 8, 0xA, 2) != 0;
    } while (var_r7 == 0 && var_r6-- > 0);
    game_save_release_backup_lock();
    return var_r7;
}
