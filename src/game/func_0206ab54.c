/* Converted from lsw2-cpp (func_0206ab54) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x0206ab54 (304 bytes).
 *
 * Sets up the text/label table entry held at self+0x48: it re-initialises the
 * font index pair at self+0x38, resets the object reached through the pointer
 * at self+0x8c, installs the halfword taken from DS_GLOBAL(HwPair, data_020ede9c) into the table
 * entry and then loads a 2D placement (0x1399, 1, 0x20, 0x20, 0xe0) into it.
 *
 * The last argument of func_02054c80 is a four byte structure passed by
 * value, so it travels in the outgoing argument area and is copied byte by
 * byte; the argument before it is a pointer to a two halfword structure.
 * Local buffers whose DS address is handed to a DS function live in the DS
 * scratch stack (ds_stack_mark/alloc/restore), not on the host stack.
 */
/* One halfword structure passed by value (see src/auto/func_020534f4.c). */
typedef struct {
    u16 v;} HalfWord;

/* The global holds two halfwords; the second one is the table index. */
typedef struct {
    u16 a;
    HalfWord b;} HwPair;

/* Two 32 bit values, used for the fixed point placement of the table entry. */
typedef struct {
    s32 x;
    s32 y;} Vec;

/* Four bytes passed by value as the last argument of func_02054c80. */
typedef struct {
    u8 a;
    u8 b;
    u8 c;
    u8 d;} Quad;

/* Two halfwords, handed over as a pointer to func_02054c80. */
typedef struct {
    s16 a;
    s16 b;} ShortPair;

void func_0206ab54(ds_ptr arg0) {
    ds_ptr mark    = ds_stack_mark();
    ds_ptr out_va  = ds_stack_alloc(0x8);  /* Vec */
    ds_ptr pair_va = ds_stack_alloc(0x4);  /* ShortPair */
    ds_ptr pos_va  = ds_stack_alloc(0x8);  /* Vec */
    ds_ptr size_va = ds_stack_alloc(0x8);  /* Vec */
    ShortPair *pair = DS_PTR(ShortPair, pair_va);
    Vec *pos        = DS_PTR(Vec, pos_va);
    Vec *size       = DS_PTR(Vec, size_va);
    s32 quad_value; /* four zero bytes of the by-value Quad argument */

    func_0205365c(arg0 + 0x38, 0);
    func_0206d6cc(DS_FIELD_R(ds_ptr, arg0, 0x8c));
    func_0206d7fc(DS_FIELD_R(ds_ptr, arg0, 0x8c), 1);
    func_020534f4(arg0 + 0x48, 1, 3, DS_FIELD_R(u16, DS_ADDR(data_020ede9c), 0x2));
    func_020536a8(arg0 + 0x48, 0);
    func_0205365c(arg0 + 0x48, 0);
    pair->a = 0;
    pair->b = 0;
    quad_value = 0;
    /* out, pair and quad_value occupy the outgoing argument area of ARM. */
    func_02054c80(out_va, arg0 + 0x48, 0x1399, 0, 1, 0x20, 0x20, 0xe0, pair_va, quad_value);
    func_02053888(arg0 + 0x48, DS_FIELD_R(u32, arg0, 0x30));
    pos->x = -0x80000;
    pos->y = -0x40000;
    func_020536ec((s32)(arg0 + 0x48), pos_va);
    size->x = 0x80000;
    size->y = 0x40000;
    func_02053808((s32)(arg0 + 0x48), size_va);
    DS_FIELD_W(u8, arg0, 0x81, 0);
    func_02063a90(1, 0);
    ds_stack_restore(mark);
}
