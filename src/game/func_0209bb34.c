/* Converted from lsw2-cpp (func_0209bb34) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Byte-offset fields touched on obj_va: f10 @ +0x10 (ds_ptr), f2c[i] @ +0x2C+i,
 * f38 @ +0x38 (word), f50 @ +0x50 (byte). */
void func_0209bb34(ds_ptr obj_va) {
    u8 i;
    ds_ptr entry;
    ds_ptr p;

    DS_FIELD_W(u8, obj_va, 0x50, 1);
    DS_FIELD_W(u32, obj_va, 0x38, DS_FIELD_R(u32, DS_ADDR(data_02108d90), 0x4C8));
    game_state_push_slot(0);
    for (i = 0; i < 4; i++) {
        entry = DS_FIELD_R(ds_ptr,
                           (ds_ptr)((u32)DS_ADDR(data_0210930c) + (u32)i * 4),
                           0x4C);
        if (entry != 0) {
            DS_FIELD_W(u8, (ds_ptr)((u32)obj_va + (u32)i), 0x2C,
                       DS_FIELD_R(u8, entry, 0x6BB));
        } else {
            DS_FIELD_W(u8, (ds_ptr)((u32)obj_va + (u32)i), 0x2C, 0x64);
        }
    }
    game_state_pop_slot();
    p = DS_FIELD_R(ds_ptr, obj_va, 0x10);
    if (p != 0) {
        if (p != 0) {
            func_0209ce44((s32)p);
            func_0205e84c((s32)p);
        }
        DS_FIELD_W(ds_ptr, obj_va, 0x10, 0);
    }
    p = func_0205e80c(0x12C, 3, 4);
    if (p != 0) {
        p = func_0209cc5c(p);
    }
    DS_FIELD_W(ds_ptr, obj_va, 0x10, p);
}
