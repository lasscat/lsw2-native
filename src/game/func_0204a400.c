/* Converted from lsw2-cpp (func_0204a400) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_0204a400(ds_ptr arg0, ds_ptr arg1, s32 arg2) {
    ds_ptr r6;
    ds_ptr r8;
    u32 r7;

    r6 = (ds_ptr)func_0207f478((s32)DS_FIELD_R(u8, arg0, 0xBu));
    r8 = DS_ADDR(data_020ed4ec) + (u32)arg2 * 13u;
    for (r7 = 0u; r7 < 13u; r7++, r8 += 1u) {
        u32 off;
        u8 mode;

        if (DS_FIELD_R(u8, r8, 0u) == 0u) {
            continue;
        }
        off = r7 << 3;
        mode = DS_FIELD_R(u8, r6 + off, 2u);
        if (mode == 0u) {
            u16 h1 = DS_FIELD_R(u16, arg0, 4u);
            u16 h0 = DS_FIELD_R(u16, r6 + off, 0u);
            if ((h1 & h0) != 0u) {
                func_0204a1d4(arg0, arg1, (s32)r7);
            }
        } else if (mode == 1u) {
            u16 h1 = DS_FIELD_R(u16, r6 + off, 0u);
            u16 h0 = DS_FIELD_R(u16, arg0, 0u);
            if (((u32)h1 & ~(u32)h0) == 0u) {
                func_0204a1d4(arg0, arg1, (s32)r7);
            }
        } else if (mode == 2u) {
            u16 btns;
            if ((DS_FIELD_R(u16, arg0, 0u) & 0x100u) == 0u) {
                continue;
            }
            if ((DS_FIELD_R(u16, arg0, 4u) & 0xF0u) == 0u) {
                continue;
            }
            if (func_0204a1d4(arg0, arg1, (s32)r7) == 0) {
                continue;
            }
            btns = DS_FIELD_R(u16, arg0, 4u);
            if ((btns & 0x40u) != 0u) {
                DS_FIELD_W(u8, arg0, 0xAu, 4u);
            } else if ((btns & 0x80u) != 0u) {
                DS_FIELD_W(u8, arg0, 0xAu, 0u);
            }
            btns = DS_FIELD_R(u16, arg0, 4u);
            if ((btns & 0x20u) != 0u) {
                DS_FIELD_W(u8, arg0, 0xAu, 6u);
            } else if ((btns & 0x10u) != 0u) {
                DS_FIELD_W(u8, arg0, 0xAu, 2u);
            }
        }
    }
}
