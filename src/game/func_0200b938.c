/* Converted from lsw2-cpp (func_0200b938) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_0200b938(s32 arg0, s32 arg1) {
    DS_FIELD_W(u8, arg0, 1, (u8) ((DS_FIELD_R(u8, arg0, 1) & ~0x7F) | ((u8) arg1 & 0x7F)));
    switch (arg1) {                                 /* irregular */
        case 1:
        case 2:
            DS_FIELD_W(s8, arg0, 0, 0xF);
            DS_FIELD_W(u8, arg0, 1, (u8) (DS_FIELD_R(u8, arg0, 1) | 0x80));
            return;
        case 3:
            DS_FIELD_W(s8, arg0, 0, 0x4F);
            DS_FIELD_W(u8, arg0, 1, (u8) (DS_FIELD_R(u8, arg0, 1) | 0x80));
            return;
    }
}
