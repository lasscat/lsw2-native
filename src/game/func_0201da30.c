/* Converted from lsw2-cpp (func_0201da30) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Second parameter of the function: a four byte aggregate passed by value,
 * so the prologue saves the argument registers in the parameter home area. */
typedef struct {
    s32 v;} ArgDA30;

void func_0201da30(ds_ptr arg0, s32 arg1) {
    switch (DS_FIELD_R(u8, arg0, 0x1BC)) {
        case 0:
            break;
        default:
            break;
        case 1:
            DS_FIELD_W(u8, arg0, 0x216, 1);
            func_020140f8(arg0);
            DS_FIELD_W(u8, arg0, 0x1BC, 3);
            break;
        case 2:
            if (((u32) (DS_FIELD_R(u16, arg0, 0x14E) << 0x1E) >> 0x1F) == 1) {
                DS_FIELD_W(u8, arg0, 0x1BC, 3);
            }
            break;
        case 3:
            DS_FIELD_W(u32, arg0, 8, DS_FIELD_R(u32, arg0, 8) | 2);
            break;
    }
    func_02012744(arg0, arg1);
}
