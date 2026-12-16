/* Converted from lsw2-cpp (func_0206dd60) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_0206dd60(void) {
    func_0206ae4c(DS_FIELD_R(s32, DS_ADDR(data_02106d90), 0xAD4));
    func_0208d458(DS_ADDR(data_021093a0));
    func_02053f80(DS_ADDR(data_02101b98));
    func_02053ee8(DS_ADDR(data_02101b98), 0, 0);
    func_02053d90(DS_ADDR(data_02101b98));
    DS_FIELD_W(s32, DS_ADDR(data_02104d18), 0, GX_GetBankForSubBG());
    func_020ca724();
    DS_MMIO_W32(0x04000064u, 0x80360808);
    func_020ce878();
    func_020ce878();
    func_02053f24(DS_ADDR(data_02101b78), 5);
    game_display_clear_control_bits(DS_ADDR(data_02101b78), 0x200);
    func_02053f44(DS_ADDR(data_02101b78), 0x400);
    func_02053d90(DS_ADDR(data_02101b78));
    DS_FIELD_W(s32, DS_ADDR(data_02104d18), 4, GX_GetBankForBG());
    GX_SetBankForBG(4);
    DS_MMIO_W16(0x0400000Cu, (DS_MMIO_R16(0x0400000Cu) & 0x43) | 0x6284);
    DS_MMIO_W16(0x0400000Cu, (DS_MMIO_R16(0x0400000Cu) & ~3) | 2);
}
