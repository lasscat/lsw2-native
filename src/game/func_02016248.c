/* Converted from lsw2-cpp (func_02016248) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Calls an emitter on DS_ADDR(data_021093b0) with a position next to the actor and a unit direction.
 * 1. Actors of kinds 0xd6, 0x5d, 0x68, 0xd5, 0x5c, 0x67 and 0x184 do nothing.
 * 2. When func_02093fd0(func_020917b4(DS_ADDR(data_0210930c))) is 0x11, only kind 0x5b goes on.
 * 3. With an active mount (+0x20, active byte +0x26) the position is the mount's position (+0x04),
 *    raised by the mount word at +0x18 when func_02093fa8 of the same value is 0; the direction
 *    stays zero. Otherwise the position is the actor-local offset (0, 4.0, 2.0) (12-bit fixed point)
 *    rotated, scaled and moved to world space, and the direction is it minus the actor's position.
 * 4. The direction is normalised with the hardware divider and square root; a zero direction is
 *    replaced by the vector DS_GLOBAL(Vec3, data_020ff9b4).
 * 5. Kind 0x5b calls func_02094bf0 (extra argument 3), every other kind func_02094b30. */
enum {
    FIXED_ONE        = 0x1000,
    OFFSET_Y         = 0x4000,
    OFFSET_Z         = 0x2000,
    RESTRICTED_MODE  = 0x11,
    KIND_ALT_EMITTER = 0x5b,
};

typedef struct {
    s32 x, y, z;} Vec3;
typedef struct {
    s32 value;} Fixed;
typedef struct {
    Fixed x, y, z;} Scale;
typedef struct {
    u8 pad00[4];
    Vec3 position;
    u8 pad10[8];
    s32 height;
    u8 pad1c[0xa];
    u8 active;} Mount;
typedef struct {
    u8 pad00[0x20];
    ds_ptr mount;
    u8 pad24[0x68];
    s32 matrix[9];
    Vec3 position;
    Scale scale;
    u16 rotation[4];
    u8 rotationDirty;
    u8 matrixDirty;
    u8 pad_d2[0x140];
    u16 kind;} Actor;

static inline void vec_set(Vec3 *d, const Vec3 *s) {
    if (d != s) {
        d->x = s->x;
        d->y = s->y;
        d->z = s->z;
    }
}

static inline void vec_sub(const Vec3 *a, const Vec3 *b, Vec3 *d) {
    s32 z = a->z - b->z;
    s32 y = a->y - b->y;
    s32 x = a->x - b->x;
    d->x  = x;
    d->y  = y;
    d->z  = z;
}

static inline void vec_normalize(const Vec3 *src, Vec3 *dst) {
    s32 sqrt;
    s64 div;
    s64 t = (s64) ((const s32 *) src)[0] * ((const s32 *) src)[0];

    t += (s64) ((const s32 *) src)[1] * ((const s32 *) src)[1];
    t += (s64) ((const s32 *) src)[2] * ((const s32 *) src)[2];

    /* ARM 0x02b0-0x02fc: W16 DIVCNT, W64 DIV_NUMER (1<<56), W64 DIV_DENOM (t),
     * W16 SQRTCNT, W64 SQRT_PARAM (t<<2), R16 SQRTCNT busy poll, R32 SQRT_RESULT. */
    DS_MMIO_W16(0x04000280u, 2);
    DS_MMIO_W64(0x04000290u, 1LL << 56);
    DS_MMIO_W64(0x04000298u, t);

    DS_MMIO_W16(0x040002B0u, 1);
    DS_MMIO_W64(0x040002B8u, t << 2);

    while (DS_MMIO_R16(0x040002B0u) & 0x8000) {
    }
    sqrt = (s32) DS_MMIO_R32(0x040002B4u);

    /* ARM 0x0300-0x0338: R16 DIVCNT busy poll, R64 DIV_RESULT. */
    while (DS_MMIO_R16(0x04000280u) & 0x8000) {
    }
    div = (s64) DS_MMIO_R64(0x040002A0u);

    div *= sqrt;

    dst->x = (s32) ((div * src->x + (1LL << 44)) >> 45);
    dst->y = (s32) ((div * src->y + (1LL << 44)) >> 45);
    dst->z = (s32) ((div * src->z + (1LL << 44)) >> 45);
}

static inline s32 multiplyFixed(s32 value, const Fixed *scale) {
    return (s32) (((s64) value * scale->value + 0x800) >> 12);
}

