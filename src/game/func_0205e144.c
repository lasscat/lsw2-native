/* Converted from lsw2-cpp (func_0205e144) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* All pointers here are 32-bit DS addresses. The element at arg0[arg1+1] is a
 * list head; its nodes are 0xC bytes apart and each node's +0x4 link is rewritten
 * to (i*0xC + head) while scanning count = arg2-1 entries.
 */

void func_0205e144(ds_ptr arg0, s32 arg1, s32 arg2) {
    u32 count;
    ds_ptr head_va;
    u32 i;
    ds_ptr p;

    count = (u32)(arg2 - 1);
    head_va = DS_FIELD_R(ds_ptr, arg0, (u32)(arg1 + 1) * 4u);
    i = 0;
    if (count != 0) {
        p = head_va;
        do {
            i += 1;
            DS_FIELD_W(ds_ptr, p, 4, (ds_ptr)((u32)i * 0xCu + (u32)head_va));
            p = (ds_ptr)((u32)p + 0xCu);
        } while (i < count);
    }
    DS_FIELD_W(ds_ptr, (ds_ptr)((u32)head_va + (u32)arg2 * 0xCu - 8u), 0,
               DS_FIELD_R(ds_ptr, arg0, 0x18));
    DS_FIELD_W(ds_ptr, arg0, 0x18, head_va);
    DS_FIELD_W(u16, arg0, 0x1E, (u16) (DS_FIELD_R(u16, arg0, 0x1E) + arg2));
}
