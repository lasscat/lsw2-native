/* Converted from lsw2-cpp (func_0208bf74) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_0208bf74(ds_ptr arg0_va) {
    s32 i;
    ds_ptr p;

    for (i = 0; i < 4; i++) {
        p = DS_FIELD_R(ds_ptr, arg0_va, 0x54 + ((u32)i << 2));
        if (p != 0) {
            DS_FIELD_W(s32, p, 8, (s32)(DS_FIELD_R(s32, p, 8) & ~1));
        }
    }
    for (i = 0; i < 2; i++) {
        p = DS_FIELD_R(ds_ptr, arg0_va, 0x64 + ((u32)i << 2));
        if (p != 0) {
            DS_FIELD_W(s32, p, 8, (s32)(DS_FIELD_R(s32, p, 8) & ~1));
        }
    }
    func_0208c588((s32)((u32)arg0_va + 0x40), 0, (s32)((u32)arg0_va + 8));
    DS_FIELD_W(u32, arg0_va, 0x78, DS_FIELD_R(u32, arg0_va, 0x78) | 4);
}
