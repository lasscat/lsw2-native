/* Converted from lsw2-cpp (func_0208ac98) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef void (*Fn)(void *);

void func_0208ac98(ds_ptr arg0_va) {
    s32 *arg0 = (arg0_va != 0u) ? DS_PTR(s32, arg0_va) : NULL;
    u32 i;
    s32 *o;

    i = 0;
    do {
        o = arg0[21 + i];
        if (o != NULL) {
            if (o != NULL) {
                DS_FIELD_R(Fn, *(void ***) o, 4)(o);
            }
            arg0[21 + i] = 0;
        }
        i++;
    } while (i < 4);
    o = arg0[25];
    if (o != NULL) {
        DS_FIELD_R(Fn, *(void ***) o, 4)(o);
    }
    arg0[25] = 0;
    o        = arg0[26];
    if (o != NULL) {
        DS_FIELD_R(Fn, *(void ***) o, 4)(o);
    }
    arg0[26] = 0;
    func_020536a8(arg0 + 2);
    func_020535a8(arg0 + 2);
    func_02055c48(0);
}
