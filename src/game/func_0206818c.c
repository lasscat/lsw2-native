/* Converted from lsw2-cpp (func_0206818c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_0206818c(ds_ptr a0_va) {
    u8 *a0 = (a0_va != 0u) ? DS_PTR(u8, a0_va) : NULL;
    u32 *p;
    ds_ptr mark = ds_stack_mark();
    ds_ptr v_va = ds_stack_alloc((u32) (3 * sizeof(u32)));
    u32 *v      = DS_PTR(u32, v_va);
    u16 d;
    u16 e;

    d    = DS_FIELD_R(u16, DS_ADDR(data_020ee030), (u32)a0[0] * 26u + (u32)func_02062b10(9) * 2u);
    p    = DS_PTR(u32, DS_PTR(u32, DS_ADDR(data_02109358))[DS_FIELD_R(u8, DS_ADDR(data_021027f8), 0x2a)]);
    v[0] = p[0x2c];
    v[1] = p[0x2d];
    v[2] = p[0x2e];
    e    = DS_FIELD_R(u16, DS_ADDR(data_020ee048), (u32)a0[0] * 26u);

    v[0] += func_02062ab4(-e, e) << 12;
    v[1] += func_02062ab4(-e, e) << 12;
    v[2] += func_02062ab4(-e, e) << 12;
    func_020b9584(d, v_va);
    ds_stack_restore(mark);
}
