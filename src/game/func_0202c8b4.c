/* Converted from lsw2-cpp (func_0202c8b4) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

ds_ptr func_0202c8b4(s32 arg0, ds_ptr arg1, s32 arg2, s32 arg3) {
    ds_ptr p;

    if (arg1 == 0u) {
        return 0;
    }
    switch (arg3) {
        case 0:
            if (DS_FIELD_R(s32, arg1, 8) != 0) {
                do {
                    p = DS_FIELD_R(ds_ptr, arg1, 8);
                    if (p != 0u) {
                        p = p - 4u;
                    }
                    if (DS_FIELD_R(s32, DS_FIELD_R(ds_ptr, p, 4), 8) == arg2) {
                        return p;
                    }
                    arg1 = p;
                } while (DS_FIELD_R(s32, p, 8) != 0);
            }
            break;
        case 1:
            if (DS_FIELD_R(s32, arg1, 0x10) != 0) {
                do {
                    p = DS_FIELD_R(ds_ptr, arg1, 0x10);
                    if (DS_FIELD_R(s32, DS_FIELD_R(ds_ptr, p, 4), 8) == arg2) {
                        return p;
                    }
                    arg1 = p;
                } while (DS_FIELD_R(s32, p, 0x10) != 0);
            }
            break;
    }
    return 0;
}
