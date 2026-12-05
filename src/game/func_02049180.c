/* Converted from lsw2-cpp (func_02049180) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    s32 x, y, z;} Vec3;
typedef struct {
    s32 value;} Fixed;
typedef struct {
    Fixed x, y, z;} Scale;
typedef struct {
    u16 mode;
    u16 pad;
    u32 result;
    u64 input;} CPRegs;

/* Declarations only: unknown virtuals keep their observed vtable slots. */
typedef struct Actor {
    ds_ptr vtable;
    u8 unknown04[8];
    u16 kind;
    u8 unknown0e[0x7e];
    s32 matrix[9];
    Vec3 position;
    Scale scale;
    u16 rotation[4];
    u8 rotationDirty;
    u8 matrixDirty;
    u8 unknownd2[0x5e9];
    u8 variant;} Actor;
typedef struct {
    u8 unknown00[0x1bc];
    Vec3 start;
    Vec3 end;} Link;
typedef struct {
    ds_ptr link;
    s32 height;
    u8 corner;} Segment;
typedef struct {
    ds_ptr owner;
    u32 unknown04;
    Segment segs[8];
    u8 count;} Chain;
typedef struct {
    u8 unknown00[4];
    ds_ptr actor;
    u8 unknown08[0x2c];
    ds_ptr chain;} Self;

static inline void vec_set(Vec3 *d, const Vec3 *s) {
    if (d != s) {
        d->x = s->x;
        d->y = s->y;
        d->z = s->z;
    }
}
static inline void vec_sub(Vec3 *out, const Vec3 *a, const Vec3 *b) {
    s32 z  = a->z - b->z;
    s32 y  = a->y - b->y;
    s32 x  = a->x - b->x;
    out->x = x;
    out->y = y;
    out->z = z;
}
static inline Vec3 *vec_init(Vec3 *v, s32 x, s32 y, s32 z) {
    v->x = x;
    v->y = y;
    v->z = z;
    return v;
}
static inline s32 multiplyFixed(s32 value, const Fixed *scale) {
    return (s32) (((s64) value * scale->value + 0x800) >> 12);
}
static inline Vec3 *worldOffset(Vec3 *result, ds_ptr actor, const Vec3 *offset) {
    Actor *a = DS_PTR(Actor, actor);
    if (a->rotationDirty) {
        a->matrixDirty   = 1;
        a->rotationDirty = 0;
        func_01ffa6f8((ds_ptr)((u32)actor + 0x8cu), (ds_ptr)((u32)actor + 0xc8u));
    }
    func_01ffa958(ds_host_to_va(result), (ds_ptr)((u32)actor + 0x8cu), ds_host_to_va(offset));
    if (a->scale.x.value != 0x1000 || a->scale.y.value != 0x1000 || a->scale.z.value != 0x1000) {
        Fixed x   = a->scale.x;
        result->x = multiplyFixed(result->x, &x);
        Fixed y   = a->scale.y;
        result->y = multiplyFixed(result->y, &y);
        Fixed z   = a->scale.z;
        result->z = multiplyFixed(result->z, &z);
    }
    result->x += a->position.x;
    result->y += a->position.y;
    result->z += a->position.z;
    return result;
}
static inline void releaseTo(ds_ptr actor, ds_ptr other) {
    DS_VCALL(actor, 0x40u, void (*)(ds_ptr, ds_ptr), actor, other);
}
static inline void setLink(ds_ptr link, const Vec3 *start, const Vec3 *end) {
    vec_set(DS_PTR(Vec3, (u32)link + 0x1bcu), start);
    vec_set(DS_PTR(Vec3, (u32)link + 0x1c8u), end);
}
static inline void destroyChain(ds_ptr self_va) {
    ds_ptr chain = DS_FIELD_R(ds_ptr, self_va, 0x34u);
    if (chain != 0u) {
        func_0204a0c4(chain);
        func_0205e84c((s32)chain);
    }
    DS_FIELD_W(ds_ptr, self_va, 0x34u, 0u);
}

