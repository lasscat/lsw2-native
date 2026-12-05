/* Converted from lsw2-cpp (func_0200ea7c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

enum {
    CUR_REJECT_FLAGS = 0x802,
    OBJ_TEST_MASK    = 0x6,
    OBJ_EXCLUDE_FLAG = 0x800000,
    LINK_KIND_MASK   = 0x1400700,
    DEGREES_PER_TURN = 360,
};

ds_ptr func_0200ea7c(ds_ptr self) {
    u32 count;
    u32 i;
    ds_ptr obj;
    ds_ptr cur;
    s32 dist;
    s32 radius_sq;

    cur = DS_FIELD_R(ds_ptr, self, 0x6ACu);
    if ((DS_FIELD_R(u8, self, 0x6BAu) != 0u) && (cur != 0u) &&
        ((DS_FIELD_R(u32, cur, 0x8u) & CUR_REJECT_FLAGS) == 0u) &&
        (DS_FIELD_R(u32, cur, 0x194u) != 0u)) {
        return cur;
    }
    count = DS_FIELD_R(u32, self, 0x7FCu);
    DS_FIELD_W(s32, DS_FIELD_R(ds_ptr, self, 0x810u), 0x1BCu, 0);
    for (i = 0; i < count; i++) {
        ds_ptr base = self + (u32)i * 8u;
        u32 radius;

        obj  = DS_FIELD_R(ds_ptr, base, 0x6F8u);
        dist = DS_FIELD_R(s32, base, 0x6FCu);
        if ((DS_FIELD_R(u16, obj, 0xCu) & OBJ_TEST_MASK) == 0u) {
            continue;
        }
        if (DS_FIELD_R(u8, obj, 0x1ADu) != 0u) {
            continue;
        }
        radius    = (u32)DS_FIELD_R(u8, obj, 0x1ACu) << 12;
        radius_sq = (s32)(((s64)radius * radius + 0x800) >> 12);
        if ((dist < radius_sq) &&
            (func_02018010(self, (u16)obj,
                           (u16)((s32)((u32)DS_FIELD_R(u16, obj, 0x1AAu) << 16) / DEGREES_PER_TURN)) != 0)) {
            if ((DS_FIELD_R(u32, obj, 0x8u) & OBJ_EXCLUDE_FLAG) == OBJ_EXCLUDE_FLAG) {
                if (func_020111b0(self, (s32)DS_FIELD_R(u32, obj, 0x194u)) != 0) {
                    DS_FIELD_W(s32, DS_FIELD_R(ds_ptr, self, 0x810u), 0x1BCu, 0);
                    return obj;
                }
                if ((DS_FIELD_R(u32, obj, 0x194u) & LINK_KIND_MASK) != 0u &&
                    (DS_FIELD_R(u32, self, 0x1B8u) & LINK_KIND_MASK) == 0u) {
                    DS_FIELD_W(ds_ptr, DS_FIELD_R(ds_ptr, self, 0x810u), 0x1BCu, obj);
                } else {
                    DS_FIELD_W(s32, DS_FIELD_R(ds_ptr, self, 0x810u), 0x1BCu, 0);
                }
            }
        }
    }
    return 0u;
}
