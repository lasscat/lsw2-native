/* Converted from lsw2-cpp (func_02022754) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Constructor for the entity kinds that the object factory func_02015138
 * routes here (kinds 84, 85, 110, 140, 168, 304, 305, 306 and 349, each in a
 * 0x24c-byte allocation). It runs the common entity constructor
 * func_02011384, installs this class's vtable (DS_ADDR(data_020fd810)), clears the
 * class's own state and saves the current yaw.
 *
 * Kind 0x15d also spawns five child objects (factory kinds 0x158..0x15c) at
 * this object's position, rotated by its yaw, and records for each child the
 * child's sub-object angle plus this object's yaw (func_02022fa0 later reads
 * these angles back). Every other kind sets flag bits 0x120 and 0x1000000
 * and byte f42 = 2; all but kind 0x54 also replace f84 and the callback.
 * Returns the constructed object.
 *
 * The angle helpers return their result through a caller-provided temporary;
 * that copy is what places the halfword stack temporaries of the original.
 *
 * `self`, the factory result and child->sub are 32-bit DS addresses; translate
 * with DS_PTR at the point of access. The three stack buffers that ARM passes
 * to func_020accac / func_02015138 as addresses live in the DS scratch stack.
 */
enum {
    KIND_WITH_CHILDREN  = 0x15d, /* spawns NUM_CHILDREN children */
    KIND_KEEPS_CALLBACK = 0x54,  /* keeps the base constructor's f84/callback */
    KIND_6E             = 0x6e,  /* gets flag bit 0x4000000 */
    FIRST_CHILD_KIND    = 0x158, /* child i is factory kind 0x158 + i */
    NUM_CHILDREN        = 5,
    F84_VALUE           = 0x13,
    XFORM_WORD_VALUE    = 0x1000, /* stored to transform record +0x30..+0x38 */
};

typedef struct {
    s32 x, y, z;} Vec;

typedef struct {
    u16 v;} Angle;

typedef struct {
    u8 pre[0x24];
    Vec pos;
    s32 s[3];
    u16 w[4];
    u8 f[2];} Tpl;

typedef struct {
    u8 pad00[0x34];
    Angle yaw;} Sub20;

typedef struct Entity {
    ds_ptr vtbl;
    u8 p4[4];
    u32 flags;
    u8 pc[4];
    ds_ptr callback;
    u8 p14[0xc];
    ds_ptr sub;
    u8 p24[0x1e];
    u8 b42;
    u8 p43[0x41];
    s32 f84;
    u8 p88[0x28];
    Vec pos;
    u8 pbc[0xe];
    Angle yaw;
    u8 pcc[0x5];
    u8 pos_changed; /* set to 1 when pos is rewritten */
    u8 pd2[0x144];
    u8 b216;
    u8 b217;
    s32 f218;
    s32 f21c;
    s32 f220;
    s32 f224;
    ds_ptr children[5];
    Angle child_angle[5];
    Angle saved_yaw;} Entity;

static inline void set_angle(Angle *d, Angle s) {
    d->v = s.v;
}

static inline Angle angle_copy(const Angle *a, Angle *r) {
    r->v = a->v;
    return *r;
}

static inline Angle angle_add(const Angle *a, Angle b, Angle *r) {
    r->v = a->v + b.v;
    return *r;
}

