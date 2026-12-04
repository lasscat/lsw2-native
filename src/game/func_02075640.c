/* Converted from lsw2-cpp (func_02075640) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Global word array whose value is copied into the destination array.
 * The symbol holds the pair of words used by the two init helpers
 * (func_020755d8 copies word 0, func_02075640 copies word 1). */
/* Fills 16 bytes (4 words) at dst with the value of DS_ADDR(data_020fec64)[1] and
 * returns dst.  The byte count is turned into a word count with a division
 * by 4, which the compiler keeps as a runtime division (signed x / 4). */
ds_ptr func_02075640(ds_ptr dst) {
    s32 c;
    u32 *p;

    c = 16;
    c = c / 4;
    p = DS_PTR(u32, dst);
    while (c > 0) {
        *p = DS_FIELD_R(u32, DS_ADDR(data_020fec64), 4);
        p++;
        c--;
    }
    return dst;
}
