/* Converted from lsw2-cpp (func_0206ce44) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_0206ce44(ds_ptr arg0) {
    DS_FIELD_W(s32, arg0, 0x78, 0x80);
    DS_FIELD_W(s32, arg0, 0x7C, 0x80);
    func_02067be4(arg0 + 0x4C, DS_FIELD_R(s32, arg0, 0x54), 0, (u8) DS_FIELD_R(s32, arg0, 0x78), 0,
                  (s32) (u8) DS_FIELD_R(s32, arg0, 0x7C), 0xFF);
    func_02067c30(arg0 + 0x4C);
    func_02053f44((ds_ptr)((u32)DS_ADDR(data_02101b78) + ((u32)DS_FIELD_R(s32, arg0, 0x54) << 5)), 0x2000);
    func_020540b4((ds_ptr)((u32)DS_ADDR(data_02101b78) + ((u32)DS_FIELD_R(s32, arg0, 0x54) << 5)), 0x3F,
                  ~(1 << DS_FIELD_R(s32, arg0, 0x58)) & 0x3F);
}
