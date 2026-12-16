/* Converted from lsw2-cpp (func_02048748) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Lowered decl-only C++ vtable classes to C11. All objects live in DS memory;
 * vectors are compared/copied through ds_ptr addresses at the exact ARM offsets. */

typedef void (*FnSlot24)(ds_ptr, s32, s32, s32, s32);

static inline s32 vec_ne(ds_ptr a, ds_ptr b) {
    if (DS_FIELD_R(s32, a, 0) != DS_FIELD_R(s32, b, 0) ||
        DS_FIELD_R(s32, a, 4) != DS_FIELD_R(s32, b, 4) ||
        DS_FIELD_R(s32, a, 8) != DS_FIELD_R(s32, b, 8)) {
        return 1;
    }
    return 0;
}

static inline void vec_set(ds_ptr dst, ds_ptr src) {
    if (dst != src) {
        DS_FIELD_W(s32, dst, 0, DS_FIELD_R(s32, src, 0));
        DS_FIELD_W(s32, dst, 4, DS_FIELD_R(s32, src, 4));
        DS_FIELD_W(s32, dst, 8, DS_FIELD_R(s32, src, 8));
    }
}

static inline void child_setpos(ds_ptr c, ds_ptr p) {
    if (vec_ne(c + 0x24, p)) {
        vec_set(c + 0x24, p);
        DS_FIELD_W(u8, c, 0x45, 1);
    }
}

void func_02048748(ds_ptr self) {
    ds_ptr parent;
    ds_ptr child;

    vec_set(self + 0x10, DS_FIELD_R(ds_ptr, self, 0x4) + 0x44);
    DS_FIELD_W(u8, self, 0x1C, 8);
    parent = DS_FIELD_R(ds_ptr, self, 0x4);
    DS_FIELD_R(u32, parent, 0x8) &= ~0x200u;
    DS_VCALL(parent, 0x24u, FnSlot24, parent, 7, 1, 1, 0);

    if (game_world_get_level_id(DS_ADDR(data_0210930c)) == 46 ||
        game_world_get_level_id(DS_ADDR(data_0210930c)) == 47 ||
        game_world_get_level_id(DS_ADDR(data_0210930c)) == 48 ||
        game_world_get_level_id(DS_ADDR(data_0210930c)) == 49) {
        DS_FIELD_W(ds_ptr, self, 0x24, func_020b95bc(155, parent));
        return;
    }
    DS_FIELD_W(ds_ptr, self, 0x24, func_020b95bc(154, parent));

    if (DS_FIELD_R(ds_ptr, self, 0x20) == 0) {
        child = func_0205e80c(0x3A0, 3, 4);
        if (child != 0) {
            child = func_020bbfe8(child);
        }
        DS_FIELD_W(ds_ptr, self, 0x20, child);
        func_020bbeb0(child, func_0205ab44(0x1124));
        func_020bbf78(child, 0x7A3, func_0205ab58(0x7A3), 0);
        child_setpos(child, parent + 0xB0);
        DS_FIELD_W(u8, child, 0x39C, 1);
    }
}
