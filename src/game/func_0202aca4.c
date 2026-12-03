/* Converted from lsw2-cpp (func_0202aca4) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x0202aca4 (0x154 bytes).
 *
 * Looks up a waypoint and, when it is found, refreshes the position of the
 * object and advances it to the next node of its path.
 */

s32 func_0202aca4(ds_ptr obj, s32 a1, ds_ptr a2, s32 a3) {
    s32 res;
    s32 index;
    s32 next;
    u8 *pa;
    u8 *pb;

    res = func_02027098(obj, a1, a2, a3);
    if (res == 0) {
        res = func_02027098(obj, a1, a2, 0x7f);
    }

    if (res != 0) {
        /* Copy the position, but not when the source is the target itself. */
        if ((void *) (obj + 0x58) != a2) {
            DS_FIELD_W(s32, obj, 0x58, *(s32 *) a2);
            DS_FIELD_W(s32, obj, 0x5c, *(s32 *) (a2 + 4));
            DS_FIELD_W(s32, obj, 0x60, *(s32 *) (a2 + 8));
        }
        if ((void *) (obj + 0x70) != a2) {
            DS_FIELD_W(s32, obj, 0x70, *(s32 *) a2);
            DS_FIELD_W(s32, obj, 0x74, *(s32 *) (a2 + 4));
            DS_FIELD_W(s32, obj, 0x78, *(s32 *) (a2 + 8));
        }

        DS_FIELD_W(u8, obj, 0x90, 0);
        DS_FIELD_W(u8, obj, 0x91, 0);

        if (DS_FIELD_R(u8, obj, 0x55) > 1) {
            index = DS_FIELD_R(u8, obj, 0x56);
            next  = index + 1;
            if (next == -1) {
                next = index;
            }
            pa = *(u8 **) (obj + index * 8 + 8);
            pb = *(u8 **) (obj + next * 8 + 8);
            if ((*pa | *pb) == 1) {
                if (func_0202adf8(obj, a1) == 1) {
                    index = DS_FIELD_R(u8, obj, 0x56);
                    if (index < (s32) DS_FIELD_R(u8, obj, 0x55) - 1) {
                        next = index + 1;
                        if (next == -1) {
                            next = index;
                        }
                        pa = *(u8 **) (obj + index * 8 + 8);
                        pb = *(u8 **) (obj + next * 8 + 8);
                        if ((*pa | *pb) == 1) {
                            if (func_0202ae34(obj, a1) != 0) {
                                func_020272cc(obj);
                            }
                        }
                    }
                }
            }
        }
    }
    return res;
}
