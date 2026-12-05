/* Converted from lsw2-cpp (func_02063868) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_02063868(s32 arg0, u32 arg1) {
    ds_ptr temp_r3;

    temp_r3 = (ds_ptr)((u32)arg1 * 0xAu + ((u32)arg0 * 0x32u + (u32)DS_ADDR(data_021043c4)));
    switch (arg1) {
        return;
        case 0:
            func_02053fc0(DS_ADDR(data_02101b78) + ((u32)arg0 << 5), (s16)DS_FIELD_R(s16, temp_r3, 2) >> 8);
            return;
        case 1:
            func_0205401c(DS_ADDR(data_02101b78) + ((u32)arg0 << 5), (s16)DS_FIELD_R(s16, temp_r3, 2) >> 8);
            return;
        case 2:
            func_02054080(DS_ADDR(data_02101b78) + ((u32)arg0 << 5), (s16)DS_FIELD_R(s16, temp_r3, 2) >> 8,
                          0x10 - ((s16)DS_FIELD_R(s16, temp_r3, 2) >> 8));
            return;
        case 3:
            func_02054080(DS_ADDR(data_02101b78) + ((u32)arg0 << 5), (s16)DS_FIELD_R(s16, temp_r3, 2) >> 8,
                          (s32)DS_FIELD_R(u16, DS_ADDR(data_02101b86), ((u32)arg0 << 5)) >> 8);
            return;
        case 4:
            func_02054080(DS_ADDR(data_02101b78) + ((u32)arg0 << 5),
                          (s32)(u8)DS_FIELD_R(u16, DS_ADDR(data_02101b86), ((u32)arg0 << 5)), (s16)DS_FIELD_R(s16, temp_r3, 2) >> 8);
            return;
    }
}
