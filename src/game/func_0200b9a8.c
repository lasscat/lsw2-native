/* Converted from lsw2-cpp (func_0200b9a8) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    u8 counter;
    u8 mode : 7;
    u8 flag : 1;} Obj;

void func_0200b9a8(ds_ptr o_va) {
    Obj *o = (o_va != 0u) ? DS_PTR(Obj, o_va) : NULL;
    switch (o->mode) {
        case 0:
            return;
        case 1:
        case 3:
            o->counter--;
            if (o->counter == 0) {
                func_0200b998(o_va);
            }
            break;
        case 2:
            if (o->flag == 0) {
                o->counter++;
                if (o->counter == 15) {
                    o->flag = 1;
                }
            } else {
                o->counter--;
                if (o->counter == 0) {
                    o->flag = 0;
                }
            }
            break;
    }
}
