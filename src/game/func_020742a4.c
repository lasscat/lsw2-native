/* Converted from lsw2-cpp (func_020742a4) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    u8 pad0[0x30];
    u8 sub30[0x10];
    u8 sub40[0x69];
    u8 mode;} Obj;

void func_020742a4(ds_ptr this_va, s32 kind) {
    Obj *obj = DS_PTR(Obj, this_va);
    ds_ptr p;

    switch (kind) {
        case 0:
            game_state_request_transition(DS_ADDR(data_02102900), 4, 0, 5, 14, 0);
            game_state_request_transition(DS_ADDR(data_02102900), 0x30, 1, 0, 0, 0);
            break;
        case 1:
            func_0205365c(ds_host_to_va(obj->sub30), 0);
            obj->mode = 3;
            p         = func_0205e80c(0x2c, 3, 4);
            if (p != 0u) {
                p = func_02069350(p, (s32)ds_host_to_va(obj), ds_host_to_va(obj->sub40),
                                  (s32)ds_host_to_va(obj->sub30), 0);
            }
            func_0205eb6c(ds_host_to_va(obj), (s32)p, 0);
            break;
        case 2:
            func_0205365c(ds_host_to_va(obj->sub30), 0);
            obj->mode = 0;
            p         = func_0205e80c(0x50, 3, 4);
            if (p != 0u) {
                p = func_0206afa8(p, (s32)ds_host_to_va(obj),
                                  (s32)ds_host_to_va(obj->sub40),
                                  (s32)ds_host_to_va(obj->sub30));
            }
            func_0205eb6c(ds_host_to_va(obj), (s32)p, 0);
            break;
    }
}
