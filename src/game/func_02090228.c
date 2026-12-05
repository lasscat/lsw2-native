/* Converted from lsw2-cpp (func_02090228) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Entries are 0x24 bytes apart from arg0; each entry's +0 word is a 32-bit DS
 * address of an object whose +0x8 word has bit 0 set/cleared according to the
 * flag word at arg0+0x3CC. All are plain ds_ptr slots.
 */

void func_02090228(ds_ptr arg0) {
    u32 i;
    u32 word;

    for (i = 0; i < DS_FIELD_R(u32, arg0, 0x3C8); i++) {
        ds_ptr entry_va = (ds_ptr)((u32) arg0 + (u32) i * 0x24u);
        ds_ptr obj_va = DS_FIELD_R(ds_ptr, entry_va, 0);
        word = DS_FIELD_R(u32, obj_va, 8);
        if (DS_FIELD_R(u32, arg0, 0x3CC) & (1u << i)) {
            word |= 1u;
        } else {
            word &= ~1u;
        }
        DS_FIELD_W(u32, obj_va, 8, word);
    }
    func_020902a0(arg0, DS_ADDR(data_021019f4), 1);
    func_020902a0(arg0, (ds_ptr)((u32) arg0 + 0x390u), 0);
}
