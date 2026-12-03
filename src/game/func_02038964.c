/* Converted from lsw2-cpp (func_02038964) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x02038964 (176 bytes).
 * Names and types are inferred from the binary.
 */
void func_02038964(ds_ptr arg0) {
    void *temp_r0;
    void *temp_r0_2;
    void *temp_r1;
    void *temp_r2;

    DS_FIELD_W(s8, arg0, 0xD, 0);
    temp_r0                    = DS_FIELD_R(ds_ptr, arg0, 4);
    temp_r2                    = temp_r0 + 0x60;
    if (temp_r2 != DS_ADDR(data_020ff9b4)) {
        DS_FIELD_W(s32, temp_r2, 0, (s32) DS_FIELD_R(s32, DS_ADDR(data_020ff9b4), 0));
        DS_FIELD_W(s32, temp_r2, 4, (s32) DS_FIELD_R(s32, DS_ADDR(data_020ff9b4), 4));
        DS_FIELD_W(s32, temp_r2, 8, (s32) DS_FIELD_R(s32, DS_ADDR(data_020ff9b4), 8));
    }
    DS_FIELD_W(s8, DS_FIELD_R(ds_ptr, arg0, 4), 0x1AD, 1);
    temp_r1                                             = DS_FIELD_R(ds_ptr, arg0, 0x10);
    if (DS_FIELD_R(u16, temp_r1, 0xC) != 4) {
        return;
    }
    if (DS_FIELD_R(u16, temp_r1, 0x212) != 0x129) {
        return;
    }
    temp_r0_2 = func_020931b0(DS_ADDR(data_0210930c), 0x37);
    if (temp_r0_2 != NULL) {
        DS_FIELD_W(ds_ptr, temp_r0_2, 0x6AC, (void *) DS_FIELD_R(ds_ptr, arg0, 0x10));
    }
    DS_FIELD_W(s8, DS_FIELD_R(ds_ptr, arg0, 4), 0x6BA, 0);
    DS_FIELD_W(s8, DS_FIELD_R(ds_ptr, arg0, 4), 0x1AD, 0);
    DS_FIELD_W(u8, arg0, 0xC, (u8) (DS_FIELD_R(u8, arg0, 0xC) | 1));
}
