/* Converted from lsw2-cpp (func_020451dc) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    s32 x;
    s32 y;
    s32 z;} Vec3;
typedef struct {
    u8 pad_00[0x20];
    ds_ptr f20;
    u8 pad_24[4];
    s32 f28;
    u8 pad_2c[0x84];
    Vec3 v;} Ent;
typedef struct {
    u8 pad_00[4];
    ds_ptr f4;} Obj;
typedef struct {
    u8 pad_00[4];
    Vec3 v;
    u8 pad_10[0x16];
    u8 flag;} Q;

s32 func_020451dc(ds_ptr arg0_va, s32 arg1) {
    ds_ptr mark;
    ds_ptr v1_va;
    ds_ptr v2_va;
    ds_ptr p_va;
    Vec3 *v1;
    Vec3 *v2;
    s32 *p;
    ds_ptr f4_va;
    ds_ptr ent_va;
    ds_ptr q_va;
    Vec3 *s;
    s32 ok;

    if ((arg1 == 8) || (arg1 == 9) || (arg1 == 0xa) || (arg1 == 0x19) || (arg1 == 0x1a) || (arg1 == 0x1b) || (arg1 == 0x33)) {
        /* v1, v2 and p are passed by address to the comparison routine as
         * ds_ptr, so place them in the DS scratch arena. */
        mark  = ds_stack_mark();
        v1_va = ds_stack_alloc(0xC);
        v2_va = ds_stack_alloc(0xC);
        p_va  = ds_stack_alloc(0x8);
        v1 = DS_PTR(Vec3, v1_va);
        v2 = DS_PTR(Vec3, v2_va);
        p  = DS_PTR(s32, p_va);
        p[0] = 0;
        p[1] = 0;

        /* ldr [arg0+4] -> f4; alloc(f4 + 0x5e0) -> ent. */
        f4_va  = DS_FIELD_R(ds_ptr, arg0_va, 4);
        ent_va = (ds_ptr) func_0202cb44((ds_ptr) ((u32) f4_va + 0x5e0));
        DS_FIELD_W(s32, f4_va, 0x28, DS_FIELD_R(s32, DS_ADDR(data_021019d8), 0) + 1);
        DS_FIELD_W(s32, ent_va, 0x28, DS_FIELD_R(s32, DS_ADDR(data_021019d8), 0) + 1);
        ok = 0;

        v1->x = DS_FIELD_R(s32, f4_va, 0xb0);
        v1->y = DS_FIELD_R(s32, f4_va, 0xb4);
        v1->z = DS_FIELD_R(s32, f4_va, 0xb8);
        v2->x = DS_FIELD_R(s32, ent_va, 0xb0);
        v2->y = DS_FIELD_R(s32, ent_va, 0xb4);
        v2->z = DS_FIELD_R(s32, ent_va, 0xb8);

        /* Word-width read at the frozen 0x26 flag offset with the low byte
         * isolated, matching the ARM conditional flag test. */
        q_va = DS_FIELD_R(ds_ptr, f4_va, 0x20);
        if (q_va != 0 && (DS_FIELD_R(u32, q_va, 0x26) & 0xFFu) != 0) {
            ok = 1;
        }
        if (ok) {
            Q *q = DS_PTR(Q, q_va);
            s = &q->v;
            if (v1 != s) {
                v1->x = s->x;
                v1->y = s->y;
                v1->z = s->z;
            }
        }

        ok = 0;
        q_va = DS_FIELD_R(ds_ptr, ent_va, 0x20);
        if (q_va != 0 && (DS_FIELD_R(u32, q_va, 0x26) & 0xFFu) != 0) {
            ok = 1;
        }
        if (ok) {
            Q *q = DS_PTR(Q, q_va);
            s = &q->v;
            if (v2 != s) {
                v2->x = s->x;
                v2->y = s->y;
                v2->z = s->z;
            }
        }

        if (func_0200a6c4(v1_va, v2_va, p_va, 2, 1, 0) != 0) {
            ds_stack_restore(mark);
            return 1;
        }
        ds_stack_restore(mark);
    }
    return 0;
}
