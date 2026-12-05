/* Converted from lsw2-cpp (func_0205e778) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Six globals form parallel word arrays indexed by arg0 << 5 (8 words / 32
 * bytes per entry). The baseline used DS_ADDR(sym)[arg0*8] on an integer; the
 * correct form is a byte-offset DS_FIELD access from the global's DS address.
 */

void func_0205e778(s32 arg0, s32 arg1, s32 arg2) {
    s32 t = arg2 - arg1;
    ds_ptr p = NNS_FndCreateExpHeapEx((ds_ptr) arg1, (u32) t, 2);
    u32 off = (u32) arg0 << 5;

    func_020c2b6c((ds_ptr)((u32) DS_ADDR(data_0210284c) + off), (s32) p, 4);
    NNS_FndSetAllocModeForExpHeap(p, 1);
    DS_FIELD_W(ds_ptr, DS_ADDR(data_02102848), off, p);
    DS_FIELD_W(s32, DS_ADDR(data_0210285c), off, arg1);
    DS_FIELD_W(s32, DS_ADDR(data_02102860), off, arg2);
    DS_FIELD_W(s32, DS_ADDR(data_02102864), off, t);
    DS_GLOBAL(s32, data_02102844) += 1;
}
