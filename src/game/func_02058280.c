/* Converted from lsw2-cpp (func_02058280) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x02058280 (96 bytes).
 * Names and types are inferred from the binary.
 *
 * The original binary stores the shifted nibble into a 4-byte stack slot
 * (str r2, [sp]) immediately before the call and never reads it back, so the
 * slot has no observable effect. The 4th argument of func_0202d9ac cannot be
 * the source of that store: every available mwccarm version passes argument
 * 4 in r3.
 */

void func_02058280(s32 arg0, ds_ptr arg1_va) {
    s32 a;
    s32 b;
    u32 v;

    a = func_02067080(arg0, DS_FIELD_R(u8, arg1_va, 0x0),
                      DS_FIELD_R(u8, arg1_va, 0x1));
    b = func_02067080(arg0, DS_FIELD_R(u8, arg1_va, 0x2),
                      DS_FIELD_R(u8, arg1_va, 0x3));
    if (a != 0 && b != 0) {
        v = (u32)DS_FIELD_R(u8, arg1_va, 0x4) << 0xC;
        func_0202d9ac(a, b, (s32)v);
    }
}
