/* Converted from lsw2-cpp (func_0206e7b4) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    u16 v;
} HalfWord;

typedef struct {
    u8 a;
    u8 b;
    u8 c;
    u8 d;
} Quad;

typedef struct {
    s16 a;
    s16 b;
} ShortPair;

typedef struct {
    s32 x;
    s32 y;
} Vec;

void func_0206e7b4(void) {
    ds_ptr mark;
    ds_ptr base;
    ds_ptr obj;
    ds_ptr out;
    ds_ptr pair;

    /* ARM: sub sp, sp, #0x30; pair @ sp+0x1C, out @ sp+0x20, obj @ sp+0x28. */
    mark = ds_stack_mark();
    base = ds_stack_alloc(0x30u);
    pair = base + 0x1Cu;
    out  = base + 0x20u;
    obj  = base + 0x28u;

    func_02053ee8(DS_ADDR(data_02101b78), 0, 0);
    func_02053f44(DS_ADDR(data_02101b78), 0x1000);
    func_020534e0(obj);
    func_020534f4(obj, 0, 1, DS_FIELD_R(u16, DS_ADDR(data_020edec0), 0u));

    DS_FIELD_W(u16, pair, 0, 0);
    DS_FIELD_W(u16, pair, 2, 0);

    /* Quad q is all zero; the final 32-bit argument is therefore zero. */
    func_02054c80(out, obj, 0x1398u, 0, 0, 0, 0, 0x10u, pair, 0);
    ds_stack_restore(mark);
}
