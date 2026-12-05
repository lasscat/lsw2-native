/* Converted from lsw2-cpp (func_02052df8) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

s32 func_02052df8(void) {
    s32 var_r4;

    var_r4 = 1;
    if (func_02052f9c() != 0) {
        if (CARD_IdentifyBackup(0x901) != 0 && CARD_IsAvailable() != 0) {
            ds_ptr mark = ds_stack_mark();
            ds_ptr buffer = ds_stack_alloc(sizeof(s32));
            if (CARDi_RequestStreamCommand(0, buffer, 1, 0, 0, 0, 6, 1, 0) == 1) {
                var_r4 = 0;
            }
            ds_stack_restore(mark);
        }
        func_02052fd8();
    }
    if (var_r4 == 0) {
        return 1;
    }
    return 0;
}
