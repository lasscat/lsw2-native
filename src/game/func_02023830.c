/* Converted from lsw2-cpp (func_02023830) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x02023830 (64 bytes).
 * a0 points at the object; the fields used are 0x212 (u16 state),
 * 0x246 (u16 new value), 0xca (u16 current value) and 0xd0 (u8 flag). */
void func_02023830(s32 a0) {
    ds_ptr a0_va = (ds_ptr) a0;
    volatile u16 sp0;
    u16 v;

    if (DS_FIELD_R(u16, a0_va, 0x212) != 0x15d) {
        return;
    }
    v   = DS_FIELD_R(u16, a0_va, 0x246);
    sp0 = v;
    if (DS_FIELD_R(u16, a0_va, 0xca) != sp0) {
        DS_FIELD_W(u16, a0_va, 0xca, v);
        DS_FIELD_W(u8, a0_va, 0xd0, 1);
    }
    func_02022fa0(a0);
}
