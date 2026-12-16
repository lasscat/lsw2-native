/* Converted from lsw2-cpp (func_0207f0f0) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Partial interface: unknown virtuals retain their observed vtable slots.
   Declarations only: the original vtable remains in the ROM data.
   Lowered decl-only C++ vtable class Entity to DS_VCALL (slot byte offset 0x24). */

s32 func_0207f0f0(ds_ptr o) {
    ds_ptr ent;
    ds_ptr text;
    s32 res = 1; /* ARM .L_0207f2a0 returns 1 for both early-exit conditions. */

    /* The owner object keeps its entity in the ds_ptr word at offset 0x3c. */
    ent = DS_FIELD_R(ds_ptr, o, 0x3c);
    if (ent == 0u) {
        if (DS_FIELD_R(s32, o, 0x30) < DS_FIELD_R(s32, o, 0x34)) {
            DS_FIELD_W(s32, o, 0x30, DS_FIELD_R(s32, o, 0x30) + 1);
            func_02066118(DS_FIELD_R(s32, o, 8), 2, 1, 0x1e);
            func_02066118(DS_FIELD_R(s32, o, 8), 2, 2, 0x1e);
            func_020661b4(DS_FIELD_R(s32, o, 8), DS_FIELD_R(s32, o, 0x30));
            text = game_text_decode_string(0x241);
            DS_FIELD_W(s32, o, 0x2c, func_02065be8(DS_FIELD_R(ds_ptr, o, 8),
                                                    0xf0, 0x80, 0xa, text, 1));
            if (DS_FIELD_R(s32, o, 0x30) >= DS_FIELD_R(s32, o, 0x34) ||
                DS_FIELD_R(s32, o, 0x30) >= 10) {
                return 0;
            }
        }
        return 1;
    }

    /* ldrh [ent+0x14e]; lsl #30; lsr #31 -> bit 1 (baseline EntityFlags.bit1). */
    if ((u32) (((u32) DS_FIELD_R(u16, ent, 0x14e) >> 1) & 1u) == 1u &&
        DS_FIELD_R(s32, o, 0x30) < DS_FIELD_R(s32, o, 0x34)) {
        DS_FIELD_W(s32, o, 0x30, DS_FIELD_R(s32, o, 0x30) + 1);
        func_02066118(DS_FIELD_R(s32, o, 8), 2, 1, 0x1e);
        func_02066118(DS_FIELD_R(s32, o, 8), 2, 2, 0x1e);
        func_020661b4(DS_FIELD_R(s32, o, 8), DS_FIELD_R(s32, o, 0x30));
        text = game_text_decode_string(0x241);
        DS_FIELD_W(s32, o, 0x2c, func_02065be8(DS_FIELD_R(ds_ptr, o, 8),
                                                0xf0, 0x80, 0xa, text, 1));
        DS_VCALL(ent, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), ent,
                 DS_FIELD_R(s32, o, 0x30) + 0xe4, 0, 1, 0);
        DS_VCALL(ent, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), ent,
                 DS_FIELD_R(s32, o, 0x30) + 0x79, 0, 1, 0);
        if (DS_FIELD_R(s32, o, 0x30) >= DS_FIELD_R(s32, o, 0x34) ||
            DS_FIELD_R(s32, o, 0x30) >= 10) {
            res = 0;
        } else {
            res = 1;
        }
    }
    return res;
}
