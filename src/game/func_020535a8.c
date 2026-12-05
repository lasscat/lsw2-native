/* Converted from lsw2-cpp (func_020535a8) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_020535a8(ds_ptr self) {
    ds_ptr mark = ds_stack_mark();
    ds_ptr a = ds_stack_alloc(0x8u);
    ds_ptr b = ds_stack_alloc(0x8u);
    ds_ptr c = ds_stack_alloc(0x8u);
    u16 h;
    u32 w;

    DS_FIELD_W(s32, a, 0x0, 0);
    DS_FIELD_W(s32, a, 0x4, 0);
    func_020536ec(self, a);
    DS_FIELD_W(s32, b, 0x0, 0);
    DS_FIELD_W(s32, b, 0x4, 0);
    func_0205375c(self, b);
    h = 0;
    func_02053850(self, h);
    w = 0x1000;
    func_02053888(self, w);
    DS_FIELD_W(s32, c, 0x0, 0);
    DS_FIELD_W(s32, c, 0x4, 0);
    func_02053808(self, c);
    func_020538c0(self, 0);
    DS_FIELD_W(s32, func_020531d8(self), 4, 0);
    DS_FIELD_R(s32, func_020531d8(self), 0x34) |= 1;
    ds_stack_restore(mark);
}
