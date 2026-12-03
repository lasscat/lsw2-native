/* Converted from lsw2-cpp (func_020ab1a8) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x020ab1a8 (144 bytes).
 * Names and types are inferred from the binary.
 */
void func_020ab1a8(ds_ptr arg0) {
    void *temp_r0;

    temp_r0 = DS_FIELD_R(ds_ptr, arg0, 8);
    if ((temp_r0 != NULL) && (DS_FIELD_R(u8, temp_r0, 0xC) & 8)) {
        func_02064fb8(temp_r0);
    }
    func_020ab614(arg0, arg0 + 8);
    func_0205ab6c(DS_FIELD_R(u16, arg0, 0x10));
    if (DS_FIELD_R(u16, arg0, 0x12) != 0xFFFF) {
        func_0205ab6c(DS_FIELD_R(u16, arg0, 0x12));
        DS_FIELD_W(u16, arg0, 0x14, (u16) (DS_FIELD_R(u16, arg0, 0x14) & ~4));
    }
    func_020abc00(DS_ADDR(data_0210a07c), arg0);
    DS_FIELD_W(s32, arg0, 0, 0);
    DS_FIELD_W(s32, arg0, 4, 0);
    DS_FIELD_W(ds_ptr, arg0, 8, NULL);
    DS_FIELD_W(u16, arg0, 0x10, 0xFFFFU);
    DS_FIELD_W(u16, arg0, 0x12, 0xFFFFU);
    DS_FIELD_W(s32, arg0, 0xC, 0);
}
