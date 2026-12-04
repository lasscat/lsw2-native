/* Converted from lsw2-cpp (func_02067a98) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    ds_ptr bytes;
    u32 acc;} func_02067a98_struct;

void func_02067a98(ds_ptr arg0_va, s32 arg1) {
    func_02067a98_struct *arg0 = (arg0_va != 0u) ? DS_PTR(func_02067a98_struct, arg0_va) : NULL;
    u8 *bytes = DS_PTR(u8, arg0->bytes);
    u32 count = bytes[0];
    u32 acc   = arg0->acc;
    u32 i;
    u8 *p = bytes + 1;

    for (i = 0; i < count; i++) {
        u8 c = *p++;
        func_02055e98(c, arg1, acc);
        acc += DS_FIELD_R(u8, DS_ADDR(data_020f716c), c);
    }
}
