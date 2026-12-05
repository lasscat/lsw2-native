/* Converted from lsw2-cpp (func_0205c774) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* One byte struct passed by value to func_020084b0. */
typedef struct {
    u8 v;} Byte;

/* Object reached through the controller's item list. */
typedef struct {
    u8 pad[8];
    u8 type;    /* name guessed from callers */
    u8 flag;    /* name guessed from callers */
    u8 fA[4];
    u8 skip;    /* when 0, an adjacent-index update may be skipped */
    u8 kind;    /* 0: gated by controller flag, >= 2: sub-actor update */} Item;

/* Controller (see func_0205c69c / func_0205c4d4). */
typedef struct {
    ds_ptr item[7];
    u8 unk_1c[0xc];
    u16 unk_28;
    u16 count;
    u16 current;
    u8 num;
    u8 flag;} Controller;

typedef struct {
    u8 unk_00[0x44];
    u8 flag_a;
    u8 flag_b;} Input;

/* Integer absolute value. */
static inline s32 iabs(s32 v) {
    if (v < 0) {
        v = -v;
    }
    return v;
}

enum {
    ACTOR_SUB_OFFSET  = 0x2c,
    ACTOR_ITEM_OFFSET = 0x10,
};

/* Updates every item of the controller for frame index `index` (clamped to
   the controller's count). Returns 1 if a kind-0 item was updated, else 0. */
s32 func_0205c774(ds_ptr self_va, ds_ptr actor, ds_ptr input_va, s32 index) {
    Controller *self = (self_va != 0u) ? DS_PTR(Controller, self_va) : NULL;
    Input *input = (input_va != 0u) ? DS_PTR(Input, input_va) : NULL;
    s32 result;
    s32 i;
    ds_ptr b_va;
    ds_ptr mark;

    if (index >= self->count) {
        index = self->count - 1;
    }
    if (self->current == (u16) index && (input->flag_a | input->flag_b) == 0) {
        return 0;
    }
    result = 0;
    mark = ds_stack_mark();
    /* &b is sp+0xc in ARM: a local byte passed as a DS address. */
    b_va = ds_stack_alloc(4u);
    for (i = 0; i < self->num; i++) {
        ds_ptr item = self->item[i];
        ds_ptr obj = func_01ffa478(item, index);
        u8 skip = DS_FIELD_R(u8, obj, 0xe);
        s32 kind = (s32) DS_FIELD_R(u8, obj, 0xf);

        if (skip == 0 && iabs(self->current - (u16) index) == 1 && (input->flag_a | input->flag_b) == 0) {
            continue;
        }
        if (kind == 0) {
            if (self->flag != 0) {
                continue;
            }
            result = 1;
        }
        if (kind >= 2) {
            func_0205ca98(actor + ACTOR_SUB_OFFSET, obj, input_va);
        } else {
            u8 type = DS_FIELD_R(u8, item, 0x8);
            s8 flag = (s8) DS_FIELD_R(u8, item, 0x9);
            func_0200af88(b_va, flag);
            func_020084b0(actor + ACTOR_ITEM_OFFSET, (s32) DS_FIELD_R(u8, b_va, 0), (s32) type, obj, input_va);
        }
    }
    ds_stack_restore(mark);
    return result;
}
