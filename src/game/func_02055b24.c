/* Converted from lsw2-cpp (func_02055b24) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x02055b24 (64 bytes).
 * Names and types are inferred from the binary.
 */
void func_02055b24(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    s32 t = func_0205ab44(arg0);
    func_02055d34(t + arg1, arg2, arg3, (arg4 * 0x408) + DS_ADDR(data_02101efc));
}
