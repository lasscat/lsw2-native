/*
 * Pure native C11 conversion of func_02007f24 (0x02007f24, Fx::Fx(double)).
 * ARM disassembly (func_02007f24.s):
 *   Clears *out_va to 0, multiplies IEEE-754 double `val` by 4096.0 (0x40b00000_00000000),
 *   truncates to signed 32-bit integer (_dfix), and stores the Q19.12 result to *out_va.
 */
#include "ds_compat.h"
#include "game_protos.h"

void func_02007f24(ds_ptr out_va, f64 val) {
    DS_FIELD_W(s32, out_va, 0, 0);
    DS_FIELD_W(s32, out_va, 0, (s32)(4096.0 * val));
}
