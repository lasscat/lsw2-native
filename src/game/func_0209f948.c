/* Converted from lsw2-cpp (func_0209f948) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    u8 pad0[0x74];
    ds_ptr f74;
    u8 pad1[0x28];
    ds_ptr fa0;
    u8 pad2[0x0d];
    u8 fb1;} Obj;

void func_0209f948(ds_ptr o_va, s32 val, ...) {
    Obj *o = (o_va != 0u) ? DS_PTR(Obj, o_va) : NULL;
    s32 t;
    u16 v;
    u32 lim;

    *o->f74 = *(s32 *) &val;
    if (o->fa0 == 0) {
        return;
    }
    o->fb1 = 0;
    t      = *o->f74;
    v      = *(u16 *) ((u8 *) o->fa0 + (s16) o->fb1 * 6);
    lim    = (u32) (t >> 12);
    if (v >= lim) {
        return;
    }
    for (;;) {
        o->fb1++;
        v = *(u16 *) ((u8 *) o->fa0 + o->fb1 * 6);
        if (lim <= v) {
            break;
        }
    }
}
