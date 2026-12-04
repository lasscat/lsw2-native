/* Converted from lsw2-cpp (func_020aa8f0) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x020aa8f0 (44 bytes).
 * Names and types are inferred from the binary.
 */
ds_ptr func_020aa8f0(s32 arg0, s32 arg1, s32 arg2, s32 arg3, u8 arg4, u8 arg5) {
    ds_ptr p = func_020aa91c(arg0, arg1, arg2, arg3, arg4, arg5);
    DS_FIELD_W(s32, p, 0, arg1);
    return p;
}
