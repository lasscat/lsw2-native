/* Converted from lsw2-cpp (func_0205cfe8) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Scrolls the selection index stored at *counter within [lo, hi),
 * using the flags of entry `idx` of the 10-byte-entry table at `table`.
 * Entry index 4 is indirected through the byte at table + 0x2a. */
s32 func_0205cfe8(ds_ptr table, ds_ptr counter_va, s32 lo, s32 hi, s32 idx) {
    s32 *counter = (counter_va != 0u) ? DS_PTR(s32, counter_va) : NULL;
    u16 flags;
    s32 value;
    s32 wrapped;
    s32 result;

    if (idx == 4) {
        idx = *DS_PTR(u8, (u32) table + 0x2a);
    }
    flags = *DS_PTR(u16, (u32) table + (u32) idx * 10 + 4);

    result = 0;
    if (flags & 0x40) {
        value = *counter - 1;
        if (value < lo) {
            value = hi - 1;
        }
        *counter = value;
        result   = 1;
    } else if (flags & 0x80) {
        value   = *counter + 1;
        wrapped = lo;
        if (value != hi) {
            wrapped = value;
        }
        *counter = wrapped;
        result   = 1;
    }
    return result;
}
