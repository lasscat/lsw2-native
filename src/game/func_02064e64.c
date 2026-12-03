/* Converted from lsw2-cpp (func_02064e64) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Clears the 32-word "state" block of DS_ADDR(data_021045fc) and merges it into the
   matching 32-word block of DS_ADDR(data_021044fc) (one block per index, 0x80 bytes). */
void func_02064e64(s32 arg0) {
    s32 *flags = DS_ADDR(data_021044fc)[arg0 * 32];
    s32 *state = DS_ADDR(data_021045fc)[arg0 * 32];
    u32 i;

    for (i = 0; i < 32; i++) {
        flags[i] &= state[i];
        state[i] = -1;
    }
}
