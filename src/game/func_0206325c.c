/* Converted from lsw2-cpp (func_0206325c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Updates the timing block in DS_ADDR(data_02104364):
 *   [0x58] = delta of the two counters ([0x50] - [0x20])
 *   [0x5c] = that delta scaled by 100/160
 * and rewrites the last halfword of the object at [0x20] with the negated
 * sum of its 80 halfwords (the value is zeroed before the sum is taken).
 */
void game_save_finalize_stream(ds_ptr self) {
    ds_ptr state = DS_ADDR(data_02104364);
    ds_ptr obj   = DS_FIELD_R(ds_ptr, state, 0x20);
    u32 delta    = DS_FIELD_R(u32, state, 0x50) - obj;

    DS_UNUSED(self);
    DS_FIELD_W(u32, state, 0x58, delta);
    DS_FIELD_W(u32, state, 0x5c, (delta * 100u) / 160u);
    DS_FIELD_W(u16, obj, 0x9e, 0u);
    DS_FIELD_W(u16, obj, 0x9e, (u16) (0u - (u32) func_02063510(obj, 0xA0u)));
}
