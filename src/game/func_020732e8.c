/* Converted from lsw2-cpp (func_020732e8) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_020732e8(ds_ptr arg0) {
    ds_ptr obj_va;
    s32 var_r0;
    u8 var_r1;

    func_020734b0(arg0);
    obj_va = DS_GLOBAL(ds_ptr, data_021092f4);
    if (DS_VCALL(obj_va, 0x1Cu, s32 (*)(ds_ptr), obj_va) == 0) {
        var_r0 = FX_Div((s32) ((u32) DS_FIELD_R(u16, arg0, 0xE0AA) << 0xC),
                        (s32) ((u32) DS_FIELD_R(s32, arg0, 0xA4) << 0xC));
    } else {
        var_r0 = FX_Div((s32) ((u32) DS_FIELD_R(u16, arg0, 0xE0AC) << 0xC),
                        (s32) ((u32) DS_FIELD_R(s32, arg0, 0xA4) << 0xC));
    }
    var_r1 = (u8) ((s32) (var_r0 * 0x15) >> 0xC);
    if ((u32) var_r1 >= 0x15U) {
        var_r1 = 0x14;
    }
    game_sprite_set_frame(DS_FIELD_R(s32, arg0, 0x94), var_r1);
    func_02072f94();
}
