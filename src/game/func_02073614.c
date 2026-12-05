/* Converted from lsw2-cpp (func_02073614) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Local packets are built in the DS scratch stack because their addresses are
 * handed to func_020b04f0 / ds_memcpy as 32-bit DS pointers. */
void func_02073614(ds_ptr arg0_va) {
    ds_ptr e_va = arg0_va + 0xe000u;
    ds_ptr mark;
    ds_ptr buf_va;
    u16 off;
    u32 rem;
    u16 val;

    mark = ds_stack_mark();

    if (DS_FIELD_R(u8, e_va, 0xb0) == 0) {
        buf_va = ds_stack_alloc(0x1c);
        DS_FIELD_W(s32, buf_va, 0, DS_FIELD_R(s32, arg0_va, 0xa4));
        func_020b04f0(DS_ADDR(data_0210794c), 6, buf_va, 0xff);
        DS_FIELD_W(u8, e_va, 0xb0, 1);
        ds_stack_restore(mark);
        return;
    }

    off = DS_FIELD_R(u16, e_va, 0xaa);
    rem = (u32)DS_FIELD_R(s32, arg0_va, 0xa4);
    if (off < rem) {
        u32 n = rem - (u32)off;
        u16 size = (n > 0x58u) ? 0x58u : (u16)n;
        ds_ptr dst_va;

        buf_va = ds_stack_alloc(0x5c);
        DS_FIELD_W(u16, buf_va, 0, off);
        DS_FIELD_W(u16, buf_va, 2, size);
        ds_memcpy(buf_va + 4u,
                  (ds_ptr)((u32)DS_FIELD_R(ds_ptr, arg0_va, 0xa0) + (u32)off),
                  size);
        off = (u16)((u32)off + (u32)size);
        DS_FIELD_W(u16, e_va, 0xaa, off);

        dst_va = ds_stack_alloc(0x5c);
        ds_memcpy(dst_va, buf_va, 0x5cu);
        func_020b04f0(DS_ADDR(data_0210794c), 2, dst_va, 0x5c);
        DS_FIELD_W(u8, e_va, 0xae, 1);
        ds_stack_restore(mark);
        return;
    }

    if (DS_FIELD_R(u8, e_va, 0xa8) == 0) {
        val = (u16)func_02062ae4(5000);
        DS_FIELD_W(u16, e_va, 0xb2, val);
        buf_va = ds_stack_alloc(0x1c);
        DS_FIELD_W(u16, buf_va, 4, val);
        func_020b04f0(DS_ADDR(data_0210794c), 3, buf_va, 0xff);
        DS_FIELD_W(u8, e_va, 0xae, 1);
        DS_FIELD_W(u8, e_va, 0xa8, 1);
    }
    ds_stack_restore(mark);
}
