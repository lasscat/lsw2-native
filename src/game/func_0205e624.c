/* Converted from lsw2-cpp (func_0205e624) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Fills 'size' bytes at 'dst' with the low byte of 'value'.
 * Fully aligned ranges go through MIi_CpuClearFast; otherwise the range is
 * split into a head of bytes, a run of words and a tail of bytes. */
ds_ptr func_0205e624(ds_ptr dst, u32 value, u32 size) {
    s32 fill;
    ds_ptr p;
    u32 i;
    u32 head;

    fill = value;
    fill |= fill << 8;
    fill |= fill << 16;

    if (((dst & 3) == 0) && ((size & 3) == 0)) {
        MIi_CpuClearFast(fill, dst, size);
    } else {
        p    = dst;
        head = 4 - (p & 3);
        if (head != 4) {
            if (size < head) {
                head = size;
            }
            for (i = 0; i < head; i++) {
                DS_PTR(u8, p)[i] = (u8) value;
            }
            size -= i;
            p += i;
        }
        {
            u32 words = size >> 2;

            for (i = 0; i < words; i++) {
                DS_PTR(u32, p)[i] = (u32) fill;
            }
            p += i << 2;
            size &= 3;
        }
        for (i = 0; i < size; i++) {
            DS_PTR(u8, p)[i] = (u8) value;
        }
    }
    return dst;
}
