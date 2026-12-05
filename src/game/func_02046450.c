/* Converted from lsw2-cpp (func_02046450) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Partial interface: the observed vtable slot is declared.
 * Declarations only: the original vtable stays in the ROM data. */
/* Lowered decl-only C++ vtable class Actor46450 to DS_VCALL */

void func_02046450(ds_ptr arg0) {
    ds_ptr mark = ds_stack_mark();
    /* sp+4 scratch: tmp u16 @ +0, res u16 @ +2 (matches ARM frame). */
    ds_ptr aux = ds_stack_alloc(4);
    ds_ptr res_va = (ds_ptr)((u32)aux + 2u);

    ds_ptr a = DS_FIELD_R(ds_ptr, arg0, 0x4);
    DS_FIELD_R(u32, a, 0x8) |= 0x200u;
    func_0204a1c4((ds_ptr)((u32)a + 0x5ceu));

    DS_VCALL(a, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32),
             a, 0x46, 0, 1, 0);

    ds_ptr b = DS_FIELD_R(ds_ptr, arg0, 0x10);
    func_02004b78(b, 7);
    func_0201807c((s32)res_va, (s32)b, (ds_ptr)((u32)a + 0xb0u), 0);

    u16 res = DS_FIELD_R(u16, res_va, 0);
    DS_FIELD_W(u16, aux, 0, res); /* dead tmp store at ARM sp+4 */

    if (DS_FIELD_R(u16, b, 0xca) != res) {
        DS_FIELD_W(u16, b, 0xca, res);
        DS_FIELD_W(u8, b, 0xd0, 1u);
    }

    if (func_02062ae4(0x64) < 0x32u) {
        func_020b95bc(0x14u, a);
    }

    DS_FIELD_R(u16, (ds_ptr)((u32)a + 0x100u), 0xa8) |= 2u;
    ds_stack_restore(mark);
}
