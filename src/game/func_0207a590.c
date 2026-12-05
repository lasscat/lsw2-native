/* Converted from lsw2-cpp (func_0207a590) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Builds 20 sprites from the 12-byte entries of DS_ADDR(data_020ee580), then the
 * object in slot 20 through func_0201ad50. All objects live in DS memory. */

void func_0207a590(ds_ptr self_va) {
    ds_ptr entry = DS_ADDR(data_020ee580);
    ds_ptr spr;
    ds_ptr obj;
    s32 i;
    u32 f;
    u8 kind;

    for (i = 0; i < 20; i++) {
        spr = func_0205e80c(0x80, 0, 4);
        if (spr != 0) {
            spr = func_0201abbc(spr, 1);
        }
        obj = self_va + 0xDC + (u32)i * 4;
        DS_FIELD_W(ds_ptr, obj, 0, spr);

        f    = DS_FIELD_R(u32, spr, 8);
        kind = DS_FIELD_R(u8, entry, 0xB);
        func_02060cd0(spr, kind, (f & 0x80000000u) ? 0u : 1u);

        clearDataAndInstructionCache(spr, entry);
        DS_FIELD_R(u32, spr, 8) &= ~1u;
        DS_FIELD_W(u32, spr, 0x14, (DS_FIELD_R(u32, spr, 0x14) & ~0xC00u) | 0x800u);
        func_0201c1e4(spr, DS_FIELD_R(s16, entry, 6), DS_FIELD_R(s16, entry, 8));

        entry += 12;
    }

    func_0201ad50(self_va + 0x12C, 15, DS_ADDR(data_020ee2a0), 0x6C000, 0x97000, 1,
                  (ds_ptr)DS_GLOBAL(s32, data_027e02a4));
    DS_FIELD_R(u32, DS_FIELD_R(ds_ptr, self_va, 0x12C), 8) &= ~1u;

    DS_FIELD_R(u32, DS_FIELD_R(ds_ptr, self_va, 0xEC), 8) |= 8u;
    DS_FIELD_R(u32, DS_FIELD_R(ds_ptr, self_va, 0xF0), 8) |= 8u;
    DS_FIELD_W(u8, DS_FIELD_R(ds_ptr, self_va, 0xEC), 0x18, 3);
    DS_FIELD_W(u8, DS_FIELD_R(ds_ptr, self_va, 0xEC), 0x19, 3);
    DS_FIELD_W(u8, DS_FIELD_R(ds_ptr, self_va, 0xF0), 0x18, 3);
    DS_FIELD_W(u8, DS_FIELD_R(ds_ptr, self_va, 0xF0), 0x19, 3);

    DS_FIELD_W(u32, DS_FIELD_R(ds_ptr, self_va, 0xE4), 0x14,
               DS_FIELD_R(u32, DS_FIELD_R(ds_ptr, self_va, 0xE4), 0x14) & ~0xC00u);
    DS_FIELD_W(u32, DS_FIELD_R(ds_ptr, self_va, 0xE8), 0x14,
               DS_FIELD_R(u32, DS_FIELD_R(ds_ptr, self_va, 0xE8), 0x14) & ~0xC00u);
    DS_FIELD_W(u32, DS_FIELD_R(ds_ptr, self_va, 0xDC), 0x14,
               (DS_FIELD_R(u32, DS_FIELD_R(ds_ptr, self_va, 0xDC), 0x14) & ~0xC00u) | 0x400u);
    DS_FIELD_W(u32, DS_FIELD_R(ds_ptr, self_va, 0xE0), 0x14,
               (DS_FIELD_R(u32, DS_FIELD_R(ds_ptr, self_va, 0xE0), 0x14) & ~0xC00u) | 0xC00u);
    DS_FIELD_R(u32, DS_FIELD_R(ds_ptr, self_va, 0xDC), 8) |= 1u;
}
