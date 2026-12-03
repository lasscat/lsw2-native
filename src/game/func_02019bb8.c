/* Converted from lsw2-cpp (func_02019bb8) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_02019bb8(ds_ptr arg0) {
    if (!(DS_FIELD_R(s32, arg0, 8) & 8)) {
        return;
    }
    DS_FIELD_W(u16, arg0, 0xF2, (u16) (DS_FIELD_R(u16, arg0, 0xF2) + 1));
    if ((u32) DS_FIELD_R(u16, arg0, 0xF2) < (u32) DS_FIELD_R(u16, arg0, 0xEC)) {
        return;
    }
    DS_FIELD_W(u16, arg0, 0xF2, 0U);
    DS_FIELD_W(u16, arg0, 0xF0, (u16) (DS_FIELD_R(u16, arg0, 0xF0) + 1));
    if ((u32) DS_FIELD_R(u16, arg0, 0xF0) >= (u32) DS_FIELD_R(u16, arg0, 0xEE)) {
        DS_FIELD_W(u16, arg0, 0xF0, 0U);
    }
    func_0205a0bc(DS_FIELD_R(s32, arg0, 0xD4), DS_FIELD_R(u16, arg0, 0xF0));
}
