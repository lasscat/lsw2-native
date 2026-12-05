/* Converted from lsw2-cpp (func_0205a868) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_0205a868(ds_ptr arg0) {
    s32 temp_r1 = DS_FIELD_R(s32, arg0, 0xC);
    ds_ptr src = DS_ADDR(data_020fe4f4);

    switch (temp_r1) {                              /* irregular */
        case 2: {
            s32 a = DS_FIELD_R(s32, src, 0x50);
            s32 b = DS_FIELD_R(s32, src, 0x54);
            s32 c = DS_FIELD_R(s32, src, 0x48);
            s32 d = DS_FIELD_R(s32, src, 0x4C);
            s32 e = DS_FIELD_R(s32, src, 0x40);
            s32 f = DS_FIELD_R(s32, src, 0x44);
            DS_FIELD_W(s32, arg0, 0x14, a);
            DS_FIELD_W(s32, arg0, 0x18, b);
            DS_FIELD_W(s32, arg0, 0x1C, c);
            DS_FIELD_W(s32, arg0, 0x20, d);
            DS_FIELD_W(s32, arg0, 0x24, e);
            DS_FIELD_W(s32, arg0, 0x28, f);
            return;
        }
        case 3: {
            s32 a = DS_FIELD_R(s32, src, 0x38);
            s32 b = DS_FIELD_R(s32, src, 0x3C);
            s32 c = DS_FIELD_R(s32, src, 0x30);
            s32 d = DS_FIELD_R(s32, src, 0x34);
            s32 e = DS_FIELD_R(s32, src, 0x28);
            s32 f = DS_FIELD_R(s32, src, 0x2C);
            DS_FIELD_W(s32, arg0, 0x14, a);
            DS_FIELD_W(s32, arg0, 0x18, b);
            DS_FIELD_W(s32, arg0, 0x1C, c);
            DS_FIELD_W(s32, arg0, 0x20, d);
            DS_FIELD_W(s32, arg0, 0x24, e);
            DS_FIELD_W(s32, arg0, 0x28, f);
            return;
        }
        case 7: {
            s32 a = DS_FIELD_R(s32, src, 0x20);
            s32 b = DS_FIELD_R(s32, src, 0x24);
            s32 c = DS_FIELD_R(s32, src, 0x18);
            s32 d = DS_FIELD_R(s32, src, 0x1C);
            s32 e = DS_FIELD_R(s32, src, 0x10);
            s32 f = DS_FIELD_R(s32, src, 0x14);
            DS_FIELD_W(s32, arg0, 0x14, a);
            DS_FIELD_W(s32, arg0, 0x18, b);
            DS_FIELD_W(s32, arg0, 0x1C, c);
            DS_FIELD_W(s32, arg0, 0x20, d);
            DS_FIELD_W(s32, arg0, 0x24, e);
            DS_FIELD_W(s32, arg0, 0x28, f);
            return;
        }
        default: {
            s32 a = DS_FIELD_R(s32, src, 0x8);
            s32 b = DS_FIELD_R(s32, src, 0xC);
            s32 c = DS_FIELD_R(s32, src, 0x0);
            s32 d = DS_FIELD_R(s32, src, 0x4);
            s32 e = DS_FIELD_R(s32, src, 0x58);
            s32 f = DS_FIELD_R(s32, src, 0x5C);
            DS_FIELD_W(s32, arg0, 0x14, a);
            DS_FIELD_W(s32, arg0, 0x18, b);
            DS_FIELD_W(s32, arg0, 0x1C, c);
            DS_FIELD_W(s32, arg0, 0x20, d);
            DS_FIELD_W(s32, arg0, 0x24, e);
            DS_FIELD_W(s32, arg0, 0x28, f);
            return;
        }
    }
}
