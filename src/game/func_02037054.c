/* Converted from lsw2-cpp (func_02037054) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    u16 lo;
    u16 kind;
    u16 unk;} Range;

typedef struct {
    s32 v;} Fx;

s32 func_02037054(ds_ptr arg0) {
    s32 v;
    Range *r;
    void *obj;
    Fx *src;
    Fx *p;
    Fx tmp;

    obj = DS_FIELD_R(ds_ptr, arg0, 4);
    src = DS_FIELD_R(ds_ptr, obj, 0x148);
    r   = DS_FIELD_R(ds_ptr, obj, 0x174);
    if (src != 0) {
        tmp = *src;
        p   = &tmp;
    } else {
        tmp.v = 0;
        p     = &tmp;
    }
    v = p->v >> 12;
    if (r != 0) {
        while (v >= r->lo) {
            if (r->kind == 6 || r->kind == 2) {
                return 1;
            }
            r++;
        }
    }
    return 0;
}
