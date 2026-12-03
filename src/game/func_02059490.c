/* Converted from lsw2-cpp (func_02059490) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x02059490 (60 bytes).
 * Names and types are inferred from the binary.
 */

void func_02059490(s32 arg0, ds_ptr arg1) {
    void *p = func_02067080(arg0, DS_FIELD_R(u8, arg1, 1), DS_FIELD_R(u8, arg1, 2));
    if (p == NULL) {
        return;
    }
    if (DS_FIELD_R(u8, arg1, 0) != 0) {
        DS_FIELD_R(s32, p, 8) |= 0x800000;
        return;
    }
    DS_FIELD_R(s32, p, 8) &= ~0x800000;
}
