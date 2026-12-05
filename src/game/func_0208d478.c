/* Converted from lsw2-cpp (func_0208d478) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_0208d478(ds_ptr p_va, s32 slot) {
    u32 off;
    u8 b;
    u8 c;
    u8 w;
    s32 bytes;
    ds_ptr words_va;
    ds_ptr pair_va;
    ds_ptr out_va;
    ds_ptr mark;

    if (slot == 3) {
        DS_FIELD_W(u8, p_va, 0x08, 3);
        DS_FIELD_W(u16, p_va, 0x0A, 0xffff);
        func_020536a8(p_va, 0);
        func_02054080(DS_ADDR(data_02101b78), 0x10, 0);
        return;
    }
    off = (u32)slot * 20;
    DS_FIELD_W(u8, p_va, 0x08, slot);
    DS_FIELD_W(u16, p_va, 0x0A, DS_FIELD_R(u16, DS_ADDR(data_020ff490), off));
    b = DS_FIELD_R(u8, DS_ADDR(data_020ff492), off);
    DS_FIELD_W(u8, p_va, 0x0C, b);
    DS_FIELD_W(u8, p_va, 0x0D, 0);
    DS_FIELD_W(u8, p_va, 0x0E, DS_FIELD_R(u8, p_va, 0x0C));
    func_02053ff8(DS_ADDR(data_02101b78), 8, 1);
    c = DS_FIELD_R(u8, DS_ADDR(data_020ff493), off);
    func_02054080(DS_ADDR(data_02101b78), c, 0x10 - c);
    mark     = ds_stack_mark();
    words_va = ds_stack_alloc(8);
    DS_FIELD_W(u32, words_va, 0, DS_FIELD_R(u32, DS_ADDR(data_020ff498), off));
    DS_FIELD_W(u32, words_va, 4, DS_FIELD_R(u32, DS_ADDR(data_020ff49c), off));
    func_0205375c((s32)p_va, words_va);
    w     = DS_FIELD_R(u8, DS_ADDR(data_020ff495), off);
    bytes = (s32)(0x00200000u | ((u32)w << 24));
    pair_va = ds_stack_alloc(4);
    DS_FIELD_W(s16, pair_va, 0, 0);
    DS_FIELD_W(s16, pair_va, 2, 0);
    out_va = ds_stack_alloc(8);
    func_02054c80(out_va, p_va, DS_FIELD_R(u16, p_va, 0x0A), 0x100, 1, 0xd0, 0, 0x10,
                  pair_va, bytes);
    func_020536a8(p_va, 1);
    ds_stack_restore(mark);
}
