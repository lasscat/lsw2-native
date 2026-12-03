/* Converted from lsw2-cpp (clearDataAndInstructionCache) for lsw2-native (32-bit NDS Virtual
 * Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void clearDataAndInstructionCache(ds_ptr object, ds_ptr entry) {
    func_0201b28c(object, (s32)entry);
    IC_InvalidateRange(object, entry);
}
