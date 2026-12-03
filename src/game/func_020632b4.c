/* Converted from lsw2-cpp (func_020632b4) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x020632b4 (112 bytes).
 * Names and types are inferred from the binary.
 */
void func_020632b4(s32 arg0, s32 arg1) {
    u8 *p;
    if ((s32) DS_FIELD_R(s32, DS_ADDR(data_02104364), 0x54) > 0) {
        *DS_FIELD_R(ds_ptr, DS_ADDR(data_02104364), 0x50) &= 0xFF >> (8 - DS_FIELD_R(s32, DS_ADDR(data_02104364), 0x54));
        DS_FIELD_W(ds_ptr, DS_ADDR(data_02104364), 0x50, (u8 *) (DS_FIELD_R(ds_ptr, DS_ADDR(data_02104364), 0x50) + 1));
        DS_FIELD_W(s32, DS_ADDR(data_02104364), 0x54, 0);
    }
    func_0205e6e0(DS_FIELD_R(ds_ptr, DS_ADDR(data_02104364), 0x50), arg0, arg1);
    p                                      = DS_FIELD_R(ds_ptr, DS_ADDR(data_02104364), 0x50);
    p                                      = p + arg1;
    DS_FIELD_W(ds_ptr, DS_ADDR(data_02104364), 0x50, p);
}
