/* Converted from lsw2-cpp (func_02077b7c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

enum {
    ENTRY_COUNT   = 7,
    ID_LIMIT      = 100,
    STRIDE_SIZE   = 24,
    STRIDE_OFFSET = 8,
};

static inline void set_on(ds_ptr o, s32 on) {
    if (on) {
        DS_FIELD_W(u32, o, 0x8, DS_FIELD_R(u32, o, 0x8) | 1u);
    } else {
        DS_FIELD_W(u32, o, 0x8, DS_FIELD_R(u32, o, 0x8) & ~1u);
    }
}

void func_02077b7c(ds_ptr arg0_va) {
    u32 i;
    s32 id;
    ds_ptr pos = DS_ADDR(data_020ee580);
    s32 flag;

    for (i = 0; i < ENTRY_COUNT; i++) {
        ds_ptr obj  = DS_FIELD_R(ds_ptr, arg0_va, 0xF4 + ((u32) i << 2));
        ds_ptr obj2 = DS_FIELD_R(ds_ptr, arg0_va, 0x110 + ((u32) i << 2));
        u32 pal;

        id   = (s32) DS_FIELD_R(s8, arg0_va, 0x137 + (u32) i);
        flag = 0;

        func_0201c1e4(obj,
                      (s32) DS_FIELD_R(s16, pos, 0x4E),
                      (s32) DS_FIELD_R(s16, pos, 0x50));
        if ((u32) id < ID_LIMIT) {
            pal = DS_FIELD_R(u8, pos, 0x53);
            DS_FIELD_W(u32, obj, 0x14,
                       (DS_FIELD_R(u32, obj, 0x14) & ~0xF000u) |
                       (((u32) pal << 28) >> 16));
            if (game_save_is_character_unlocked((s32) DS_ADDR(data_02104d90), id) != 0) {
                clearDataAndInstructionCache(obj,
                    DS_ADDR(data_020ef57c) + (u32) id * (u32) STRIDE_SIZE + (u32) STRIDE_OFFSET);
                DS_FIELD_W(u32, obj2, 0x14, DS_FIELD_R(u32, obj2, 0x14) & ~0xF000u);
            } else if (func_02086588((s32) DS_ADDR(data_02104d90), id) == 0) {
                clearDataAndInstructionCache(obj, DS_ADDR(data_020ee294) + 6);
                DS_FIELD_W(u32, obj2, 0x14,
                           (DS_FIELD_R(u32, obj2, 0x14) & ~0xF000u) | 0x1000u);
            } else {
                clearDataAndInstructionCache(obj,
                    DS_ADDR(data_020ef57c) + (u32) id * (u32) STRIDE_SIZE + (u32) STRIDE_OFFSET);
                DS_FIELD_W(u32, obj2, 0x14,
                           (DS_FIELD_R(u32, obj2, 0x14) & ~0xF000u) | 0x1000u);
            }
            flag = 1;
        }
        set_on(obj, flag);
        set_on(obj2, flag);
        game_sprite_set_frame(obj2, 0);
        pos += 12;
    }
}
