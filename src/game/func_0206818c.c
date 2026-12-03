/* Converted from lsw2-cpp (func_0206818c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_0206818c(ds_ptr a0_va) {
    u8 *a0 = (a0_va != 0u) ? DS_PTR(u8, a0_va) : NULL;
    u32 *p;
    u32 v[3];
    u16 d;
    u16 e;

    d    = *(u16 *) (DS_ADDR(data_020ee030) + a0[0] * 26 + func_02062b10(9) * 2);
    p    = DS_ADDR(data_02109358)[DS_ADDR(data_021027f8)[0x2a]];
    v[0] = p[0x2c];
    v[1] = p[0x2d];
    v[2] = p[0x2e];
    e    = *(u16 *) (DS_ADDR(data_020ee048) + a0[0] * 26);

    v[0] += func_02062ab4(-e, e) << 12;
    v[1] += func_02062ab4(-e, e) << 12;
    v[2] += func_02062ab4(-e, e) << 12;
    func_020b9584(d, v);
}
