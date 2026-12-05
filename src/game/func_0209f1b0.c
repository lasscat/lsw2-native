/* Converted from lsw2-cpp (func_0209f1b0) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

s32 func_0209f1b0(ds_ptr slot_va, u16 id, s32 mdl, u8 arg3, u8 arg4, u8 mode) {
    ds_ptr res;
    ds_ptr obj;
    s32 res2;
    s32 t;

    if (mode != 1) {
        func_0209f2cc(slot_va);
    }
    DS_FIELD_W(u16, slot_va, 0x4, id);
    res = func_0205ab1c(id);
    if (res != 0) {
        res2 = func_020c65c8((s32) res, 0);
        obj  = NNS_G3dAllocAnmObj(func_0205e5e8(), (ds_ptr) res2, (ds_ptr) mdl);
        DS_FIELD_W(ds_ptr, slot_va, 0x0, obj);
        func_020c38f0(obj, (ds_ptr) res2, (ds_ptr) mdl, 0);

        /* slot->flags (u16 at +6). ARM uses lsl #0x1f then lsr #0x1d (bit2)
         * and lsr #0x1c (bit3) after clearing the target bit with bic. */
        DS_FIELD_W(u16, slot_va, 0x6, (u16) ((DS_FIELD_R(u16, slot_va, 0x6) & ~1u) | 1u));
        DS_FIELD_W(u16, slot_va, 0x6, (u16) (DS_FIELD_R(u16, slot_va, 0x6) & ~2u));
        DS_FIELD_W(u16, slot_va, 0x6, (u16) ((DS_FIELD_R(u16, slot_va, 0x6) & ~4u) |
                                             (((u32) arg3 << 31) >> 29)));
        DS_FIELD_W(u16, slot_va, 0x6, (u16) ((DS_FIELD_R(u16, slot_va, 0x6) & ~8u) |
                                             (((u32) arg4 << 31) >> 28)));

        if (((DS_FIELD_R(u16, slot_va, 0x6) >> 3) & 1u) != 0) {
            s32 v1;
            if (obj == 0) {
                v1 = 0;
            } else {
                v1 = (s32) ((u32) DS_FIELD_R(u16, DS_FIELD_R(ds_ptr, obj, 0x8), 0x4) << 12);
            }
            t = v1 - 0x1000;
            DS_FIELD_W(s32, obj, 0x0, t);
        }
        return 1;
    }
    return 0;
}
