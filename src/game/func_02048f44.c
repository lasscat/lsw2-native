/* Converted from lsw2-cpp (func_02048f44) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    ds_ptr b;
    s32 a;} Elem;

typedef struct {
    u8 pad[0x6f8];
    Elem arr[32];
    u32 pad2;
    u32 count;} Obj;

typedef struct {
    u16 pad[6];
    u16 f0c;} Sub;

ds_ptr func_02048f44(ds_ptr p) {
    ds_ptr oVa = DS_FIELD_R(ds_ptr, p, 4);
    Obj *o = DS_PTR(Obj, oVa);
    u32 i;
    s16 *v;
    ds_ptr vMark;
    ds_ptr vVa;

    vMark = ds_stack_mark();
    vVa = ds_stack_alloc((u32) sizeof(s16));
    v = DS_PTR(s16, vVa);

    for (i = 0; i < o->count; i++) {
        s32 a   = o->arr[i].a;
        ds_ptr b = o->arr[i].b;
        if (a > 10240000) {
            ds_stack_restore(vMark);
            return 0;
        }
        func_0201811c(vVa, oVa, b, 1);
        if (DS_PTR(Sub, b)->f0c == 2) {
            s32 t = *v;
            if (t < 0) {
                t = -t;
            }
            if (t < 0x4000) {
                ds_stack_restore(vMark);
                return b;
            }
        }
    }

    ds_stack_restore(vMark);
    return 0;
}
