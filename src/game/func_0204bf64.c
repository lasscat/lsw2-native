/* Converted from lsw2-cpp (func_0204bf64) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Lowered decl-only C++ vtable class Entity to DS_VCALL (slot byte offset 0x24). */

void func_0204bf64(ds_ptr o)
{
    ds_ptr ent;
    u32 flags;
    ds_ptr rv;

    switch (DS_FIELD_R(u8, o, 0xD)) {
    case 0:
        ent = DS_FIELD_R(ds_ptr, o, 0x4);
        flags = DS_FIELD_R(u32, ent, 0x1B8);
        if ((flags & 0x100u) && DS_FIELD_R(ds_ptr, o, 0x10) != 0) {
            func_020b95bc(0x4Cu, ent);
            /* vcall: r0=ent, r1=0x42, r2=0, r3=1, [sp]=0 */
            DS_VCALL(ent, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), ent, 0x42, 0, 1, 0);
            func_02004b78(DS_FIELD_R(ds_ptr, o, 0x10), 0x1F);
            DS_FIELD_W(u8, o, 0xD, 1);
            if (DS_FIELD_R(u8, ent, 0x5DA) != DS_FIELD_R(u8, DS_ADDR(data_021027f8), 0x2A)) {
                return;
            }
            rv = game_camera_get();
            func_020aa8f0((s32)rv, (s32)(DS_FIELD_R(ds_ptr, o, 0x10) + (u32)0xB0u), 5, 0, 0xFF, 0);
        } else if ((flags & 0x1000u) && DS_FIELD_R(ds_ptr, o, 0x10) != 0) {
            /* vcall: r0=ent, r1=0x55, r2=0, r3=1, [sp]=0 */
            DS_VCALL(ent, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), ent, 0x55, 0, 1, 0);
            DS_FIELD_W(u8, o, 0xD, 1);
            if (DS_FIELD_R(u8, ent, 0x5DA) != DS_FIELD_R(u8, DS_ADDR(data_021027f8), 0x2A)) {
                return;
            }
            rv = game_camera_get();
            func_020aa8f0((s32)rv, (s32)(DS_FIELD_R(ds_ptr, o, 0x10) + (u32)0xB0u), 5, 0, 0xFF, 0);
        } else {
            DS_FIELD_W(u8, ent, 0x1AD, 0);
            DS_FIELD_W(u8, o, 0xC, DS_FIELD_R(u8, o, 0xC) | 1u);
        }
        break;
    case 1:
        ent = DS_FIELD_R(ds_ptr, o, 0x4);
        /* ldrh [ent+0x14e]; lsl #30; lsr #31 -> bit 1 of that halfword.
           ARM's non-matching epilogue is just skipping this body; keep the
           guarded form so the source return count stays unchanged. */
        if (((DS_FIELD_R(u16, ent, 0x14E) >> 1) & 1u) == 1u) {
            if ((DS_FIELD_R(u32, ent, 0x1B8) & 0x1000u) != 0) {
                func_02004b78(DS_FIELD_R(ds_ptr, o, 0x10), 0x1F);
            }
            DS_FIELD_W(u8, ent, 0x1AD, 0);
            DS_FIELD_W(u8, o, 0xC, DS_FIELD_R(u8, o, 0xC) | 1u);
        }
        break;
    default:
        break;
    }
}
