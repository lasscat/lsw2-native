/* Converted from lsw2-cpp (func_02081bf0) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_02081bf0(ds_ptr arg0, s32 arg1) {
    s32 v = DS_FIELD_R(s32, arg0, 0x124);

    if (v != 0) {
        if (v < 0) {
            v = -v;
        }
        if (v < 0x12) {
            DS_FIELD_W(s32, arg0, 0x12c, arg1);
        }
        return;
    }

    if (arg1 == -1) {
        s32 idx = DS_FIELD_R(s32, arg0, 0x108);

        if (DS_FIELD_R(s32, arg0, 0x10c + (u32)idx * 4) <= 0) {
            return;
        }
        func_02067c30(arg0 + 0x60);
        func_02067c30(arg0 + 0x68);
        DS_FIELD_W(s32, arg0, 0x10c + (u32)idx * 4,
                   DS_FIELD_R(s32, arg0, 0x10c + (u32)idx * 4) - 1);
        DS_FIELD_W(s32, arg0, 0x124, 0x25);
        func_02081eac(arg0, DS_FIELD_R(s32, arg0, 0x10c + (u32)idx * 4));
    } else if (arg1 == 1) {
        s32 idx = DS_FIELD_R(s32, arg0, 0x108);
        s32 lim;

        if (idx == 5) {
            lim = DS_FIELD_R(s32, arg0, 0x160);
        } else {
            /* data_020f020c is indexed by a byte (ldrb [r0, r1]). */
            lim = DS_FIELD_R(s32, arg0,
                (u32)DS_FIELD_R(u8, DS_ADDR(data_020f020c), idx) * 4 + 0x148);
        }
        if (lim <= 2 * (DS_FIELD_R(s32, arg0, 0x10c + (u32)idx * 4) + 3)) {
            return;
        }
        func_02067c30(arg0 + 0x60);
        func_02067c30(arg0 + 0x68);
        DS_FIELD_W(s32, arg0, 0x10c + (u32)idx * 4,
                   DS_FIELD_R(s32, arg0, 0x10c + (u32)idx * 4) + 1);
        DS_FIELD_W(s32, arg0, 0x124, -0x25);
        func_02081eac(arg0, DS_FIELD_R(s32, arg0, 0x10c + (u32)idx * 4) + 2);
    }
}
