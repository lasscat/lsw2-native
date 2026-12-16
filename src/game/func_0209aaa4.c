/* Converted from lsw2-cpp (func_0209aaa4) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x0209aaa4 (784 bytes). Caller: func_0209a3cc.
 *
 * Per-frame update of a four-slot ranking display. For every slot whose entry
 * in DS_GLOBAL(Tab, data_0210930c) is set (read between func_02001688(0) and func_020016c0()):
 *
 * - Resting slot (flags[i] == 0): find its rank (position in order[1..4]) and
 *   draw its numbers with func_0209ae80 (decimal number into the object's tile
 *   map) at pixel row rank * 48 + offset: one number in mode 0, two otherwise.
 *   If the slot ranked just above is also resting and its func_0209bc04 value
 *   is lower, both slots start moving: each one's target becomes the other's
 *   current position word, both flags are set and their order entries swap.
 * - Moving slot: step the position words of both per-slot objects towards the
 *   saved target by 3.0 (fx32, converted by func_02007f24) and snap to the
 *   target, clearing the flag, once the distance is below one step.
 *
 * Every read of the manager (DS_ADDR(data_02107860)) is gated by bit 0x40 of
 * DS_GLOBAL(s32, data_027e02a8); when it is clear the numbers and values read as 0.
 */
typedef struct Slot {
    u8 pad0[0x50];
    s32 value;} Slot;

typedef struct Obj {
    u8 pad0[0x84];
    ds_ptr slotsA[4]; /* 0x84 */
    ds_ptr slotsB[4]; /* 0x94 */
    u8 pad1[0xc8 - 0xa4];
    u8 order[5];       /* 0xc8 */
    u8 flags[4];       /* 0xcd */
    u8 pad2[3];
    s32 saved[4];      /* 0xd4 */
    s32 mode;          /* 0xe4 */} Obj;

typedef struct Tab {
    u8 pad0[0x4c];
    ds_ptr entries[4];} Tab;

typedef struct Pad {
    u8 pad0[0x14];
    u16 a[4];     /* 0x14 */
    u16 b[4];     /* 0x1c */
    u16 c[4];     /* 0x24 */} Pad;

enum {
    SLOT_COUNT = 4
};
enum {
    MANAGER_READ_FLAG = 0x40
};  /* bit of DS_GLOBAL(s32, data_027e02a8) gating every manager read */
enum {
    FX_ONE = 0x1000
};           /* fx32 1.0 */
/* func_0209ae80 pixel coordinates: column, rank row pitch, row offsets. */
enum {
    NUMBER_COLUMN  = 0x40,
    RANK_ROW_PITCH = 0x30,
    SINGLE_ROW     = 0x10,
    FIRST_ROW      = 8,
    SECOND_ROW     = 0x18
};

/* One-word fx32 wrapper, passed by value. */
typedef struct FxW {
    s32 v;} FxW;
static inline s32 FxMulW(s32 x, FxW y) {
    return (s32) (((s64) x * y.v + 0x800) >> 12);
}
static inline void fx_set(FxW *p, s32 v) {
    p->v = v;
}

/* Slot::value is at byte offset 0x50; no new macro or offsetof call. */

