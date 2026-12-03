/*
 * Pure native C11 rewrite of func_0207c438 (0x0207c438, 16 B C++ this-adjusting thunk).
 *
 * ARM disassembly (_dsd_gap@main_253.s):
 *     ldr ip, =0xffffffd8   ; -0x28
 *     add r0, r0, ip
 *     b   func_0207c018
 */
#include "ds_compat.h"
#include "game_protos.h"

void func_0207c438(ds_ptr arg0, s32 arg1, s32 arg2) {
    func_0207c018(arg0 - 0x28u, arg1, arg2);
}
