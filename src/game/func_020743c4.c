/* Converted from lsw2-cpp (func_020743c4) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_020743c4(ds_ptr arg0, s32 arg1) {
    s32 val  = 1;
    s32 i    = 0;
    s32 off  = 0x38;
    s32 *ptr = (s32 *) (arg0 + 0x74);

    while (i < 3) {
        if (i == arg1) {
            func_0206574c((void *) (arg0 + 0x40), 3, -2);
        } else {
            func_0206574c((void *) (arg0 + 0x40), 0, -2);
        }
        val = func_02065be8((s32) (arg0 + 0x40), val, 0x80, off, func_02066708(i + 3), 1);
        if (DS_FIELD_R(u8, arg0, 0xaa) == 0) {
            s16 pair[2];
            pair[0] = 0x80;
            pair[1] = off;
            func_02064b3c(ptr, pair, (void *) (arg0 + 0x40), i + 3, 1);
        }
        off += 0x20;
        ptr += 3;
        i++;
    }
    DS_FIELD_W(u8, arg0, 0xaa, 1);
}
