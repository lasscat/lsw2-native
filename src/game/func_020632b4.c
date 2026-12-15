/* Converted from lsw2-cpp (func_020632b4) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* data_02104364 (0x02104364) holds a byte-writer pointer at +0x50 and a bit
 * count at +0x54. Both are plain 32-bit DS values; the writer is a ds_ptr whose
 * +0 byte is masked, then advanced past the written byte(s).
 */

void game_save_stream_write(s32 arg0, s32 arg1) {
    s32 count;
    ds_ptr p_va;

    count = DS_FIELD_R(s32, DS_ADDR(data_02104364), 0x54);
    if (count > 0) {
        p_va = DS_FIELD_R(ds_ptr, DS_ADDR(data_02104364), 0x50);
        DS_FIELD_W(u8, p_va, 0, (u8) (DS_FIELD_R(u8, p_va, 0) & (0xFFu >> ((u32) 8u - (u32) count))));
        DS_FIELD_W(ds_ptr, DS_ADDR(data_02104364), 0x50, (ds_ptr)((u32) p_va + 1u));
        DS_FIELD_W(s32, DS_ADDR(data_02104364), 0x54, 0);
    }
    func_0205e6e0((s32) DS_FIELD_R(ds_ptr, DS_ADDR(data_02104364), 0x50), arg0, arg1);
    DS_FIELD_W(ds_ptr, DS_ADDR(data_02104364), 0x50,
               (ds_ptr)((u32) DS_FIELD_R(ds_ptr, DS_ADDR(data_02104364), 0x50) + (u32) arg1));
}
