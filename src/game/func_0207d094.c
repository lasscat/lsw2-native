/* Converted from lsw2-cpp (func_0207d094) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    u8 pad_0[0xa0];
    s32 f_a0;
    ds_ptr f_a4;} Obj;

void func_0207d094(ds_ptr self, s32 arg1) {
    Obj *a0 = (self != 0u) ? DS_PTR(Obj, self) : NULL;
    u32 i;
    u32 j;
    u32 flag;
    ds_ptr rec;
    ds_ptr e_va;
    DS_UNUSED(arg1);

    rec = DS_ADDR(data_020effa0);
    j = 5u;
    for (i = 0u; i < 8u; i++) {
        u32 v = DS_FIELD_R(u32, DS_ADDR(data_02104d5c), (i + 2u) * 4u);
        flag = 0u;
        if (v < 100u) {
            u16 jv = (u16)j;
            j++;
            a0->f_a0 += (s32)func_02068e34(
                a0->f_a0,
                DS_FIELD_R(s16, rec, 6u),
                DS_FIELD_R(s16, rec, 8u),
                (s32)jv,
                self + 0x30u,
                DS_ADDR(data_020ef57c) + v * 24u + 8u,
                2);
            e_va = DS_FIELD_R(ds_ptr, a0->f_a4, i * 4u);
            DS_FIELD_R(u32, e_va, 20u) = (DS_FIELD_R(u32, e_va, 20u) & ~0xf000u) | 0xf000u;
            flag = 1u;
        }
        rec += 12u;
        e_va = DS_FIELD_R(ds_ptr, a0->f_a4, i * 4u);
        if (flag != 0u) {
            DS_FIELD_R(u32, e_va, 8u) |= 1u;
        } else {
            DS_FIELD_R(u32, e_va, 8u) &= ~1u;
        }
    }
}
