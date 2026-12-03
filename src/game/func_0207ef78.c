/* Converted from lsw2-cpp (func_0207ef78) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* func_0207ef78 (0x0207ef78, 0xf0 bytes)
 *
 * Returns the magnitude of the difference between the two values at +0x34
 * and +0x30, scaled down to the next power of ten: 1000000, 100000, 10000,
 * 1000, 100, 10 or 1 (0 for a difference of zero or less).
 */

s32 func_0207ef78(ds_ptr p) {
    s32 diff = DS_FIELD_R(s32, p, 0x34) - DS_FIELD_R(s32, p, 0x30);

    if (diff / 10000000 > 0) {
        return 1000000;
    }
    if (diff / 1000000 > 0) {
        return 100000;
    }
    if (diff / 100000 > 0) {
        return 10000;
    }
    if (diff / 10000 > 0) {
        return 1000;
    }
    if (diff / 1000 > 0) {
        return 100;
    }
    if (diff / 100 > 0) {
        return 10;
    }
    if (diff / 10 > 0) {
        return 10;
    }
    return diff > 0;
}
