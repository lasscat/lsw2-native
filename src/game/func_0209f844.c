/* Converted from lsw2-cpp (func_0209f844) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_0209f844(s32 arg0) {
    s32 temp_r1;
    s32 temp_r1_2;

    func_0209f8d4(arg0);
    temp_r1 = DS_FIELD_R(s32, arg0, 0x7C);
    if (temp_r1 != 0) {
        NNS_G3dRenderObjRemoveAnmObj(arg0 + 0x20, temp_r1);
        func_0209f2cc(arg0 + 0x7C);
    }
    if (((u32) (DS_FIELD_R(u16, arg0, 0xB2) << 0x1E) >> 0x1F) == 1) {
        DS_FIELD_W(s32, arg0, 0x7C, (s32) DS_FIELD_R(s32, arg0, 0x74));
        DS_FIELD_W(u16, arg0, 0x80, (u16) DS_FIELD_R(u16, arg0, 0x78));
        DS_FIELD_W(u16, arg0, 0x82, (u16) DS_FIELD_R(u16, arg0, 0x7A));
    } else {
        temp_r1_2 = DS_FIELD_R(s32, arg0, 0x74);
        if (temp_r1_2 != 0) {
            NNS_G3dRenderObjRemoveAnmObj(arg0 + 0x20, temp_r1_2);
            func_0209f2cc(arg0 + 0x74);
        }
    }
    DS_FIELD_W(u16, arg0, 0x7A, (u16) (DS_FIELD_R(u16, arg0, 0x7A) & ~1));
    DS_FIELD_W(u16, arg0, 0x7A, (u16) (DS_FIELD_R(u16, arg0, 0x7A) | 2));
}
