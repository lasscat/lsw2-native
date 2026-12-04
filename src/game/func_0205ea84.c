/* Converted from lsw2-cpp (func_0205ea84) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    ds_ptr array;
    u16 count;} Obj;

void func_0205ea84(ds_ptr obj_va, s32 arg1) {
    Obj *obj = (obj_va != 0u) ? DS_PTR(Obj, obj_va) : NULL;
    u32 i;
    for (i = 0; i < obj->count; i++) {
        s32 p = DS_PTR(s32, obj->array)[i];
        if (p != 0) {
            func_0201b254(p, (u8) arg1);
        }
    }
}
