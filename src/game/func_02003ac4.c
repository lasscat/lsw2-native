/* Converted from lsw2-cpp (func_02003ac4) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Lowered decl-only C++ vtable class CBase to DS_VCALL */

void func_02003ac4(ds_ptr obj) {
    u32 i;
    s32 v;
    ds_ptr p_va;
    u16 w;
    u16 *arr = DS_PTR(u16, obj);

    for (i = 0; i < 5; i++) {
        v = arr[0x374 + i];
        if (v == 0xfa) {
            continue;
        }
        p_va = func_0208dad8(v);
        w    = DS_FIELD_R(u16, p_va, 0);
        if (w == 0x276) {
            continue;
        }
        DS_VCALL(obj, 0x30u, void (*)(ds_ptr, u16, s32), obj, w, 1);
        break;
    }
    if (DS_FIELD_R(u16, obj, 0x180) == 0xb && DS_FIELD_R(u16, obj, 0x6e8) == 0x13) {
        DS_FIELD_W(u8, obj, 0x6f3, 0);
        game_actor_clear_slot_flag(obj, 3);
    }
    func_02003b5c(obj);
}
