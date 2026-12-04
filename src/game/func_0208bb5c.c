/* Converted from lsw2-cpp (func_0208bb5c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x0208bb5c (124 bytes).
 * Names and types are inferred from the binary.
 */
void func_0208bb5c(ds_ptr arg0, s32 arg1) {
    s32 temp_r5;
    s32 temp_r5_2;

    if (DS_FIELD_R(s32, arg0, 0x78) & 0x14) {
        return;
    }
    temp_r5 = arg1 * 0x18;
    func_0205a3e8(DS_FIELD_R(s32, DS_FIELD_R(ds_ptr, arg0, 0x58), 0xD4), DS_ADDR(data_020ef57c) + temp_r5 + 8, 0);
    temp_r5_2 = DS_FIELD_R(s32, DS_FIELD_R(ds_ptr, arg0, 0x58), 0xD8);
    func_0205aa74(temp_r5_2, func_0205ab44(*DS_PTR(u16, DS_ADDR(data_020ef588) + temp_r5)));
    func_0205aa40(DS_FIELD_R(s32, DS_FIELD_R(ds_ptr, arg0, 0x58), 0xD8));
    func_0205a060(DS_FIELD_R(s32, DS_FIELD_R(ds_ptr, arg0, 0x58), 0xD4));
}
