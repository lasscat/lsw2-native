/* Converted from lsw2-cpp (func_0204f734) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Q12 fixed point: the scale is (a2->f10 * a3->f30 + 0x800) >> 12. */
void func_0204f734(s32 a0, s32 a1, s32 a2, s32 a3) {
    s64 p = (s64) DS_FIELD_R(s32, (ds_ptr) a2, 0x10) * DS_FIELD_R(s32, (ds_ptr) a3, 0x30);
    s64 q = p + 0x800;

    func_0204f760(a0, (s32) ((u64) q >> 12));
}
