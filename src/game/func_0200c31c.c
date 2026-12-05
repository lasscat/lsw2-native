/* Converted from lsw2-cpp (func_0200c31c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x0200c31c (112 bytes).
 * Names and types are inferred from the binary.
 */

void func_0200c31c(s32 arg0, s32 arg1) {
    ds_ptr node;
    s32 base;

    base = arg0 + arg1 * 0x28;
    node = DS_FIELD_R(ds_ptr, DS_FIELD_R(ds_ptr, base, 0x1D0), 0xB4);
    while (node != 0) {
        ds_ptr t3 = DS_FIELD_R(ds_ptr, node, 0);
        ds_ptr t2 = DS_FIELD_R(ds_ptr, base, 0x1D0);
        if (DS_FIELD_R(s32, t3, 8) != DS_FIELD_R(s32, t2, 0xB8)) {
            return;
        }
        if (DS_FIELD_R(u16, t3, 0xC) != DS_FIELD_R(u16, DS_FIELD_R(ds_ptr, t2, 0x9C), 8)) {
            return;
        }
        func_0200c6d4((ds_ptr) arg0, DS_FIELD_R(s8, base, 0x1E1),
                      (ds_ptr) ((u32) t3 + 0x10));
        node = DS_FIELD_R(ds_ptr, node, 4);
    }
}
