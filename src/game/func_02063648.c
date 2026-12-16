/* Converted from lsw2-cpp (func_02063648) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x02063648 (56 bytes).
 * Names and types are inferred from the binary.
 */
s32 game_save_write_blocks(s32 arg0, s32 arg1, s32 arg2) {
    s32 r;
    DS_GLOBAL(s32, data_027e02a8) |= 0x100;
    r = game_save_write_backup(arg0 * 0x10, arg1 * 0x10, arg2);
    DS_GLOBAL(s32, data_027e02a8) &= ~0x100;
    return r;
}
