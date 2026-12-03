/* Converted from lsw2-cpp (func_020a1664) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x020a1664 (72 bytes).
 * Names and types are inferred from the binary.
 */

void func_020a1664(ds_ptr arg0) {
    volatile u16 l4;
    volatile u16 l2;
    volatile u16 l0;
    volatile s32 lC;
    volatile s32 l8;
    u16 t;
    void *tp;

    tp                            = DS_FIELD_R(ds_ptr, arg0, 0x1D0);
    lC                            = DS_FIELD_R(s32, tp, 0xB8);
    l8                            = DS_FIELD_R(s32, tp, 0xB0);
    l4                            = func_020985d8();
    t                             = l4;
    DS_FIELD_W(u16, arg0, 0x36E, t);
    l2                            = t;
    l0                            = t;
    DS_FIELD_W(u16, arg0, 0x370, t);
}
