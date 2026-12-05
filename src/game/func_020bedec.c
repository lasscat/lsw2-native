/* Converted from lsw2-cpp (func_020bedec) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/*
 * Copies the three-word entry held at DS_ADDR(data_020ff9b4) into slot
 * a1[0x13] (12 bytes each) of the table at DS_ADDR(data_0210e9f4).  No copy
 * when that slot is already the source address.
 */
void func_020bedec(ds_ptr a0, ds_ptr a1_va) {
    u32    idx   = DS_FIELD_R(u32, a1_va, 0x4c);
    ds_ptr table = DS_ADDR(data_0210e9f4);
    ds_ptr src   = DS_ADDR(data_020ff9b4);
    ds_ptr dst   = (ds_ptr)((u32)table + idx * 0xc);

    if (dst != src) {
        DS_FIELD_W(s32, dst, 0x0, DS_FIELD_R(s32, src, 0x0));
        DS_FIELD_W(s32, dst, 0x4, DS_FIELD_R(s32, src, 0x4));
        DS_FIELD_W(s32, dst, 0x8, DS_FIELD_R(s32, src, 0x8));
    }
}
