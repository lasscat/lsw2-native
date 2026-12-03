/* Converted from lsw2-cpp (func_0203638c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x0203638c (36 bytes).
 * Names and types are inferred from the binary.
 */
void func_0203638c(ds_ptr object, s32 value, s32 index) {
    if (DS_FIELD_R(u8, object, 0x30) != 6) {
        return;
    }
    if (index == 0) {
        DS_FIELD_W(s32, object, 0x54, value);
        return;
    }
    if (index == 1) {
        DS_FIELD_W(s32, object, 0x58, value);
    }
}
