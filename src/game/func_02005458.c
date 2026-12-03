/* Converted from lsw2-cpp (func_02005458) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x02005458 (188 bytes).
 * Names and types are inferred from the binary.
 */
void func_02005458(ds_ptr arg0, ds_ptr arg1) {
    s32 temp_r2;
    s32 temp_r1;
    s32 temp_r1_2;
    u16 temp_r0;
    s32 temp_r4;
    temp_r4 = DS_FIELD_R(u8, arg0, 0x5DA);
    if ((temp_r4 != 4) && (arg1 != NULL)) {
        temp_r2 = func_02093534(DS_ADDR(data_0210930c), arg1);
        if (temp_r2 != -1) {
            func_0209d08c(DS_FIELD_R(s32, DS_FIELD_R(ds_ptr, DS_ADDR(data_02106d90), 0xAD0), 0x10), (u8) temp_r4, temp_r2);
            return;
        }
        temp_r0 = DS_FIELD_R(u16, arg1, 0xC);
        if (temp_r0 == 0x10) {
            temp_r1 = DS_FIELD_R(s32, arg1, 0x1BC);
            if (temp_r1 >= 4) {
                return;
            }
            func_0209d08c(DS_FIELD_R(s32, DS_FIELD_R(ds_ptr, DS_ADDR(data_02106d90), 0xAD0), 0x10), (u8) temp_r4, (s8) temp_r1);
            return;
        }
        if (temp_r0 == 0x8000) {
            temp_r1_2 = DS_FIELD_R(s32, arg1, 0x1BC);
            if (temp_r1_2 >= 4) {
                return;
            }
            func_0209d08c(DS_FIELD_R(s32, DS_FIELD_R(ds_ptr, DS_ADDR(data_02106d90), 0xAD0), 0x10), (u8) temp_r4, (s8) temp_r1_2);
        }
    }
}
