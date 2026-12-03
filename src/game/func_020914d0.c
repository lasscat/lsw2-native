/* Converted from lsw2-cpp (func_020914d0) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

// Partial interface: unknown virtuals retain their observed vtable slots.
// Declarations only: the original vtable remains in the ROM data.
//
// Same hierarchy as src/auto/func_0200e4ec.cpp (class EntityE4EC): the same
// global DS_GLOBAL(u32, data_021027f8) is compared here and slot 0x0c is dispatched with the
// same "self + 0xb0" argument.
/* Lowered decl-only C++ vtable class EntityE4EC to DS_VCALL */

/* The 0x38-byte element array DS_ADDR(data_021019f4) (same layout as the Ent type of
 * src/auto/func_02093958.c); the walk follows the ->next chain. */
typedef struct {
    ds_ptr obj;
    ds_ptr next;
    u8 pad[0x30];} Ent914D0;

void func_020914d0(ds_ptr arg0) {
    u8 *n = (u8 *) DS_FIELD_R(ds_ptr, DS_ADDR(data_021019f4)[DS_GLOBAL(s32, data_027e02a4)], 4);
    for (; n != 0; n = (u8 *) DS_FIELD_R(ds_ptr, n, 4)) {
        u8 *cand;
        u8 *t = (u8 *) DS_FIELD_R(ds_ptr, n, 0);
        cand  = 0;
        if (DS_FIELD_R(u16, t, 0xC) & 1) {
            cand = t;
            if (func_0204a880(t + 0x5CE) != 0) {
                continue;
            }
        }
        if (DS_FIELD_R(u32, t, 8) & 0x802) {
            continue;
        }
        if ((DS_FIELD_R(u16, t, 0xC) & 2) == 0) {
            if (cand == 0) {
                continue;
            }
            u8 v = DS_FIELD_R(u8, cand, 0x5DA);
            if (v == DS_FIELD_R(u8, DS_ADDR(data_021027f8), 0x2A)) {
                continue;
            }
            if ((DS_GLOBAL(s32, data_027e02a8) & 64) != 0) {
                if (v < (u32) func_02073034()) {
                    continue;
                }
            }
        }
        {
            u8 *it = (u8 *) DS_FIELD_R(ds_ptr, arg0, 4);
            while (it != 0) {
                ds_ptr e = (ds_ptr)DS_FIELD_R(ds_ptr, it, 0);
                it            = (u8 *) DS_FIELD_R(ds_ptr, it, 4);
                u8 type       = DS_FIELD_R(u8, e, 0x1C);
                if (type != 5 && type != 8) {
                    continue;
                }
                u8 v = (u8) (DS_FIELD_R(u8, e, 0x2D) + 254);
                if (v > 1) {
                    continue;
                }
                if (DS_VCALL(e, 0x0cu, s32 (*)(ds_ptr, ds_ptr), e, t + 0xB0) == 0) {
                    continue;
                }
                func_020976e0(e, t);
            }
        }
    }
}
