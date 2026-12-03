/* Converted from lsw2-cpp (func_020742a4) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    u8 pad0[0x30];
    u8 sub30[0x10];
    u8 sub40[0x69];
    u8 mode;} Obj;

void func_020742a4(ds_ptr this_va, s32 kind) {
    Obj *this = (this_va != 0u) ? DS_PTR(Obj, this_va) : NULL;
    void *p;

    switch (kind) {
        case 0:
            func_0205ecc4(DS_ADDR(data_02102900), 4, 0, 5, 14, 0);
            func_0205ecc4(DS_ADDR(data_02102900), 0x30, 1, 0, 0, 0);
            break;
        case 1:
            func_0205365c(this->sub30, 0);
            this->mode = 3;
            p          = func_0205e80c(0x2c, 3, 4);
            if (p != 0) {
                p = func_02069350(p, this, this->sub40, this->sub30, 0);
            }
            func_0205eb6c(this, p, 0);
            break;
        case 2:
            func_0205365c(this->sub30, 0);
            this->mode = 0;
            p          = func_0205e80c(0x50, 3, 4);
            if (p != 0) {
                p = func_0206afa8(p, this, this->sub40, this->sub30);
            }
            func_0205eb6c(this, p, 0);
            break;
    }
}
