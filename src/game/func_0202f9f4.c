/* Converted from lsw2-cpp (func_0202f9f4) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    ds_ptr vptr;
    u8 pad[0x20];
    s32 f_24;
    s32 f_28;
    s32 f_2c;} Obj;

ds_ptr func_0202f9f4(ds_ptr arg0_va) {
    Obj *arg0 = (arg0_va != 0u) ? DS_PTR(Obj, arg0_va) : NULL;
    arg0->vptr = DS_ADDR(data_020fdd84);
    if (arg0->f_24) {
        func_020184a0((s32) DS_ADDR(data_02101ae4), arg0->f_24);
        arg0->f_24 = 0;
    }
    if (arg0->f_28) {
        func_020184a0((s32) DS_ADDR(data_02101ae4), arg0->f_28);
        arg0->f_28 = 0;
    }
    if (arg0->f_2c) {
        func_020b973c(arg0->f_2c);
        arg0->f_2c = 0;
    }
    return arg0_va;
}
