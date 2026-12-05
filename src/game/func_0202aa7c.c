/* Converted from lsw2-cpp (func_0202aa7c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_0202aa7c(ds_ptr self, ds_ptr ctx) {
    s32 bits = 0;
    s32 radius = 0x5000;
    s32 v0;
    s32 v2;

    if (DS_FIELD_R(u8, ctx, 0x40) != 0) {
        DS_FIELD_W(u8, self, 0x8c,
                   (u8)(DS_FIELD_R(u8, self, 0x8d) != 0u ? 2u : 0u));
    } else {
        if (DS_FIELD_R(u8, self, 0x54) != 0u && DS_FIELD_R(u8, self, 0x90) == 0u) {
            u8 idx = DS_FIELD_R(u8, self, 0x56);
            ds_ptr p0 = DS_FIELD_R(ds_ptr, self, 0);
            u8 k = DS_FIELD_R(u8, (u32)(self + (u32)idx * 8u), 4);
            ds_ptr p1 = DS_FIELD_R(ds_ptr, p0, (u32)k * 4u);
            radius = DS_FIELD_R(s32, p1, 0x20);
        }
        if (func_0201eec4(ctx + 0xb0u, self + 0x64u, radius) == 0) {
            v0 = DS_FIELD_R(s32, self, 0x64) - DS_FIELD_R(s32, ctx, 0xb0);
            v2 = DS_FIELD_R(s32, self, 0x6c) - DS_FIELD_R(s32, ctx, 0xb8);
            {
                s16 yaw = func_020985d8(v0, v2);
                ds_ptr mark = ds_stack_mark();
                ds_ptr yaw_va = ds_stack_alloc(2);
                DS_FIELD_W(s16, yaw_va, 0, yaw);
                func_0204a5f8(ctx + 0x5ceu, yaw_va);
                ds_stack_restore(mark);
            }
            if (DS_FIELD_R(u8, self, 0x8c) == 4u && DS_FIELD_R(s32, ctx, 0x64) <= 0) {
                bits = 2;
            }
        }
    }
    DS_FIELD_W(u16, ctx, 0x5ce, (u16)(DS_FIELD_R(u16, ctx, 0x5ce) | (u16)bits));
    DS_FIELD_W(u16, ctx, 0x5d2,
               (u16)(DS_FIELD_R(u16, ctx, 0x5ce) &
                     (DS_FIELD_R(u16, ctx, 0x5ce) ^ DS_FIELD_R(u16, ctx, 0x5d0))));
    DS_FIELD_W(u16, ctx, 0x5d4,
               (u16)(DS_FIELD_R(u16, ctx, 0x5d0) &
                     (DS_FIELD_R(u16, ctx, 0x5ce) ^ DS_FIELD_R(u16, ctx, 0x5d0))));
}
