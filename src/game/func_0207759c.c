/* Converted from lsw2-cpp (func_0207759c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

enum {
    LABEL_NONE    = 0x535,
    FLAG_BIT0     = 0x1,
    FLAG_BIT3     = 0x8,
    MODE_1        = 1,
    MODE_3        = 3,
    MODE_NO_SLOTS = 5,
    SLOT_X0       = 0x1e,
    SLOT_DX       = 0x23,
    SLOT_Y        = 0x67,
};

#define OBJ_MODE     0xd0u
#define OBJ_F_D1     0xd1u
#define OBJ_F_D2     0xd2u
#define OBJ_W_DC     0xdcu
#define OBJ_W_E0     0xe0u
#define OBJ_W_E4     0xe4u
#define OBJ_W_E8     0xe8u
#define OBJ_ITEMS    0xf4u
#define OBJ_W_12C    0x12cu
#define W_FLAGS      0x8u
#define W_ATTR       0x14u
#define W_IDX        0x18u
#define W_IDX2       0x19u

/*
 * Rebuilds the widgets of this object for its mode byte (+0xd0), then
 * refreshes it through func_02077414:
 *  1. picks a per-mode text id (data_020ee294 + 0x22/0x24/.../0x2c) for
 *     func_02065be8;
 *  2. clears the label (LABEL_NONE) and resets bytes +0xd1/+0xd2;
 *  3. unless mode is 5, sets bit 0 on the fixed widgets and places the two
 *     at +0xe4/+0xe8 with a mode-3 or default layout;
 *  4. for each of the mode's slots, sets the slot widget's attr nibble, data
 *     pointer, flags, index bytes and position (fixed row for mode 3,
 *     data_020ee580 rows otherwise).
 */