void func_0209aaa4(ds_ptr obj_va) {
    Obj *obj = (obj_va != 0u) ? DS_PTR(Obj, obj_va) : NULL;
    ds_ptr mark;
    ds_ptr step1_va;
    ds_ptr step2_va;
    ds_ptr step3_va;
    ds_ptr step4_va;
    ds_ptr step5_va;
    s32 *step1;
    s32 *step2;
    s32 *step3;
    s32 *step4;
    s32 *step5;
    u8 i;
    mark = ds_stack_mark();
    step1_va = ds_stack_alloc((u32)sizeof(s32));
    step2_va = ds_stack_alloc((u32)sizeof(s32));
    step3_va = ds_stack_alloc((u32)sizeof(s32));
    step4_va = ds_stack_alloc((u32)sizeof(s32));
    step5_va = ds_stack_alloc((u32)sizeof(s32));
    step1 = DS_PTR(s32, step1_va);
    step2 = DS_PTR(s32, step2_va);
    step3 = DS_PTR(s32, step3_va);
    step4 = DS_PTR(s32, step4_va);
    step5 = DS_PTR(s32, step5_va);
    for (i = 0; i < SLOT_COUNT; i++) {
        ds_ptr entry;
        u16 a, b, c;
        u8 rank;
        ds_ptr mgr = DS_FIELD_R(ds_ptr, DS_ADDR(data_02107860), 0u);
        game_state_push_slot(0);
        entry = DS_GLOBAL(Tab, data_0210930c).entries[i];
        game_state_pop_slot();
        if (entry == 0u) {
            continue;
        }
        b = 0;
        c = 0;
        a = 0;
        if (DS_GLOBAL(s32, data_027e02a8) & MANAGER_READ_FLAG) {
            b = DS_FIELD_R(u16, mgr, 0x1cu + (u32)i * 2u);
            c = DS_FIELD_R(u16, mgr, 0x24u + (u32)i * 2u);
            a = DS_FIELD_R(u16, mgr, 0x14u + (u32)i * 2u);
        }
        if (obj->flags[i] == 0) {
            s32 score;
            for (rank = 0; rank < SLOT_COUNT; rank++) {
                if (obj->order[rank + 1] == i) {
                    break;
                }
            }
            if (obj->mode == 0) {
                func_0209ae80(obj_va, a, NUMBER_COLUMN, (s32)rank * RANK_ROW_PITCH + SINGLE_ROW);
            } else {
                func_0209ae80(obj_va, b, NUMBER_COLUMN, (s32)rank * RANK_ROW_PITCH + FIRST_ROW);
                func_0209ae80(obj_va, c, NUMBER_COLUMN, (s32)rank * RANK_ROW_PITCH + SECOND_ROW);
            }
            score = 0;
            if (DS_GLOBAL(s32, data_027e02a8) & MANAGER_READ_FLAG) {
                score = func_0209bc04(mgr, i);
            }
            /* order[rank] is the slot ranked just above this one. */
            if (rank != 0 && obj->flags[obj->order[rank]] == 0) {
                s32 aboveScore = 0;
                if (DS_GLOBAL(s32, data_027e02a8) & MANAGER_READ_FLAG) {
                    aboveScore = func_0209bc04(mgr, obj->order[rank]);
                }
                if (aboveScore < score) {
                    u8 t;
                    DS_FIELD_W(s32, obj->slotsB[obj->order[rank]], 0x50u,
                               obj->saved[i]);
                    DS_FIELD_W(s32, obj->slotsB[i], 0x50u,
                               obj->saved[obj->order[rank]]);
                    obj->flags[i]                = 1;
                    obj->flags[obj->order[rank]] = 1;
                    t                            = obj->order[rank + 1];
                    obj->order[rank + 1]         = obj->order[rank];
                    obj->order[rank]             = t;
                }
            }
        } else {
            s32 delta = DS_FIELD_R(s32, obj->slotsB[i], 0x50u) - obj->saved[i];
            s32 distance = delta;
            FxW m;
            if (delta < 0) {
                fx_set(&m, -FX_ONE);
                distance = FxMulW(delta, m);
            }
            func_02007f24(step1_va, 3.0);
            if (distance < *step1) {
                DS_FIELD_W(s32, obj->slotsB[i], 0x50u, obj->saved[i]);
                DS_FIELD_W(s32, obj->slotsA[i], 0x50u, obj->saved[i]);
                obj->flags[i]         = 0;
            } else if (delta != distance) {
                func_02007f24(step2_va, 3.0);
                DS_FIELD_W(s32, obj->slotsB[i], 0x50u,
                           DS_FIELD_R(s32, obj->slotsB[i], 0x50u) + *step2);
                func_02007f24(step3_va, 3.0);
                DS_FIELD_W(s32, obj->slotsA[i], 0x50u,
                           DS_FIELD_R(s32, obj->slotsA[i], 0x50u) + *step3);
            } else {
                func_02007f24(step4_va, 3.0);
                DS_FIELD_W(s32, obj->slotsB[i], 0x50u,
                           DS_FIELD_R(s32, obj->slotsB[i], 0x50u) - *step4);
                func_02007f24(step5_va, 3.0);
                DS_FIELD_W(s32, obj->slotsA[i], 0x50u,
                           DS_FIELD_R(s32, obj->slotsA[i], 0x50u) - *step5);
            }
        }
    }
    ds_stack_restore(mark);
}
