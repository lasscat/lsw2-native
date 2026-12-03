/* Converted from lsw2-cpp (func_020535a8) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    u16 v;} HalfWord;

typedef struct {
    s32 v;} Word;

void func_020535a8(ds_ptr self) {
    s32 a[2];
    s32 b[2];
    Word w;
    s32 c[2];
    HalfWord h;

    a[0] = 0;
    a[1] = 0;
    func_020536ec(self, a);
    b[0] = 0;
    b[1] = 0;
    func_0205375c(self, b);
    h.v = 0;
    func_02053850(self, h);
    w.v = 0x1000;
    func_02053888(self, w);
    c[0] = 0;
    c[1] = 0;
    func_02053808(self, c);
    func_020538c0(self, 0);
    DS_FIELD_W(s32, func_020531d8(self), 4, 0);
    DS_FIELD_R(s32, func_020531d8(self), 0x34) |= 1;
}