void func_0207759c(ds_ptr self_va) {
    ds_ptr mark;
    ds_ptr frame;
    ds_ptr self;
    ds_ptr w;
    ds_ptr w_e4;
    ds_ptr w_e8;
    ds_ptr slot_data;
    ds_ptr row;
    u16 mode_text_ids[6];
    u8 mode;
    u16 count;
    u32 i;
    s32 pos_x;

    mark  = ds_stack_mark();
    frame = ds_stack_alloc(0x14);
    self  = self_va;

    /* Six explicit halfword loads: ARM ldrh [r1,#0x22/#0x24/#0x26/#
     * 0x28/#0x2a/#0x2c]. No new loop, no function-like macro. */
    mode_text_ids[0] = DS_FIELD_R(u16, DS_ADDR(data_020ee294), 0x22u);
    mode_text_ids[1] = DS_FIELD_R(u16, DS_ADDR(data_020ee294), 0x24u);
    mode_text_ids[2] = DS_FIELD_R(u16, DS_ADDR(data_020ee294), 0x26u);
    mode_text_ids[3] = DS_FIELD_R(u16, DS_ADDR(data_020ee294), 0x28u);
    mode_text_ids[4] = DS_FIELD_R(u16, DS_ADDR(data_020ee294), 0x2au);
    mode_text_ids[5] = DS_FIELD_R(u16, DS_ADDR(data_020ee294), 0x2cu);

    func_0205365c(self + 0x28u, 0);
    func_0206574c(self + 0xa0u, 9, -1);
    mode = DS_FIELD_R(u8, self, OBJ_MODE);
    DS_FIELD_W(ds_ptr, frame, 0x0u, game_text_decode_string(mode_text_ids[mode]));
    DS_FIELD_W(s32, frame, 0x4u, 1);
    func_02065be8(self + 0xa0u, 1, 0x80, 0x3d,
                  DS_FIELD_R(ds_ptr, frame, 0x0u), 1);
    func_02077d04(self, 0);
    func_02077e60(self, LABEL_NONE);
    DS_FIELD_W(u8, self, OBJ_F_D1, 0u);
    DS_FIELD_W(u8, self, OBJ_F_D2, 3u);

    if (mode != MODE_NO_SLOTS) {
        func_0207a744(self);
        w_e4 = DS_FIELD_R(ds_ptr, self, OBJ_W_E4);
        DS_FIELD_W(u32, w_e4, W_FLAGS, DS_FIELD_R(u32, w_e4, W_FLAGS) | FLAG_BIT0);
        w_e8 = DS_FIELD_R(ds_ptr, self, OBJ_W_E8);
        DS_FIELD_W(u32, w_e8, W_FLAGS, DS_FIELD_R(u32, w_e8, W_FLAGS) | FLAG_BIT0);
        {
            ds_ptr w_dc = DS_FIELD_R(ds_ptr, self, OBJ_W_DC);
            DS_FIELD_W(u32, w_dc, W_FLAGS, DS_FIELD_R(u32, w_dc, W_FLAGS) | FLAG_BIT0);
        }
        if (mode == MODE_3) {
            ds_ptr w_12c;
            DS_FIELD_W(u8, self, OBJ_F_D2, 0u);
            w_12c = DS_FIELD_R(ds_ptr, self, OBJ_W_12C);
            DS_FIELD_W(u32, w_12c, W_FLAGS, DS_FIELD_R(u32, w_12c, W_FLAGS) | FLAG_BIT0);
            func_0201c1e4(w_e4, 0x28, 0x59);
            func_0201c1e4(w_e8, 0x28, 0x89);
            clearDataAndInstructionCache(w_e4, DS_ADDR(data_020ee2a0) + 0x22u);
            clearDataAndInstructionCache(w_e8, DS_ADDR(data_020ee2c8));
        } else {
            ds_ptr w_12c = DS_FIELD_R(ds_ptr, self, OBJ_W_12C);
            ds_ptr w_e0  = DS_FIELD_R(ds_ptr, self, OBJ_W_E0);
            DS_FIELD_W(u32, w_12c, W_FLAGS, DS_FIELD_R(u32, w_12c, W_FLAGS) & ~FLAG_BIT0);
            DS_FIELD_W(u32, w_e0, W_FLAGS, DS_FIELD_R(u32, w_e0, W_FLAGS) | FLAG_BIT0);
            func_0201c1e4(w_e4, 0x17, 0x6f);
            func_0201c1e4(w_e8, 0xe8, 0x6f);
            clearDataAndInstructionCache(w_e4, DS_ADDR(data_020ee598));
            clearDataAndInstructionCache(w_e8, DS_ADDR(data_020ee5a4));
        }

        /* Slot count table is a u16 array at 0x020ee2a0; mode M count is at
         * (3+M)*2 = 0x6 + M*2. Inlined; no function-like macro. */
        count = DS_FIELD_R(u16, DS_ADDR(data_020ee2a0), 0x6u + (u32) mode * 2u);
        if (count != 0) {
            slot_data = DS_FIELD_R(ds_ptr, DS_ADDR(data_020fed4c), (u32) mode * 4u);
            row   = DS_ADDR(data_020ee580) + 0x48u;
            pos_x = SLOT_X0;
            for (i = 0; i < (u32) count; i++) {
                w = DS_FIELD_R(ds_ptr, self + i * 4u, OBJ_ITEMS);
                DS_FIELD_W(u32, w, W_ATTR,
                           (DS_FIELD_R(u32, w, W_ATTR) & ~0xf000u) |
                           (((u32) DS_FIELD_R(u8, row, 0xbu) & 0xfu) << 12));
                clearDataAndInstructionCache(w, slot_data);
                DS_FIELD_W(u32, w, W_FLAGS, DS_FIELD_R(u32, w, W_FLAGS) | FLAG_BIT0);
                DS_FIELD_W(u32, w, W_FLAGS, DS_FIELD_R(u32, w, W_FLAGS) & ~FLAG_BIT3);
                DS_FIELD_W(u8, w, W_IDX, 0u);
                DS_FIELD_W(u8, w, W_IDX2, 0u);
                if (mode == MODE_3) {
                    func_0201c1e4(w, pos_x, SLOT_Y);
                } else if (mode == MODE_1) {
                    func_0201c1e4(w, DS_FIELD_R(s16, row, 0x6u),
                                  DS_FIELD_R(s16, row, 0x8u));
                } else {
                    func_0201c1e4(w, DS_FIELD_R(s16, row, 0x5au),
                                  DS_FIELD_R(s16, row, 0x5cu));
                }
                row       += 0xcu;
                slot_data += 0x6u;
                pos_x     += SLOT_DX;
            }
        }
    }

    func_02077414(self);
    ds_stack_restore(mark);
}
