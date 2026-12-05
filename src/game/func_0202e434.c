/* Converted from lsw2-cpp (func_0202e434) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    s32 x, y, z;} Vec3;
typedef struct {
    u16 value;} Angle;
typedef struct {
    u8 pad_00[0x28];
    s32 f28;
    u8 pad_2c[0x84];
    Vec3 pos;} Actor;

enum {
    QUARTER_TURN = 0x4000, /* 16-bit angle: 0x10000 = full turn (4096-entry sin/cos table) */
    FX32_SHIFT   = 12,     /* 20.12 fixed-point fraction bits */
};

/* sin/cos pairs indexed by (angle >> 4) * 2: [2i] = sin, [2i + 1] = cos */

static inline void vec_add(Vec3 *out, const Vec3 *a, const Vec3 *b) {
    s32 z  = a->z + b->z;
    s32 y  = a->y + b->y;
    s32 x  = a->x + b->x;
    out->x = x;
    out->y = y;
    out->z = z;
}

/* ARM 0x08c..0x0b4: r3 = literal data_020f88c4; i2 = (yaw>>4)*2;
 * ldrsh [r3, i2*2] and [r3, (i2+1)*2] are the two s16 table reads. */
static inline void make_matrix(ds_ptr m_va, u16 yaw) {
    s32 i2 = (yaw >> 4) * 2;
    func_020c8244(m_va,
                  DS_FIELD_R(s16, DS_ADDR(data_020f88c4), i2 * 2),
                  DS_FIELD_R(s16, DS_ADDR(data_020f88c4), (i2 + 1) * 2));
}

/*
 * Places a point a random 10..25 units (fx32) from the target object that
 * func_0202cb44 returns for arg0 + 0x5e0. The direction is the yaw that
 * func_0201807c computes between the two objects, plus or minus QUARTER_TURN
 * on a coin flip (func_02062a7c(lo, hi) returns a random integer in
 * [lo, hi]). The offset (0, 0, dist) is rotated by the 3x3 matrix built from
 * that yaw (func_01ffa958 multiplies a vector by it) and added to the target
 * position. If func_0202db94(from, pos) returns nonzero, arg0->f28 is set to
 * DS_GLOBAL(s32, data_021019d8) + 1 and, when func_0200a6c4 also returns 0, a 0x40-byte
 * object from func_0205e80c is set up at the point by func_02032b44 (owner
 * arg0); a failed allocation just returns. Otherwise func_0202dc70(arg0, 2, 1)
 * runs.
 *
 * Every stack slot ARM hands to a called function as an address (yaw, matrix,
 * offset, world vector, from/pos vectors, the two-word p) is allocated in the
 * DS scratch stack; DS_PTR gives the host view for local writes and the DS VA
 * is passed to the call. ds_stack_restore precedes every return.
 */
