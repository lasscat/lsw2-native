/* Converted from lsw2-cpp (func_020249a0) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Lowered decl-only C++ vtable class Entity to DS_VCALL (slot 0x24). */

void func_020249a0(ds_ptr obj) {
    if (DS_FIELD_R(u8, obj, 0x232) != 0) {
        if (DS_FIELD_R(u8, obj, 0x1bc) == 6) {
            return;
        }
        DS_FIELD_W(u8, obj, 0x1bc, 6);
        if (DS_FIELD_R(u16, obj, 0x212) == 43) {
            DS_VCALL(obj, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), obj, 88, 0, 1, 0);
        } else {
            DS_VCALL(obj, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), obj, 86, 0, 1, 0);
        }
        return;
    }

    /* Local `out` (sp+4) and `args[3]` (sp+8) live on the DS scratch stack so
       their ds_ptr addresses can be passed to func_02093568. */
    ds_ptr mark   = ds_stack_mark();
    ds_ptr out_va = ds_stack_alloc(16);
    ds_ptr args_va = out_va + 4;
    DS_FIELD_W(u32, args_va, 0, DS_FIELD_R(u32, obj, 0xb0));
    DS_FIELD_W(u32, args_va, 4, DS_FIELD_R(u32, obj, 0xb4));
    DS_FIELD_W(u32, args_va, 8, DS_FIELD_R(u32, obj, 0xb8));
    func_02093568(out_va, DS_ADDR(data_0210930c), args_va, 0);

    s32 out = DS_FIELD_R(s32, out_va, 0);
    if (DS_FIELD_R(u16, obj, 0x212) == 43) {
        if (out > 614400) {
            ds_stack_restore(mark);
            return;
        }
    } else {
        if (out > 307200) {
            ds_stack_restore(mark);
            return;
        }
    }

    u8 count = DS_FIELD_R(u8, obj, 0x230);
    for (s32 i = 0; i < count; i++) {
        u32 v = DS_FIELD_R(u32, obj + (u32)i * 0x8u, 0x220);
        if (v != 0) {
            v -= 4;
        }
        if (v != 0) {
            continue;
        }
        if (DS_FIELD_R(u8, obj, 0x231) == 0) {
            DS_FIELD_W(u8, obj, 0x1bc, 2);
            ds_stack_restore(mark);
            return;
        }
        if (DS_FIELD_R(u8, obj, 0x1bc) == 7) {
            DS_VCALL(obj, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), obj, 86, 0, 1, 1);
            DS_FIELD_W(u8, obj, 0x1bc, 5);
        }
        DS_FIELD_W(u8, obj, 0x231, (u8)(DS_FIELD_R(u8, obj, 0x231) - 1));
        ds_stack_restore(mark);
        return;
    }
    ds_stack_restore(mark);
}
