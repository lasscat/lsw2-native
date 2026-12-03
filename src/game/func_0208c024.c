/* Converted from lsw2-cpp (func_0208c024) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x0208c024 (156 bytes).
 * Names and types are inferred from the binary.
 */
void func_0208c024(ds_ptr arg0, s32 arg1, s8 arg2, s8 arg3) {
    DS_FIELD_W(u8, arg0, 0x88, 0xFF);
    if (arg1 != 0x10) {
        if (arg1 == 0x54) {
            DS_FIELD_W(s32, arg0, 0x78, (s32) (DS_FIELD_R(s32, arg0, 0x78) | 0x20));
            DS_FIELD_W(s8, arg0, 0x86, arg2);
            DS_FIELD_W(s8, arg0, 0x87, arg3);
            DS_FIELD_W(s32, arg0, 0x7C, (s32) DS_FIELD_R(s32, DS_ADDR(data_02108d90), 0x4C8));
        }
    } else {
        DS_FIELD_W(s32, arg0, 0x78, (s32) (DS_FIELD_R(s32, arg0, 0x78) | 0x40));
        DS_FIELD_W(s8, arg0, 0x86, arg2);
        DS_FIELD_W(s8, arg0, 0x87, arg3);
    }
    if (arg1 == 0x64) {
        return;
    }
    func_0208b54c(arg0, 0);
    func_0208b76c(arg0, arg1, 1);
    if (arg1 != 0x54) {
        return;
    }
    func_0208c0c0(arg0, 1);
}
