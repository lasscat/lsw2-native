/* Converted from lsw2-cpp (func_02029488) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

// Plain-name ROM calls for what the binary shows as a C++ `new` + constructor sequence: the game's
// operator new (func_0205e80c, size 0x1c0) behind a null check, then the actor constructor
// func_0200af90 (stores the derived vptr and returns self).

void func_02029488(ds_ptr arg0, s32 arg1) {
    ds_ptr sp_mark = ds_stack_mark();
    ds_ptr sp_va = ds_stack_alloc(0x64);
    u16 *rot = DS_PTR(u16, sp_va + 8u);
    s32 *scale = DS_PTR(s32, sp_va + 16u);
    ds_ptr buf_va = sp_va + 0x1cu;
    ds_ptr obj;

    if (arg0 == 0) {
        ds_stack_restore(sp_mark);
        return;
    }
    obj = func_0205e80c(0x1c0, 3, 4);
    if (obj == 0) {
        ds_stack_restore(sp_mark);
        return;
    }
    scale[0] = 0x1000;
    scale[1] = 0x1000;
    scale[2] = 0x1000;
    rot[0] = 0;
    rot[1] = (u16)DS_FIELD_R(u16, arg0, 0xca);
    rot[2] = 0;
    func_020accac(buf_va, (ds_ptr)((u32)arg0 + 0xb0u), (ds_ptr)(sp_va + 8u),
                  (ds_ptr)(sp_va + 16u));
    DS_FIELD_W(s32, sp_va, 0, 0);
    DS_FIELD_W(ds_ptr, sp_va, 4, buf_va);
    func_0200af90(obj, 8, arg1, 1, 0, (s32)buf_va);
    ds_stack_restore(sp_mark);
}
