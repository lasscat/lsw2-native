/* Converted from lsw2-cpp (func_02081de4) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_02081de4(ds_ptr self, s32 index, s32 flag) {
    ds_ptr stack_mark;
    ds_ptr out;
    ds_ptr shorts;
    u8 color[4];
    u8 v0, v1, v2, v3;
    u32 r4;
    s32 packed;

    stack_mark = ds_stack_mark();
    out = ds_stack_alloc(8);
    shorts = ds_stack_alloc(4);

    v0 = DS_FIELD_R(u8, DS_ADDR(data_020ff302), (u32)index * 4);
    v1 = DS_FIELD_R(u8, DS_ADDR(data_020ff300), (u32)index * 4);
    v2 = DS_FIELD_R(u8, DS_ADDR(data_020ff301), (u32)index * 4);
    v3 = DS_FIELD_R(u8, DS_ADDR(data_020ff303), (u32)index * 4);
    r4 = (u32)flag * v0 + v1;

    DS_FIELD_W(s16, shorts, 0, (s16)DS_FIELD_R(s16, DS_ADDR(data_020ff2e8), (u32)index * 4));
    DS_FIELD_W(s16, shorts, 2, (s16)DS_FIELD_R(s16, DS_ADDR(data_020ff2ea), (u32)index * 4));

    color[0] = (u8)r4;
    color[1] = v2;
    color[2] = v0;
    color[3] = v3;

    packed = (s32)((u32)(r4 & 0xFF) | ((u32)v2 << 8) | ((u32)v0 << 16) | ((u32)v3 << 24));

    func_02054c80(out, (ds_ptr)((u32)self + 0x50), 0x59E, 0x10D, 1, 0x10, 0, 0,
                  shorts, packed);
    ds_stack_restore(stack_mark);
}
