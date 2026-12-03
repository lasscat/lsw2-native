/* Converted from lsw2-cpp (func_02081a10) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    u16 v[6];} Six;
typedef struct {
    u16 p[6];
    Six v;
    u16 q[6];} Src;
typedef struct Obj {
    u8 pad_000[0x108];
    s32 f108;
    u8 pad_10C[0x134 - 0x10C];
    ds_ptr slots[5];
    s32 counts[5];
    s32 f15C;
    s32 f160;} Obj;

void func_02081a10(ds_ptr this) {
    s32 sel;
    Six buf;
    s32 idx;
    s32 i;

    sel = (this->f160 <= 0 || func_02062ae4((u16) (this->f160 - 1)) == 0) ? -1 : func_02062ae4((u16) (this->f160 - 1));
    func_02082ef0(this, sel);

    buf = DS_GLOBAL(Src, data_020f0174).v;

    for (i = 0; i < 5; i++) {
        if (this->counts[i] <= 0 || (i == 4 && func_02062ae4(100) < 0x3C)) {
            idx = -1;
        } else {
            idx = func_02062ae4((u16) (this->counts[i] - 1));
            while (func_0208d874(this->slots[i][idx], (u16 *) &buf) == 0 ||
                   func_0208d8cc(func_02083340(this, sel), this->slots[i][idx]) == 0) {
                idx = func_02062ae4((u16) (this->counts[i] - 1));
            }
        }
        func_02082b88(this, i, idx);
        buf.v[i] = this->slots[i][idx];
    }

    if ((DS_GLOBAL(ds_ptr, data_02102900) != NULL ? DS_FIELD_R(s32, data_02102900, 4) : 0) == 9) {
        DS_FIELD_W(u8, data_02102900, 0x28, 1);
    }

    for (i = 0; i < 3; i++) {
        func_02081eac(this, DS_FIELD_R(s32, (char *) this + 4 * this->f108 + 0x10C, 0) + i);
    }
    func_020831b0(this);
}
