/* Converted from lsw2-cpp (func_0201cf04) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Searches an 8 entry table of object pointers for the entry whose u16 field
   at byte offset 0x180 equals the low byte of the key. Returns the index of
   the match, or 0xffff when there is none. */
s32 func_0201cf04(ds_ptr table_va, s32 key) {
    s32 *table = (table_va != 0u) ? DS_PTR(s32, table_va) : NULL;
    u32 i;
    u32 target = key & 0xff;
    for (i = 0; i < 8; i++) {
        ds_ptr p = (ds_ptr)table[i];
        if (p != 0 && target == DS_FIELD_R(u16, p, 0x180)) {
            return i;
        }
    }
    return 0xffff;
}