/* ARM 0x0104-0x0130: func_01ffa6f8(self+0x8c, self+0xc8) then
 * func_01ffa958(&result, self+0x8c, &offset). result/offset are stack locals
 * whose DS addresses are passed as arguments. */
static inline void worldOffset(ds_ptr result_va, ds_ptr actor_va, ds_ptr offset_va) {
    Vec3 *result = DS_PTR(Vec3, result_va);
    Actor *actor = DS_PTR(Actor, actor_va);
    ds_ptr matrix_va = (u32) actor_va + 0x8cu;
    ds_ptr rotation_va = (u32) actor_va + 0xc8u;
    Fixed x, y, z;
    if (actor->rotationDirty) {
        actor->matrixDirty   = 1;
        actor->rotationDirty = 0;
        func_01ffa6f8(matrix_va, rotation_va);
    }
    func_01ffa958(result_va, matrix_va, offset_va);
    if (actor->scale.x.value != FIXED_ONE || actor->scale.y.value != FIXED_ONE || actor->scale.z.value != FIXED_ONE) {
        x         = actor->scale.x;
        result->x = multiplyFixed(result->x, &x);
        y         = actor->scale.y;
        result->y = multiplyFixed(result->y, &y);
        z         = actor->scale.z;
        result->z = multiplyFixed(result->z, &z);
    }
    result->x += actor->position.x;
    result->y += actor->position.y;
    result->z += actor->position.z;
}

void func_02016248(ds_ptr self_va) {
    Actor *self = (self_va != 0u) ? DS_PTR(Actor, self_va) : NULL;
    u16 kind = self->kind;

    if (kind == 0xd6 || kind == 0x5d || kind == 0x68 || kind == 0xd5 || kind == 0x5c || kind == 0x67 || kind == 0x184) {
        return;
    }
    if (func_02093fd0(game_world_get_level_id(DS_ADDR(data_0210930c))) == RESTRICTED_MODE && self->kind != KIND_ALT_EMITTER) {
        return;
    }
    {
    /* offset(+0x3c), pos(+0x30), dir(+0x24) and the world result(+0x18) are
     * ARM stack locals passed by DS address to the three called functions. */
    ds_ptr stack_mark = ds_stack_mark();
    ds_ptr offset_va = ds_stack_alloc((u32) sizeof(Vec3));
    ds_ptr pos_va    = ds_stack_alloc((u32) sizeof(Vec3));
    ds_ptr dir_va    = ds_stack_alloc((u32) sizeof(Vec3));
    Vec3 *offset = DS_PTR(Vec3, offset_va);
    Vec3 *pos    = DS_PTR(Vec3, pos_va);
    Vec3 *dir    = DS_PTR(Vec3, dir_va);
    Mount *mount;
    u32 useMount;

    useMount = 0;
    offset->x = 0;
    offset->y = OFFSET_Y;
    offset->z = OFFSET_Z;
    pos->x    = 0;
    pos->y    = 0;
    pos->z    = 0;
    dir->x    = 0;
    dir->y    = 0;
    dir->z    = 0;
    mount     = (self->mount != 0u) ? DS_PTR(Mount, self->mount) : NULL;
    if (mount != NULL && mount->active != 0) {
        useMount = 1;
    }
    if (useMount) {
        vec_set(pos, &mount->position);
        if (func_02093fa8(game_world_get_level_id(DS_ADDR(data_0210930c))) == 0) {
            pos->y += mount->height;
        }
    } else {
        Vec3 delta;
        ds_ptr world_va = ds_stack_alloc((u32) sizeof(Vec3));
        Vec3 *world = DS_PTR(Vec3, world_va);
        worldOffset(world_va, self_va, offset_va);
        vec_set(pos, world);
        vec_sub(pos, &self->position, &delta);
        vec_set(dir, &delta);
    }
    if (dir->x == 0 && dir->y == 0 && dir->z == 0) {
        vec_set(dir, DS_PTR(Vec3, DS_ADDR(data_020ff9b4)));
    } else {
        vec_normalize(dir, dir);
    }
    if (self->kind == KIND_ALT_EMITTER) {
        func_02094bf0(DS_ADDR(data_021093b0), pos_va, dir_va, 3);
    } else {
        func_02094b30(DS_ADDR(data_021093b0), pos_va, dir_va);
    }
    ds_stack_restore(stack_mark);
    }
}
