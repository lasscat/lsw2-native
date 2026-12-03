/* Converted from lsw2-cpp (func_020597ac) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_020597ac(s32 arg0, ds_ptr arg1) {
    u8 *base;
    void *temp_r0;
    s32 i;
    s32 cond;

    temp_r0 = func_02067080(arg0, DS_FIELD_R(u8, arg1, 0), DS_FIELD_R(u8, arg1, 1));
    if (temp_r0 == NULL) {
        return;
    }
    if (DS_FIELD_R(u16, temp_r0, 0xC) != 4) {
        return;
    }
    base = (u8 *) temp_r0;
    i    = 1;
loop:
    if ((base[i * 2 + 0x1DE] == 0xFF) || (base[i * 2 + 0x1DF] == 0)) {
        cond = 0;
    } else {
        cond = 1;
    }
    if (cond == 0) {
        base[i * 2 + 0x1DE] = base[0x88];
        base[i * 2 + 0x1DF] = base[0x89];
    } else {
        i++;
        if (i < 0x19) {
            goto loop;
        }
    }
    base[0x1DC]++;
}
