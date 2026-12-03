/* Converted from lsw2-cpp (func_02081bf0) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_02081bf0(ds_ptr arg0, s32 arg1) {
    s32 v;

    v = *(s32 *) (arg0 + 0x124);
    if (v != 0) {
        if (v < 0) {
            v = -v;
        }
        if (v < 0x12) {
            *(s32 *) (arg0 + 0x12c) = arg1;
        }
        return;
    }

    if (arg1 == -1) {
        if (*(s32 *) (arg0 + 4 * *(s32 *) (arg0 + 0x108) + 0x10c) <= 0) {
            return;
        }
        func_02067c30(arg0 + 0x60);
        func_02067c30(arg0 + 0x68);
        ((s32 *) (arg0 + 0x10c))[*((s32 *) (arg0 + 0x108))] =
            ((s32 *) (arg0 + 0x10c))[*((s32 *) (arg0 + 0x108))] - 1;
        *(s32 *) (arg0 + 0x124) = 0x25;
        func_02081eac(arg0, *(s32 *) (arg0 + 4 * *(s32 *) (arg0 + 0x108) + 0x10c));
    } else if (arg1 == 1) {
        s32 lim;

        if (*(s32 *) (arg0 + 0x108) == 5) {
            lim = *(s32 *) (arg0 + 0x160);
        } else {
            lim = *(s32 *) (arg0 + 4 * DS_ADDR(data_020f020c)[*(s32 *) (arg0 + 0x108)] + 0x148);
        }
        if (lim <= 2 * (*(s32 *) (arg0 + 4 * *(s32 *) (arg0 + 0x108) + 0x10c) + 3)) {
            return;
        }
        func_02067c30(arg0 + 0x60);
        func_02067c30(arg0 + 0x68);
        ((s32 *) (arg0 + 0x10c))[*((s32 *) (arg0 + 0x108))] =
            ((s32 *) (arg0 + 0x10c))[*((s32 *) (arg0 + 0x108))] + 1;
        *(s32 *) (arg0 + 0x124) = -0x25;
        func_02081eac(arg0, *(s32 *) (arg0 + 4 * *(s32 *) (arg0 + 0x108) + 0x10c) + 2);
    }
}
