/* Converted from lsw2-cpp (func_020a96c8) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

s32 func_020a96c8(ds_ptr self, u32 index, ds_ptr arg2) {
    s32 prev;
    s32 next;
    s32 next_idx;
    s32 prev_idx;
    s32 d_prev;

    func_02067b48(DS_FIELD_R(s32, self, 0x21c), index);
    prev     = 0;
    next     = 0;
    next_idx = index;
    prev_idx = index;

    if (index != 0) {
        prev_idx = (index - 1) & 0xff;
        prev     = func_02067b48(DS_FIELD_R(s32, self, 0x21c), prev_idx);
    } else if (DS_FIELD_R(u8, self, 0x241) != 0) {
        prev_idx = (func_02067b54(DS_FIELD_R(s32, self, 0x21c)) - 1) & 0xff;
        prev     = func_02067b48(DS_FIELD_R(s32, self, 0x21c), prev_idx);
    }

    if (index + 1 < func_02067b54(DS_FIELD_R(s32, self, 0x21c))) {
        next_idx = (index + 1) & 0xff;
        next     = func_02067b48(DS_FIELD_R(s32, self, 0x21c), next_idx);
    } else if (DS_FIELD_R(u8, self, 0x241) != 0) {
        next_idx = 0;
        next     = func_02067b48(DS_FIELD_R(s32, self, 0x21c), 0);
    }

    if (prev != 0) {
        d_prev = func_020a97e0(self, prev, arg2);
        index  = prev_idx;
    }
    if (next != 0) {
        if (func_020a97e0(self, next, arg2) < d_prev || prev == 0) {
            index = next_idx;
        }
    }
    return index;
}
