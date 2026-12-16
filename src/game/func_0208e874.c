/* Converted from lsw2-cpp (func_0208e874) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x0208e874 (484 bytes).
 *
 * func_0208e874: builds the glyph list of a text menu.
 *
 * Copies six u16 ids out of the table at DS_ADDR(data_020f4cf8) (entries 4..9,
 * halfword offsets 0x8..0x12), replaces entry 4 by 0x2c when flag_e1 is set,
 * then walks file->count entries, measuring one string per id with func_02065be8
 * and (while flag_e2 is clear) handing every entry to func_02064b3c.
 *
 * All embedded fields live in DS memory and are addressed with DS_FIELD_* at
 * their frozen byte offsets: menu +0x30, text +0x3c, entries +0x98 (0x0c each),
 * flag_e1 +0xe1, flag_e2 +0xe2, handle +0xe4, count +0xe8, count2 +0xec.
 */

void func_0208e874(ds_ptr file_va, s32 flag) {
    ds_ptr text_va = file_va + 0x3cu;
    u16 ids[6];
    u32 handle;
    u32 i;
    ds_ptr mark;
    ds_ptr params_va;
    ds_ptr menu = DS_FIELD_R(ds_ptr, file_va, 0x30u);

    ids[0] = DS_PTR(u16, DS_ADDR(data_020f4cf8))[4];
    ids[1] = DS_PTR(u16, DS_ADDR(data_020f4cf8))[5];
    ids[2] = DS_PTR(u16, DS_ADDR(data_020f4cf8))[6];
    ids[3] = DS_PTR(u16, DS_ADDR(data_020f4cf8))[7];
    ids[4] = DS_PTR(u16, DS_ADDR(data_020f4cf8))[8];
    ids[5] = DS_PTR(u16, DS_ADDR(data_020f4cf8))[9];
    if (DS_FIELD_R(u8, file_va, 0xe1u) != 0) {
        ids[4] = 0x2c;
    }

    if (DS_FIELD_R(u8, DS_FIELD_R(ds_ptr, DS_ADDR(data_02106d90), 0xbb8u), 6) != 0) {
        ids[1] = 0x3d;
        DS_FIELD_W(u32, menu, 8, DS_FIELD_R(u32, menu, 8) & ~1u);
    } else if (DS_GLOBAL(s32, data_027e02a8) & 0x40) {
        ids[1] = 0x3e;
        DS_FIELD_W(u32, menu, 8, DS_FIELD_R(u32, menu, 8) & ~1u);
    } else {
        DS_FIELD_W(u32, menu, 8, DS_FIELD_R(u32, menu, 8) | 1u);
    }

    if (flag != 0) {
        func_0206574c(text_va, 6, 6 - 8);
        DS_FIELD_W(u32, file_va, 0xe4u,
                   func_02065be8(text_va, 0x3c, 0x80, 8, game_text_decode_string(0x3f), 1));
    }

    /* params is a u16[2] on the DS stack (ARM passes sp+8 to func_02064b3c). */
    mark = ds_stack_mark();
    params_va = ds_stack_alloc(4);
    handle = DS_FIELD_R(u32, file_va, 0xe4u);
    for (i = 0; i < DS_FIELD_R(u32, file_va, 0xe8u); i++) {
        s32 y;

        if (i == DS_FIELD_R(u32, file_va, 0xecu)) {
            func_0206574c(text_va, 3, -2);
        } else {
            func_0206574c(text_va, 0, -2);
        }
        y = 0x28 + (s32) i * 0x19;
        handle = func_02065be8(text_va, (s32) handle, 0x80, y,
                               game_text_decode_string(ids[i]), 1);
        if (DS_FIELD_R(u8, file_va, 0xe2u) == 0) {
            DS_FIELD_W(u16, params_va, 0, 0x80);
            DS_FIELD_W(u16, params_va, 2, (u16) y);
            func_02064b3c(file_va + 0x98u + i * 0xcu, params_va, text_va,
                          (s32) ids[i], 1);
        }
    }
    ds_stack_restore(mark);
    DS_FIELD_W(u8, file_va, 0xe2u, 1);
}
