/* Converted from lsw2-cpp (func_02097bfc) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    u16 h0;
    u16 h1;
    u32 w0;
    u32 w1;
    u8 b0;
    u8 b1;
    u8 b2;
    u8 b3;
    u32 w2;
    u32 w3;
    u32 w4;} Struct;

void func_02097bfc(u32 a, u32 b, u32 c, u32 d) {
    if (DS_GLOBAL(s32, data_027e02a8) & 0x40) {
        ds_ptr mark = ds_stack_mark();
        ds_ptr s_va = ds_stack_alloc((u32) sizeof(Struct));
        Struct *s   = DS_PTR(Struct, s_va);

        s->h0 = game_world_get_level_id(DS_ADDR(data_0210930c));
        s->h1 = a;
        s->w0 = b;
        s->w1 = c;
        s->b0 = d;
        s->b2 = func_0208c7b0(DS_ADDR(data_02104dc4));
        s->b1 = func_0208c72c(DS_ADDR(data_02104dc4), func_02093fd0(game_world_get_level_id(DS_ADDR(data_0210930c))));
        func_020b04f0(DS_ADDR(data_0210794c), 0x37, s_va, 0xff);
        ds_stack_restore(mark);
    } else {
        func_02097cb8(game_world_get_level_id(DS_ADDR(data_0210930c)), a, b, c, d);
    }
}
