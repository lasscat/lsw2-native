/* Converted from lsw2-cpp (func_020831b0) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

enum {
    CODE_COUNT    = 5,
    CONVERT_SIZE  = 0x40,
    LONG_TEXT_LEN = 0x19,
    NARROW_WIDTH  = 10,
    WIDE_WIDTH    = 15,
};

// Builds a 5-entry code list for the object, converts it to a text string, and draws it,
// using a wider layout when the string is longer than 25 characters.
void func_020831b0(ds_ptr obj) { // name guessed from callers
    ds_ptr mark     = ds_stack_mark();
    ds_ptr codes_va = ds_stack_alloc((u32)(CODE_COUNT * 2 + 0x44));
    ds_ptr text_va  = codes_va + (u32)(CODE_COUNT * 2);
    s32 i;
    s32 width;

    for (i = 0; i < CODE_COUNT; i++) {
        DS_FIELD_W(u16, codes_va, (u32)i * 2u, func_020832b0((s32) obj, i));
    }
    func_0208dd40(codes_va, text_va, CONVERT_SIZE);
    func_02053c2c(obj + 0x58, 0, 0, 0x20, 4, 0);
    width = NARROW_WIDTH;
    if ((u32) func_020e0db0(text_va) > LONG_TEXT_LEN) {
        func_02065600(obj + 0x70, 2);
        func_0206653c(0, 3, 7, 7, 7, 7, 0);
        width = WIDE_WIDTH;
    } else {
        func_02065600(obj + 0x70, 4);
        func_0206653c(0, 3, 7, 7, 7, 7, 0);
    }
    func_02065be8(obj + 0x70, 0x100, 0x80, width, text_va, 1);
    ds_stack_restore(mark);
}
