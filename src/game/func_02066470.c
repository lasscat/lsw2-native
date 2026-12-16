/* Converted from lsw2-cpp (func_02066470) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x02066470 (204 bytes).
 * The string returned by func_02066708 is scanned for "@<digit>" markers;
 * each marker is replaced in place by the matching 64 byte entry of
 * DS_GLOBAL(s32, data_021046fc), shifting the remainder of the string to the right.
 */

ds_ptr func_02066470(s32 arg0, s32 arg1) {
    s32 i = 0;
    ds_ptr s = game_text_decode_string(arg1);
    ds_ptr f;

    f = ds_strchr(s, '@');
    if (f == 0) {
        return s;
    }
    for (; DS_PTR(u8, s)[i] != 0;) {
        u8 c = DS_PTR(u8, s)[i];
        if (c == '@') {
            ds_ptr e = (ds_ptr)((u32)DS_ADDR(data_021046fc) + ((u32)(DS_PTR(u8, s)[i + 1] - '1') << 6));
            s32 len = func_020e0db0(e);
            s32 len2;
            i += 2;
            len2 = func_020e0db0(s + (u32)i);
            func_020de878(s + (u32)(i + len - 2), s + (u32)i, (u32)(len2 + 1));
            ds_memcpy(s + (u32)(i - 2), e, (u32)len);
            i += len - 2;
        } else {
            if (c >= 0xf0) {
                i++;
            }
            i++;
        }
    }
    return s;
}
