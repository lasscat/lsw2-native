/* Converted from lsw2-cpp (func_02064dec) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_02064dec(u32 a0, u32 a1, u32 a2) {
    s32 end;
    s32 mask;
    u8 byte;

    if (a0 == 0xffff) {
        return;
    }
    end = a0 + a1;
    if (a0 >= end) {
        return;
    }
    do {
        u32 idx = a0 >> 3;
        u32 bit = a0 & 7;
        if (bit == 0 && end - a0 >= 8) {
            mask = 0xff;
            a0 += 8;
        } else {
            mask = 1u << bit;
            a0 += 1;
        }
        byte = DS_FIELD_R(u8, DS_ADDR(data_021045fc), (a2 << 7) + idx);
        DS_FIELD_W(u8, DS_ADDR(data_021045fc), (a2 << 7) + idx, byte & ~mask);
    } while (a0 < end);
}
