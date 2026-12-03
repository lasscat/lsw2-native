/* Converted from lsw2-cpp (func_0209f8d4) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x0209f8d4 (116 bytes).
 * Names and types are inferred from the binary.
 */
void func_0209f8d4(ds_ptr arg0) {
    if (DS_FIELD_R(s32, arg0, 0xB4) != 0) {
        func_020612d4(DS_ADDR(data_027e03a0), DS_FIELD_R(u16, DS_FIELD_R(ds_ptr, arg0, 0x9C), 8), DS_FIELD_R(s32, arg0, 0xB8));
        DS_FIELD_W(s32, arg0, 0xB4, 0);
    }
    if (DS_FIELD_R(s32, arg0, 0xA0) != 0) {
        func_0205ab6c(DS_FIELD_R(u16, DS_FIELD_R(ds_ptr, arg0, 0x9C), 6));
        DS_FIELD_W(s32, arg0, 0xA0, 0);
    }
    DS_FIELD_W(ds_ptr, arg0, 0x9C, NULL);
    DS_FIELD_W(u16, arg0, 0xAE, 0xF5);
    DS_FIELD_W(u8, arg0, 0xB0, 0xFF);
    DS_FIELD_W(u8, arg0, 0xB1, 0);
}
