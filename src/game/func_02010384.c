/* Converted from lsw2-cpp (func_02010384) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    s32 v;} UnkVal;

void func_02010384(ds_ptr arg0, s32 arg1, ...) {
    s32 v;

    if ((DS_FIELD_R(u32, arg0, 8) & 0x4000001) == 1) {
        func_020104d0(arg0);
    }
    if (DS_FIELD_R(u16, arg0, 0x1A8) & 0x20) {
        v                            = DS_FIELD_R(u8, arg0, 0x1B0) - 1;
        DS_FIELD_W(u8, arg0, 0x1B0, v);
        if ((v & 0xff) == 0) {
            func_02010954(arg0);
        }
    }
    func_01ffad38(arg0 + 0xD4, arg1, arg0);
    func_02010460(arg0);
    func_02010af0(arg0);
    if (DS_FIELD_R(u16, arg0, 0x1A8) & 0x200) {
        func_02055128(DS_ADDR(data_021094ac), arg0);
        DS_FIELD_W(u16, arg0, 0x1A8, DS_FIELD_R(u16, arg0, 0x1A8) & ~0x200);
    }
    func_02017bcc(arg0, arg1);
    if (DS_FIELD_R(u16, arg0, 0x1A8) & 4) {
        func_020105fc(arg0);
    }
}
