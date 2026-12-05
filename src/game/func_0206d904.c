/* Converted from lsw2-cpp (func_0206d904) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    u16 v;} HalfWord;
typedef struct {
    u8 a;
    u8 b;
    u8 c;
    u8 d;} Quad;
typedef struct {
    s16 a;
    s16 b;} ShortPair;
typedef struct {
    s32 x;
    s32 y;} Vec;

typedef struct {
    s32 pad0;
    s32 state;} Node; /* name guessed from callers */

typedef struct {
    s32 pad0;
    ds_ptr node;
    u8 pad8[0x60];
    s32 mode;} Globals;

enum {
    STATE_B      = 0xB,
    STATE_C      = 0xC,
    SPRITE_ID    = 0x1399,
    SPRITE_SIZE  = 0x20,
    SPRITE_FLAGS = 0xE0,
    SLOT_STRIDE  = 0x20,
    POS_Y        = -0x20000,
};

/* Resets the slot's table entry and, if arg0 has a sprite object, places it at the slot's 2D position. */
void func_0206d904(ds_ptr arg0) {
    ds_ptr mark;
    ds_ptr frame;
    ds_ptr node_va;
    s32 state;

    mark  = ds_stack_mark();
    frame = ds_stack_alloc(0x38);

    node_va = DS_GLOBAL(Globals, data_02102900).node;
    state = (node_va != 0u) ? DS_FIELD_R(s32, node_va, 0x4) : 0;
    if (state == STATE_C ||
        state == STATE_B || (u32) (DS_GLOBAL(Globals, data_02102900).mode - STATE_B) <= 1) {
        func_020ac278(DS_ADDR(data_027e0874), 4, 0);
    }
    func_02053f80(DS_ADDR(data_02101b78) + (u32) DS_GLOBAL(s32, data_027e02a4) * SLOT_STRIDE);
    func_02053ee8(DS_ADDR(data_02101b78) + (u32) DS_GLOBAL(s32, data_027e02a4) * SLOT_STRIDE, 0, 0);
    func_0206d6cc(arg0 + 0x28);
    func_0206d7fc(arg0 + 0x28, 1);
    if (DS_FIELD_R(s32, arg0, 8) == 0) {
        ds_stack_restore(mark);
        return;
    }
    func_020534e0(frame + 0x30);
    func_020534f4(frame + 0x30, (s32) DS_GLOBAL(u32, data_027e02a4), 1, DS_GLOBAL(u16, data_020edebc));
    func_0205365c(frame + 0x30, 0);
    DS_PTR(Vec, frame + 0x28)->x = 0;
    DS_PTR(Vec, frame + 0x28)->y = POS_Y;
    func_020536ec((s32) (frame + 0x30), frame + 0x28);
    DS_PTR(ShortPair, frame + 0x1c)->a = 0;
    DS_PTR(ShortPair, frame + 0x1c)->b = 0;
    func_02054c80(frame + 0x20, frame + 0x30, SPRITE_ID, 0, 1, SPRITE_SIZE, SPRITE_SIZE, SPRITE_FLAGS, frame + 0x1c, 0);
    ds_stack_restore(mark);
}
