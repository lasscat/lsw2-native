/* Converted from lsw2-cpp (func_02066c80) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_02066c80(ds_ptr dest_va, s32 arg1) {
    u8 *dest = (dest_va != 0u) ? DS_PTR(u8, dest_va) : NULL;
    s8 buf[0x20];
    s8 *p = buf;
    s32 len;
    u32 n;

    len = ds_sprintf(ds_host_to_va(p), DS_ADDR(data_020fe720), arg1);
    n   = func_020c93c8(len, 3);
    if (n == 0) {
        n = 3;
    }
    while (n-- != 0) {
        *dest++ = *p++;
        len     = len - 1;
    }
    if (len != 0) {
        do {
            len     = len - 3;
            *dest++ = DS_FIELD_R(u8, DS_ADDR(data_02104914), 1);
            *dest++ = *p++;
            *dest++ = *p++;
            *dest++ = *p++;
        } while (len != 0);
    }
    *dest = 0;
}