ds_ptr func_02022754(ds_ptr self, u32 type, u32 flags, ds_ptr transform) {
    Entity *e;
    ds_ptr own_pos;
    ds_ptr child_va;
    Entity *child;
    s32 i;
    u32 pos_differs;
    ds_ptr mark;
    ds_ptr angles_va;
    ds_ptr words_va;
    ds_ptr child_xform_va;
    u16 *xform_angles;
    s32 *xform_words;
    Tpl *child_xform;
    Sub20 *child_sub[5];
    Sub20 *sub_ref[5];
    Angle sum;
    Angle yaw_tmp;

    e    = DS_PTR(Entity, self);
    mark = ds_stack_mark();

    func_02011384(self, type, flags, (s32) transform);
    DS_FIELD_W(ds_ptr, self, 0, DS_ADDR(data_020fd810)); /* ARM 0x01c: str r0,[sl] */
    e->f218     = 0;  /* ARM 0x020: str r9,[sl,#0x218] */
    e->f21c     = 0;
    e->b216     = 0;
    e->b217     = 0;
    e->f224     = 0;
    e->f220     = 0;
    e->saved_yaw = angle_copy(&e->yaw, &yaw_tmp); /* ARM 0x048: strh r2,[r0+0x246] */
    if (type == KIND_WITH_CHILDREN) {
        e->f84      = F84_VALUE;                  /* ARM 0x05c: str r1,[sl,#0x84] */
        e->callback = DS_ADDR(func_02022bbc);     /* ARM 0x060: str r0,[sl,#0x10] */
        e->flags   |= 0x200;                      /* ARM 0x06c/0x070 ldr/orr/str [sl,#8] */
        own_pos = self + 0xB0;                    /* ARM 0x068: r8 = sl+0xb0 (Entity.pos) */

        /* Stack buffers passed as DS addresses to func_020accac / func_02015138:
         * ARM sp+8 (u16[4]), sp+0x10 (s32[3]), sp+0x44 (Tpl). */
        angles_va       = ds_stack_alloc((u32)(4 * sizeof(u16)));
        words_va        = ds_stack_alloc((u32)(3 * sizeof(s32)));
        child_xform_va  = ds_stack_alloc((u32)sizeof(Tpl));
        xform_angles    = DS_PTR(u16, angles_va);
        xform_words     = DS_PTR(s32, words_va);
        child_xform     = DS_PTR(Tpl, child_xform_va);
        DS_UNUSED(child_xform);

        for (i = 0; i < NUM_CHILDREN; i++) {
            xform_words[0]  = XFORM_WORD_VALUE;  /* ARM 0x088/0x08c/0x090: str r7 */
            xform_words[1]  = XFORM_WORD_VALUE;
            xform_words[2]  = XFORM_WORD_VALUE;
            xform_angles[0] = 0;                 /* ARM 0x094: strh r6,[sp,#8] */
            xform_angles[1] = e->yaw.v;          /* ARM 0x0a4: strh r2,[sp,#0xa] */
            xform_angles[2] = 0;                 /* ARM 0x0b0: strh r6,[sp,#0xc] */
            func_020accac(child_xform_va, own_pos, angles_va, words_va); /* ARM 0x0b4 */
            child_va = func_02015138((u32)(FIRST_CHILD_KIND + i), 0, child_xform_va); /* ARM 0x0c4 */
            child = DS_PTR(Entity, child_va);
            e->children[i] = child_va;           /* ARM 0x0c8/0x0cc: str r0,[sl+i*4+0x228] */

            /* ldr r1,[r8]; ldr r2,[child,#0xb0]; cmp... -> pos_differs */
            if ((child->pos.x != DS_PTR(Vec, own_pos)->x) ||
                (child->pos.y != DS_PTR(Vec, own_pos)->y) ||
                (child->pos.z != DS_PTR(Vec, own_pos)->z)) {
                pos_differs = 1;
            } else {
                pos_differs = 0;
            }
            if (pos_differs != 0) {
                if (child_va + 0xB0 != own_pos) { /* ARM 0x104/0x108: cmp r2,r8 */
                    child->pos.x = DS_PTR(Vec, own_pos)->x; /* ARM 0x110 */
                    child->pos.y = DS_PTR(Vec, own_pos)->y;
                    child->pos.z = DS_PTR(Vec, own_pos)->z;
                }
                child->pos_changed = 1;          /* ARM 0x124: strb fp,[r0,#0xd1] */
            }

            /* ldr r3,[child+0x20] = child->sub; stored to two stack slots. */
            child_sub[i] = DS_PTR(Sub20, child->sub);
            sub_ref[i]   = child_sub[i];
            /* ldrh r1,[sub,#0x34]; add r0,r1,yaw; strh [sl+i*2+0x23c]. */
            set_angle(&e->child_angle[i], angle_add(&sub_ref[i]->yaw, e->yaw, &sum));
        }
        ds_stack_restore(mark);
        return self;
    }
    if (type != KIND_KEEPS_CALLBACK) {
        e->f84      = F84_VALUE;
        e->callback = DS_ADDR(func_020230b0); /* ARM literal 0x1f8 */
    }
    e->flags |= 0x120;      /* ARM 0x1a4/0x1a8: orr r1,#0x120 */
    e->flags |= 0x1000000;  /* ARM 0x1ac: orr r1,#0x1000000 */
    e->b42    = 2;          /* ARM 0x1b4: strb r1,[sl,#0x42] */
    if (type == KIND_WITH_CHILDREN) { /* unreachable here; kept from the original */
        e->flags &= ~0x120;
    } else if (type == KIND_6E) {
        e->flags |= 0x4000000; /* ARM 0x1d8: orreq r0,#0x4000000 */
    }
    ds_stack_restore(mark);
    return self;
}
