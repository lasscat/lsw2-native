/* Converted from lsw2-cpp (func_020755d8) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Global word whose value is copied into the destination array. */
/* Fills 16 bytes (4 words) at dst with the value of DS_GLOBAL(u32, data_020fec64) and
 * returns dst.  The byte count is turned into a word count with a division
 * by 4, which the compiler keeps as a runtime division (signed x / 4). */
ds_ptr func_020755d8(ds_ptr dst) {
    s32 c;
    u32 *p;

    c = 16;
    c = c / 4;
    p = DS_PTR(u32, dst);
    while (c > 0) {
        *p = DS_GLOBAL(u32, data_020fec64);
        p++;
        c--;
    }
    return dst;
}
