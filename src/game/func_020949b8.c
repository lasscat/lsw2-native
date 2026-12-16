/* Converted from lsw2-cpp (func_020949b8) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

// Partial interface: only the observed vtable slot is declared; the original vtable stays in ROM data.
/* Lowered decl-only C++ vtable class Owner to DS_VCALL */

/* vtable +0x08 slot: this in r0, the new object in r1. */
typedef void (*vcall_obj_fn)(ds_ptr, ds_ptr);

static inline bool IsSet(s32 idx) {
    /* ldr r0,[base + (idx asr 5) lsl #2]; tst on bit (idx & 0x1f): u32 array. */
    if (DS_PTR(u32, DS_ADDR(data_02107798))[idx >> 5] & (1u << (idx & 31))) {
        return true;
    }
    return false;
}

static inline bool HasRoom(s32 cnt) {
    /* lsl r0,r0,#1 (stride 2), ldrh at data_02107700+2 + index*2. */
    s32 lim = (s32)DS_PTR(u16, DS_ADDR(data_02107700) + 2u)[game_world_get_level_id(DS_ADDR(data_0210930c))];
    if (lim == 0xffff) {
        return true;
    }
    return IsSet(lim + cnt) == false;
}

ds_ptr func_020949b8(ds_ptr self, ds_ptr pos, s32 kind, u32 flag) {
    if (DS_FIELD_R(u8, self, 0xf8) != 0) {
        if (!HasRoom(DS_FIELD_R(u16, self, 0xf0))) {
            DS_FIELD_R(u16, self, 0xf0) += 1;
            return 0;
        }
    }
    if (kind == 5) {
        s32 r                          = func_02062a7c(0, 0x7fff);
        /* strh 0@0x04000280; str r@0x04000290; str 2@0x04000298;
         * str 0@0x0400029c; ldrh poll @0x04000280; ldr result @0x040002a8. */
        DS_MMIO_W16(0x04000280u, 0);
        DS_MMIO_W32(0x04000290u, (u32)r);
        DS_MMIO_W32(0x04000298u, 2u);
        DS_MMIO_W32(0x0400029cu, 0u);
        while (DS_MMIO_R16(0x04000280u) & 0x8000u) {
        }
        kind = (s32)DS_MMIO_R32(0x040002a8u);
    }
    /* func_0205e80c returns a 32-bit DS pointer; keep obj as ds_ptr. */
    ds_ptr obj = func_0205e80c(0x28u, 0, 4);
    if (obj != 0u) {
        /* func_0201cd3c is void (constructor); obj stays the ds_ptr in r4. */
        func_0201cd3c(obj, pos, (s8)kind);
    }
    if (flag != 0u) {
        DS_FIELD_W(u8, obj, 0x24, (u8)func_02062a7c(0, DS_FIELD_R(u8, self, (u32)kind + 0xf2u) - 1));
    }
    if (DS_FIELD_R(u8, self, 0xf8) == 0) {
        DS_FIELD_W(u16, obj, 0x1c, 0xffffu);
    } else {
        u16 c                        = DS_FIELD_R(u16, self, 0xf0);
        DS_FIELD_W(u16, self, 0xf0, (u16)(c + 1));
        DS_FIELD_W(u16, obj, 0x1c, c);
    }
    DS_VCALL(self, 0x08, vcall_obj_fn, self, obj);
    return obj;
}
