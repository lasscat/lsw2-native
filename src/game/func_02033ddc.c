/* Converted from lsw2-cpp (func_02033ddc) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x02033ddc (632 bytes); reached through the
 * pointer table data_020fdeec (the vtable func_02033d68 installs).
 *
 * Per-frame update of a controller that steers its entity (+0x04) on a
 * state byte (+0x0d):
 *  - state 1: if the entity's animation (+0x40) reports 3, set flag bit 0 and
 *    call func_02004b78(ent, 0x12). Otherwise, if func_0200aef8(entity
 *    position, goal +0x10, radius +0x2c) is nonzero, switch to state 4. Else,
 *    if func_0202cb44 yields another entity and func_0200aef8(entity
 *    position, point +0x1c, 0xa000) is zero, update the entity yaw towards
 *    it (func_0201811c, then func_02018210 with step 0x38e) and take its
 *    position as the new goal with radius 0xf000. Unless the entity's link (+0x2c)
 *    has its byte +0x26 set, push the entity along its heading (+0xca, read
 *    through the sine/cosine table with the frozen lsl #1 twice scale-2 offset)
 *    scaled by the speed at +0x28. Finally the timer at +0x30 counts down and
 *    switches to state 4 when it expires.
 *  - state 4: copy DS_GLOBAL(Vec3, data_020ff9b4) into the entity vector at +0x60, set bit
 *    0x200 of its flags, set flag bit 0 and call func_02004b68.
 */

typedef struct {
    s32 x;
    s32 y;
    s32 z;} Vec3;

typedef struct {
    u16 v;} HalfVal;

typedef struct {
    s32 v;} WordArg;

typedef struct {
    u8 pad0[0x26];
    u8 b26;} Link;

typedef struct {
    u8 pad0[8];
    u32 flags;      /* +0x08 */
    u8 pad_c[0x2c - 0xc];
    ds_ptr link; /* +0x2c */
    u8 pad_30[0x40 - 0x30];
    u8 anim[0x20];  /* +0x40 */
    Vec3 vel;       /* +0x60 */
    u8 pad_6c[0xb0 - 0x6c];
    Vec3 pos;       /* +0xb0 */
    u8 pad_bc[0xca - 0xbc];
    u16 ang;        /* +0xca */
    u8 pad_cc[0x5e0 - 0xcc];
    u8 sub5e0[4];   /* +0x5e0 */} Entity;

typedef struct {
    u8 pad0[4];
    ds_ptr ent; /* +0x04 */
    u32 pad8;
    u8 flag_c;      /* +0x0c */
    u8 state;       /* +0x0d */
    u8 pad_e[2];
    Vec3 goal;      /* +0x10 */
    Vec3 point1c;   /* +0x1c */
    s32 speed;      /* +0x28 */
    WordArg radius; /* +0x2c */
    u16 timer;      /* +0x30 */} Obj;

enum {
    STATE_MOVE       = 1,
    STATE_DONE       = 4,
    ANIM_RESULT_STOP = 3,
    FLAG_C_BIT0      = 1,
    ENT_FLAG_200     = 0x200,
    NEAR_RADIUS      = 0xa000,
    GOAL_RADIUS      = 0xf000,
    TURN_STEP        = 0x38e,
    MOVE_BLEND       = 0x4b,
};

static inline void vec_set(Vec3 *d, const Vec3 *s) {
    if (d != s) {
        d->x = s->x;
        d->y = s->y;
        d->z = s->z;
    }
}

static inline s32 FX_MUL(s32 a, s32 b) {
    return (s32) (((s64) a * b + 0x800) >> 12);
}

void func_02033ddc(ds_ptr o_va) {
    Obj *o = DS_PTR(Obj, o_va);
    switch (o->state) {
        case STATE_MOVE: {
            ds_ptr ent_va = o->ent;
            ds_ptr mark = ds_stack_mark();
            ds_ptr other_va;
            s32 hit;
            s32 blocked;

            if (func_0204fa30((u32) ent_va + 0x40u) == ANIM_RESULT_STOP) {
                o->flag_c |= FLAG_C_BIT0;
                func_02004b78(ent_va, 0x12);
                ds_stack_restore(mark);
                return;
            }
            if (func_0200aef8((u32) ent_va + 0xb0u, (u32) o_va + 0x10u,
                             o->radius.v) == 0) {
                other_va = (ds_ptr) func_0202cb44((u32) ent_va + 0x5e0u);
                hit = 0;
                if (other_va != 0u) {
                    if (func_0200aef8((u32) ent_va + 0xb0u, (u32) o_va + 0x1cu,
                                     NEAR_RADIUS) == 0) {
                        hit = 1;
                    }
                }
                if (hit) {
                    ds_ptr yaw_va = ds_stack_alloc((u32) sizeof(u16));
                    u16 yaw;
                    u16 turn = (u16) TURN_STEP;

                    /* ARM passes sp+2 (a local halfword) as a DS address. */
                    func_0201811c(yaw_va, ent_va, other_va, 0);
                    yaw = DS_FIELD_R(u16, yaw_va, 0);
                    func_02018210(ent_va, yaw, turn);
                    vec_set(&o->goal, DS_PTR(Vec3, (u32) other_va + 0xb0u));
                    o->radius.v = GOAL_RADIUS;
                }
                blocked = 0;
                {
                    ds_ptr link_va = DS_FIELD_R(ds_ptr, ent_va, 0x2c);
                    if (link_va != 0u && DS_FIELD_R(u8, link_va, 0x26) != 0u) {
                        blocked = 1;
                    }
                }
                if (!blocked) {
                    /* ARM builds v at sp+8 and passes its DS address. Table
                     * entries are halfwords: sin = (ang>>4) lsl #2 bytes;
                     * cos = ((ang>>4) lsl #1, +1) lsl #1 bytes. Both scale-2
                     * lsl #1 steps are preserved exactly (no 2->1 change). */
                    ds_ptr v_va = ds_stack_alloc(12u);
                    u32 ang = (u32) DS_FIELD_R(u16, ent_va, 0xca);
                    u32 ang4 = ang >> 4;
                    u32 sin_off = ang4 << 2;
                    u32 cos_off = (((ang4 << 1) + 1u) << 1);
                    s32 sin_v = (s32) DS_FIELD_R(s16, DS_ADDR(data_020f88c4), sin_off);
                    s32 cos_v = (s32) DS_FIELD_R(s16, DS_ADDR(data_020f88c4), cos_off);

                    DS_FIELD_W(s32, v_va, 4, 0);
                    DS_FIELD_W(s32, v_va, 0, FX_MUL(o->speed, sin_v));
                    DS_FIELD_W(s32, v_va, 8, FX_MUL(o->speed, cos_v));
                    func_02017ee4(ent_va, v_va, MOVE_BLEND);
                }
                if (o->timer == 0) {
                    ds_stack_restore(mark);
                    return;
                }
                o->timer--;
                if (o->timer == 0) {
                    o->state = STATE_DONE;
                }
            } else {
                o->state = STATE_DONE;
            }
            ds_stack_restore(mark);
            break;
        }
        case STATE_DONE:
            vec_set(DS_PTR(Vec3, (u32) o->ent + 0x60u),
                    DS_PTR(Vec3, DS_ADDR(data_020ff9b4)));
            DS_FIELD_W(u32, o->ent, 0x08,
                       DS_FIELD_R(u32, o->ent, 0x08) | ENT_FLAG_200);
            o->flag_c |= FLAG_C_BIT0;
            func_02004b68(o->ent, 1, o->ent, 2);
            break;
    }
}
