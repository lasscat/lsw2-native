/* Converted from lsw2-cpp (func_0207a76c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef void (*Fn)(void *);

void func_0207a76c(ds_ptr arg0_va) {
    s32 *arg0 = (arg0_va != 0u) ? DS_PTR(s32, arg0_va) : NULL;
    u32 i;
    s32 *o;

    i = 0;
    do {
        o = arg0[55 + i];
        if (o != NULL) {
            if (o != NULL) {
                DS_FIELD_R(Fn, *(void ***) o, 4)(o);
            }
            arg0[55 + i] = 0;
        }
        i++;
    } while (i < 0x14);
    o = arg0[0x4b];
    if (o == NULL) {
        return;
    }
    if (o != NULL) {
        DS_FIELD_R(Fn, *(void ***) o, 4)(o);
    }
    arg0[0x4b] = 0;
}