ds_ptr func_0202e434(ds_ptr arg0_va) {
    Actor *arg0 = (arg0_va != 0u) ? DS_PTR(Actor, arg0_va) : NULL;
    ds_ptr target_va;
    Actor *target;
    ds_ptr mark;
    ds_ptr yaw_va, m_va, off_va, world_va, from_va, pos_va, p_va;
    u16 *yaw_p;
    s32 *off;
    s32 *world;
    Vec3 *w;
    Vec3 *from;
    Vec3 *pos;
    s32 *p;
    Angle yaw;
    s32 d;
    ds_ptr mem;
    s32 limit;
    s32 speed;

    mark     = ds_stack_mark();
    yaw_va   = ds_stack_alloc((u32)sizeof(u16));           /* sp+0x26 */
    m_va     = ds_stack_alloc((u32)(9 * sizeof(s32)));     /* sp+0x68 */
    off_va   = ds_stack_alloc((u32)(3 * sizeof(s32)));     /* sp+0x5c */
    world_va = ds_stack_alloc((u32)(3 * sizeof(s32)));     /* sp+0x38 */
    from_va  = ds_stack_alloc((u32)sizeof(Vec3));          /* sp+0x44 */
    pos_va   = ds_stack_alloc((u32)sizeof(Vec3));          /* sp+0x50 */
    p_va     = ds_stack_alloc((u32)(2 * sizeof(s32)));     /* sp+0x30 */
    yaw_p    = DS_PTR(u16, yaw_va);
    off      = DS_PTR(s32, off_va);
    world    = DS_PTR(s32, world_va);
    from     = DS_PTR(Vec3, from_va);
    pos      = DS_PTR(Vec3, pos_va);
    p        = DS_PTR(s32, p_va);

    /* ARM 0x00c: r0 = r5+0x5e0; bl func_0202cb44 (returns s32 DS address). */
    target_va = (ds_ptr)(u32) func_0202cb44(arg0_va + 0x5E0);
    target    = DS_PTR(Actor, target_va);
    /* ARM 0x018: r0=&yaw, r1=target, r2=r5+0xb0, r3=0; bl func_0201807c. */
    func_0201807c((s32) yaw_va, (s32) target_va, arg0_va + 0xB0, 0);
    yaw.value = *yaw_p; /* ldrh r0,[sp,#0x26] */
    if (func_02062a7c(0, 1) == 1) {
        yaw.value = (u16) (yaw.value + QUARTER_TURN); /* ARM 0x050: add r0,#0x4000 */
    } else {
        yaw.value = (u16) (yaw.value - QUARTER_TURN); /* ARM 0x074: sub r0,#0x4000 */
    }
    *yaw_p = yaw.value; /* strh r0,[sp,#0x26] */
    make_matrix(m_va, yaw.value); /* ARM 0x0b4: bl func_020c8244(m,sin,cos) */

    d = func_02062a7c(10, 25); /* ARM 0x0c0 */
    off[0] = 0;                 /* ARM 0x0d8: str ip,[sp,#0x5c] */
    off[1] = 0;                 /* ARM 0x0dc: str ip,[sp,#0x60] */
    off[2] = d << FX32_SHIFT;   /* ARM 0x0c4/0x0e0: lsl r3,r0,#12; str r3,[sp,#0x64] */
    func_01ffa958(world_va, m_va, off_va); /* ARM 0x0e4 */

    /* ARM 0x0e8..0x118: world[] + target->pos[0xb0/0xb4/0xb8] -> pos[]. */
    w = (Vec3 *) world;
    vec_add(pos, w, &target->pos);
    /* ARM 0x11c..0x134: from[] = arg0->pos[0xb0/0xb4/0xb8]. */
    from->x = arg0->pos.x;
    from->y = arg0->pos.y;
    from->z = arg0->pos.z;
    if (func_0202db94(from_va, pos_va) != 0) { /* ARM 0x138 */
        p[0] = 0; /* ARM 0x154/0x158: str r1,[r2], [r2,#4] */
        p[1] = 0;
        arg0->f28 = DS_GLOBAL(s32, data_021019d8) + 1; /* ARM 0x144/0x14c/0x15c/0x160 */
        if (func_0200a6c4(from_va, pos_va, p_va, 2, 7, 1) == 0) { /* ARM 0x180 */
            mem = func_0205e80c(0x40, 1, 4); /* ARM 0x198: r0 returned */
            if (mem == 0) { /* ARM 0x19c: cmp r0,#0; popeq */
                ds_stack_restore(mark);
                return 0u;
            }
            limit = -0x1000; /* ARM 0x1b4: rsb r4,r4,#0 */
            speed = 0x2000;  /* ARM 0x1bc: mov r3,#0x2000 */
            /* ARM 0x1e4: mem, arg0(r1), pos(r2), speed(r3), then
             * stack 1, 0, 6, 0, limit; speed/limit also spilled at sp+0x28/+0x2c. */
            func_02032b44(mem, (s32) arg0_va, pos_va, speed, 1, 0, 6, 0, limit);
            ds_stack_restore(mark);
            return mem;
        }
    }
    mem = func_0202dc70((s32) arg0_va, 2, 1); /* ARM 0x1fc: r0=r5, r1=2, r2=1 */
    ds_stack_restore(mark);
    return mem;
}