void func_02049180(ds_ptr self_va) {
    ds_ptr mark = ds_stack_mark();
    ds_ptr corners_va = ds_stack_alloc(sizeof(Vec3) * 5);
    ds_ptr size_va    = ds_stack_alloc(sizeof(Vec3));
    ds_ptr cur_va     = ds_stack_alloc(sizeof(Vec3));
    ds_ptr prev_va    = ds_stack_alloc(sizeof(Vec3));
    ds_ptr tmp_va     = ds_stack_alloc(sizeof(Vec3));
    ds_ptr box_va     = ds_stack_alloc(sizeof(Vec3));
    ds_ptr p0_va      = ds_stack_alloc(sizeof(Vec3));
    ds_ptr q_va       = ds_stack_alloc(sizeof(Vec3));
    ds_ptr qs_va      = ds_stack_alloc(sizeof(Vec3));
    ds_ptr w0_va      = ds_stack_alloc(sizeof(Vec3));
    ds_ptr w1_va      = ds_stack_alloc(sizeof(Vec3));
    ds_ptr lastPos_va = ds_stack_alloc(sizeof(Vec3));
    ds_ptr last_va    = ds_stack_alloc(sizeof(Vec3));
    ds_ptr lastScaled_va = ds_stack_alloc(sizeof(Vec3));
    ds_ptr d_va       = ds_stack_alloc(sizeof(Vec3));
    Vec3 *corners = DS_PTR(Vec3, corners_va);
    Vec3 *size    = DS_PTR(Vec3, size_va);
    Vec3 *cur     = DS_PTR(Vec3, cur_va);
    Vec3 *prev    = DS_PTR(Vec3, prev_va);
    Vec3 *tmp     = DS_PTR(Vec3, tmp_va);
    Vec3 *q       = DS_PTR(Vec3, q_va);
    Vec3 *w0      = DS_PTR(Vec3, w0_va);
    Vec3 *w1      = DS_PTR(Vec3, w1_va);
    Vec3 *lastPos = DS_PTR(Vec3, lastPos_va);
    Vec3 *last    = DS_PTR(Vec3, last_va);
    Vec3 *d       = DS_PTR(Vec3, d_va);
    ds_ptr chain_va = DS_FIELD_R(ds_ptr, self_va, 0x34u);
    Chain *chain = DS_PTR(Chain, chain_va);
    ds_ptr actor = chain->owner;
    ds_ptr owner = actor;
    Segment *seg;
    int i;
    Segment *prevSeg;
    ds_ptr link;
    Vec3 *a;
    Vec3 *b;
    s32 count;

    vec_init(&corners[0], -0x1000, 0, -0x1000);
    vec_init(&corners[1],  0x1000, 0, -0x1000);
    vec_init(&corners[2],  0x1000, 0,  0x1000);
    vec_init(&corners[3], -0x1000, 0,  0x1000);
    vec_init(size, 0, 0, 0);
    vec_init(&corners[4], 0, 0, 0);

    count = DS_FIELD_R(u8, chain_va, 0x68u);
    if (DS_PTR(Actor, owner)->kind == 2 && DS_PTR(Actor, owner)->variant == 0x54) {
        vec_set(size, vec_init(tmp, 0x2000, 0, 0x5000));
        func_0204a124(box_va, size_va, (ds_ptr)((u32)actor + 0xbcu));
        if (func_02049cf4(self_va, box_va)) {
            releaseTo(owner, DS_FIELD_R(ds_ptr, self_va, 0x4u));
            destroyChain(self_va);
            ds_stack_restore(mark);
            return;
        }
        {
            Segment *s = &chain->segs[count - 1];
            ds_ptr l = s->link;
            s64 t;
            u64 input;
            vec_sub(d, DS_PTR(Vec3, (u32)l + 0x1c8u), DS_PTR(Vec3, (u32)l + 0x1bcu));
            t  = (s64) d->z * d->z;
            t  = (s64) d->x * d->x + (s64) d->y * d->y + t;
            input = (u64) t << 2;
            DS_MMIO_W16(DS_REG_SQRTCNT, 1u);
            DS_MMIO_W32(0x40002b8u, (u32)input);
            DS_MMIO_W32(0x40002bcu, (u32)(input >> 32));
            while (DS_MMIO_R16(DS_REG_SQRTCNT) & 0x8000u) {
            }
            if (((s32)(DS_MMIO_R32(DS_REG_SQRT_RESULT) + 1u) >> 1) >= 0x2d000) {
                func_020b9584(0xafu, (ds_ptr)((u32)l + 0x1bcu));
                destroyChain(self_va);
                ds_stack_restore(mark);
                return;
            }
        }
    }
    func_02049854(self_va);

    seg = &chain->segs[0];
    func_0204a124(p0_va, ds_host_to_va(&corners[seg->corner]), size_va);
    func_0200d6d0(cur_va, p0_va, seg->height);
    for (i = 0; i < count - 1; i++) {
        prev->x  = cur->x;
        prev->y  = cur->y;
        prev->z  = cur->z;
        prevSeg = seg;
        seg     = &chain->segs[i + 1];
        func_0204a124(qs_va, ds_host_to_va(&corners[seg->corner]), size_va);
        func_0200d6d0(q_va, qs_va, seg->height);
        vec_set(cur, q);
        a    = worldOffset(w0, actor, prev);
        b    = worldOffset(w1, actor, cur);
        link = prevSeg->link;
        setLink(link, a, b);
        func_02001b28(link);
    }
    seg = &chain->segs[count - 1];
    func_0204a124(lastScaled_va, ds_host_to_va(&corners[seg->corner]), size_va);
    func_0200d6d0(last_va, lastScaled_va, seg->height);
    a    = worldOffset(lastPos, actor, last);
    link = seg->link;
    setLink(link, a, DS_PTR(Vec3, (u32)DS_FIELD_R(ds_ptr, self_va, 0x4u) + 0xb0u));
    func_02001b28(link);
    ds_stack_restore(mark);
}
