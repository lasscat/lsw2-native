/* Converted from lsw2-cpp (func_020589cc) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x020589cc (124 bytes).
 * Names and types are inferred from the binary.
 */
void func_020589cc(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, u8 arg6) {
    switch (arg6) {
        case 0:
            game_save_get_byte_flag(DS_ADDR(data_02104d90), arg0);
            break;
        case 1:
            game_save_get_byte_flag(DS_ADDR(data_02104d90), arg0);
            break;
        case 2:
            game_save_get_byte_flag(DS_ADDR(data_02104d90), arg0);
            break;
        case 3:
            game_save_get_byte_flag(DS_ADDR(data_02104d90), arg0);
            break;
        case 4:
            game_save_get_byte_flag(DS_ADDR(data_02104d90), arg0);
            break;
        case 5:
            game_save_get_byte_flag(DS_ADDR(data_02104d90), arg0);
            break;
    }
}
