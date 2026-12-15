/* Converted from lsw2-cpp (func_020631fc) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void game_save_begin_stream(s32 arg0) {
    u32 *state = DS_PTR(u32, DS_ADDR(data_02104364));
    u32 cur;
    u32 delta;
    u16 *obj;

    game_save_clear_buffer();
    cur       = state[8];
    delta     = *(u32 *) ((u8 *) state + 0x20) - state[8];
    state[20] = cur;
    state[21] = 0;
    state[22] = delta;
    state[23] = delta * 100 / 160;
    obj       = DS_PTR(u16, cur);
    obj[79]   = 0;
    obj[79]   = -func_02063510(cur, 0xa0);
}
