/* Converted from lsw2-cpp (func_0200b10c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Variadic sibling of func_0200cad8/func_02001b08: arg1 is read back from the
 * register save area before the tail call into func_02010384.
 *
 * The state word (object +0x148 points at it, or 0) is copied to a stack slot;
 * bits 12..27 of it are compared against the u16 count at +0x1bc minus one.
 * Once the index reaches the last entry, bit 1 of the flags word at +8 is set
 * and bit 0 is cleared.
 */
typedef struct {
    s32 v;} UnkVal;

void func_0200b10c(ds_ptr arg0, s32 arg1, ...) {
    s32 v;
    s32 *vp;
    ds_ptr q;

    q  = DS_FIELD_R(ds_ptr, arg0, 0x148);
    vp = &v;
    if (q != 0) {
        v = DS_FIELD_R(s32, q, 0);
    } else {
        v = 0;
    }
    if (((*vp >> 12) & 0xffff) >= DS_FIELD_R(u16, arg0, 0x1bc) - 1) {
        DS_FIELD_W(u32, arg0, 8, (DS_FIELD_R(u32, arg0, 8) | 2) & ~1);
    }
    func_02010384(arg0, arg1);
}
