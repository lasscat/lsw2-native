/* Converted from lsw2-cpp (func_020949b8) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

// Partial interface: only the observed vtable slot is declared; the original vtable stays in ROM data.
/* Lowered decl-only C++ vtable class Owner to DS_VCALL */

static inline bool IsSet(s32 idx) {
    if (DS_ADDR(data_02107798)[idx >> 5] & (1 << (idx & 31))) {
        return true;
    }
    return false;
}

static inline bool HasRoom(s32 cnt) {
    s32 lim = (DS_ADDR(data_02107700) + 1)[func_020917b4(DS_ADDR(data_0210930c))];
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
        DS_MMIO_W16(0x04000280u, 0);
        DS_MMIO_W32(0x04000290u, r);
        DS_MMIO_W32(0x04000298u, 2);
        DS_MMIO_W32(0x0400029cu, 0);
        while (DS_MMIO_R16(0x04000280u) & 0x8000) {
        }
        kind = DS_MMIO_R32(0x040002a8u);
    }
    u8 *obj = (u8 *) func_0205e80c(0x28, 0, 4);
    if (obj != 0) {
        obj = func_0201cd3c(obj, pos, kind);
    }
    if (flag != 0) {
        obj[0x24] = func_02062a7c(0, DS_FIELD_R(u8, self, kind + 0xf2) - 1);
    }
    if (DS_FIELD_R(u8, self, 0xf8) == 0) {
        DS_FIELD_W(u16, obj, 0x1c, 0xffff);
    } else {
        u16 c                        = DS_FIELD_R(u16, self, 0xf0);
        DS_FIELD_W(u16, self, 0xf0, c + 1);
        DS_FIELD_W(u16, obj, 0x1c, c);
    }
    ((ds_ptr) self)->unknown08(obj);
    return obj;
}
