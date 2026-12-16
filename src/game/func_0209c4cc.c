/* Converted from lsw2-cpp (func_0209c4cc) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* func_0209c4cc: sets up a text block at arg0 + 0x34 and a child object at
 * arg0 + 0xb4, then prints two multi-line strings into the text block.
 *
 * Steps:
 *  1. Configure the text block (func_02065600 mode 4, func_0206574c style 6),
 *     print string 0x12b (looked up by func_02066708) and switch to style 0.
 *     func_02065be8 returns the running text position used by later prints.
 *  2. Ask func_0209d840 for two string ids (selector 0 and 1) from the table
 *     reached through *DS_GLOBAL(ds_ptr, data_02107860) (+0x10), keyed by byte 0x2a of
 *     DS_ADDR(data_021027f8); -1 means "no string".
 *  3. Create the child object through func_0201ad50 (two 0x8000 by-value
 *     words, as in the other callers), set bit 3 of its word at +0x8 and pass
 *     0x36a to func_0201b2b8.
 *  4. For each id that is not -1, print the string one field (line) at a time
 *     with func_02065af8, which advances the string pointer and decrements the
 *     remaining-width counter; line n of the first string starts at
 *     0x2a + n * 0x15, of the second at 0x64 + n * 0x15.
 */
typedef struct {
    s32 v;} UnkVal;

typedef struct {
    u8 pad[0x10];
    s32 id;} Holder;

typedef struct {
    u8 pad[8];
    u32 flags;} Obj;

enum {
    TEXT_OFF        = 0x34,
    CHILD_OFF       = 0xb4,
    TITLE_STR_ID    = 0x12b,
    NO_STRING       = -1,
    FIRST_LINE_0    = 0x2a,
    FIRST_LINE_1    = 0x64,
    LINE_STEP       = 0x15,
    WIDTH_UNLIMITED = 0x7FFFFFFF,
};

void func_0209c4cc(ds_ptr arg0) {
    s32 pos;
    u8 line;
    s32 str_id0;
    s32 str_id1;
    ds_ptr slot_mark;
    ds_ptr text0_slot_va;
    ds_ptr width0_slot_va;
    ds_ptr text1_slot_va;
    ds_ptr width1_slot_va;
    ds_ptr child;
    UnkVal y;
    UnkVal x;

    func_02065600(arg0 + TEXT_OFF, 4);
    func_0206574c(arg0 + TEXT_OFF, 6, -1);
    pos = func_02065be8(arg0 + TEXT_OFF, 1, 0x80, 8, game_text_decode_string(TITLE_STR_ID), 1);
    func_0206574c(arg0 + TEXT_OFF, 0, -1);
    str_id0 = func_0209d840(DS_FIELD_R(s32, DS_GLOBAL(ds_ptr, data_02107860), 0x10),
                            DS_FIELD_R(u8, DS_ADDR(data_021027f8), 0x2a), 0);
    str_id1 = func_0209d840(DS_FIELD_R(s32, DS_GLOBAL(ds_ptr, data_02107860), 0x10),
                            DS_FIELD_R(u8, DS_ADDR(data_021027f8), 0x2a), 1);
    x.v     = 0x8000;
    y.v     = 0x8000;
    func_0201ad50(arg0 + CHILD_OFF, 1, DS_ADDR(data_020f7728), x.v, y.v, 0,
                  (ds_ptr) DS_GLOBAL(s32, data_027e02a4));
    child = DS_FIELD_R(ds_ptr, arg0, CHILD_OFF);
    DS_FIELD_R(u32, child, 8) |= 8;
    func_0201b2b8(child, 0x36a, 0);

    slot_mark = ds_stack_mark();
    text0_slot_va = ds_stack_alloc((u32) 4);
    width0_slot_va = ds_stack_alloc((u32) 4);
    text1_slot_va = ds_stack_alloc((u32) 4);
    width1_slot_va = ds_stack_alloc((u32) 4);

    if (str_id0 != NO_STRING) {
        *DS_PTR(ds_ptr, text0_slot_va) = game_text_decode_string(str_id0);
        *DS_PTR(s32, width0_slot_va) = WIDTH_UNLIMITED;
        line = 0;
        /* ARM: ldrb r1,[text_slot] then cmp #0 - no helper, same loop shape. */
        while (*DS_PTR(u8, *DS_PTR(ds_ptr, text0_slot_va)) != 0u) {
            pos = func_02065af8(arg0 + TEXT_OFF, pos, 0x80,
                                (s32) line * LINE_STEP + FIRST_LINE_0,
                                0xe8, text0_slot_va, 1, width0_slot_va);
            line = line + 1;
        }
    }
    if (str_id1 != NO_STRING) {
        *DS_PTR(ds_ptr, text1_slot_va) = game_text_decode_string(str_id1);
        *DS_PTR(s32, width1_slot_va) = WIDTH_UNLIMITED;
        line = 0;
        while (*DS_PTR(u8, *DS_PTR(ds_ptr, text1_slot_va)) != 0u) {
            pos = func_02065af8(arg0 + TEXT_OFF, pos, 0x80,
                                (s32) line * LINE_STEP + FIRST_LINE_1,
                                0xe8, text1_slot_va, 1, width1_slot_va);
            line = line + 1;
        }
    }
    ds_stack_restore(slot_mark);
}
