/* Converted from lsw2-cpp (func_02034978) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    u8 pad0[0x4];
    ds_ptr f4;
    u8 pad8[0x16];
    u8 f1e;
    u8 pad1f[0x17];
    volatile u16 f36;
    s32 f38;
    s32 f3c;
    s32 f40;} Obj;

s32 func_02034978(ds_ptr this_va) {
    Obj *this = (this_va != 0u) ? DS_PTR(Obj, this_va) : NULL;
    s32 var_r6;
    s32 var_r7;
    volatile s32 sp0;
    ds_ptr src;

    var_r6 = 1;
    var_r7 = var_r6;
    sp0    = 0x14000;
    if ((func_0200aef8(this->f4 + 0xB0, this_va + 0x38, sp0) != 0) &&
        (DS_FIELD_R(u8, this->f4, 0x5D6) == 0)) {
        var_r7 = 0;
    }
    if ((var_r7 == 0) && ((DS_GLOBAL(s32, data_02104d90) & 1) == 0)) {
        var_r6 = 0;
    }
    if (var_r6 != 0) {
        src = this->f4 + 0xB0;
        if ((this_va + 0x38) != src) {
            this->f38 = DS_FIELD_R(s32, src, 0);
            this->f3c = DS_FIELD_R(s32, src, 4);
            this->f40 = DS_FIELD_R(s32, src, 8);
        }
        this->f36 = 0;
    } else {
        this->f36 = this->f36 + 1;
        if (this->f36 >= 60) {
            src = this->f4 + 0xB0;
            if ((this_va + 0x38) != src) {
                this->f38 = DS_FIELD_R(s32, src, 0);
                this->f3c = DS_FIELD_R(s32, src, 4);
                this->f40 = DS_FIELD_R(s32, src, 8);
            }
            this->f36 = 0;
            if (!(this->f1e & 2)) {
                func_0202ff38(this_va);
            }
            return 1;
        }
    }
    return 0;
}
