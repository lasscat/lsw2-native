/* Converted from lsw2-cpp (func_0208345c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Initialises a 0x38 byte object and returns it.
 *
 *   +0x00 : pointer to the class table stored in DS_ADDR(data_020ff380)
 *   +0x04 : three words copied from a2
 *   +0x10 : three words copied from a3
 *   +0x1c : one byte taken from a1
 *   +0x20 : six bytes, three (0xff, 0x00) pairs
 */
s32 func_0208345c(ds_ptr a0_va, s32 a1, ds_ptr a2_va, ds_ptr a3_va) {
    u8 *a0 = (a0_va != 0u) ? DS_PTR(u8, a0_va) : NULL;
    s32 *a2 = (a2_va != 0u) ? DS_PTR(s32, a2_va) : NULL;
    s32 *a3 = (a3_va != 0u) ? DS_PTR(s32, a3_va) : NULL;
    u8 *p = a0 + 0x20;

    *(u32 *) a0          = (u32) DS_ADDR(data_020ff380);
    *(u32 *) (a0 + 4)    = a2[0];
    *(u32 *) (a0 + 8)    = a2[1];
    *(u32 *) (a0 + 0xc)  = a2[2];
    *(u32 *) (a0 + 0x10) = a3[0];
    *(u32 *) (a0 + 0x14) = a3[1];
    *(u32 *) (a0 + 0x18) = a3[2];
    a0[0x1c]             = (u8) a1;

    do {
        *p++ = 0xff;
        *p++ = 0x00;
    } while (p < a0 + 0x26);

    return (s32) a0_va;
}
