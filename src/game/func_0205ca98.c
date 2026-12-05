/* Converted from lsw2-cpp (func_0205ca98) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Places one attached target (targets[req->slot - FIRST_SLOT]) relative to a transform.
 * Sets the target's active byte from req->flag. Rebuilds the transform's matrix first when its
 * rotationDirty byte is set (func_01ffa6f8 from the rotation; matrixDirty is then set).
 * First slot: position = matrix * (req->offset scaled by xf->scale, func_0204a124);
 * the rotation is left alone.
 * Other slots: position = (matrix * req->offset), scaled per axis by xf->scale (20.12 fixed point,
 * skipped when all three are FX_ONE), plus xf->position; rotation = req->rotation + xf->rotation,
 * per axis in 16 bits.
 */

typedef struct {
    s32 x, y, z;} Vec3;
typedef struct {
    u16 v;} Angle;
typedef struct {
    Angle x, y, z;} Rot3;
typedef struct {
    s32 matrix[9];
    Vec3 position;
    Vec3 scale;
    Rot3 rotation;
    u16 pad;
    u8 rotationDirty;
    u8 matrixDirty;} Transform;
typedef struct {
    Vec3 offset;
    u8 flag;
    u8 unknown0d[2];
    u8 slot;
    u8 unknown10[0xc];
    Rot3 rotation;} Request;
typedef struct {
    u8 unknown00[4];
    Vec3 position;
    u8 unknown10[0x16];
    u8 active;
    u8 unknown27;
    Rot3 rotation;} Target;

enum {
    FIRST_SLOT   = 2,
    FX_ONE       = 0x1000,
    FX_HALF      = 0x800,
    FX_FRAC_BITS = 12,
};

static inline void vec_set(Vec3 *d, const Vec3 *s) {
    if (d != s) {
        d->x = s->x;
        d->y = s->y;
        d->z = s->z;
    }
}

typedef struct {
    s32 value;} Fixed;

static inline s32 multiplyFixed(s32 value, const Fixed *scale) {
    return (s32) (((s64) value * scale->value + FX_HALF) >> FX_FRAC_BITS);
}

static inline void updateMatrix(Transform *xf) {
    if (xf->rotationDirty) {
        xf->matrixDirty   = 1;
        xf->rotationDirty = 0;
        func_01ffa6f8(ds_host_to_va(xf->matrix), ds_host_to_va(&xf->rotation));
    }
}

static inline Vec3 *scaledOffset(Vec3 *result, Vec3 *tmp, Transform *xf, const Vec3 *offset) {
    updateMatrix(xf);
    func_0204a124(ds_host_to_va(tmp), ds_host_to_va(offset), ds_host_to_va(&xf->scale));
    func_01ffa958(ds_host_to_va(result), ds_host_to_va(xf), ds_host_to_va(tmp));
    return result;
}

static inline Vec3 *worldOffset(Vec3 *result, Transform *xf, const Vec3 *offset) {
    Fixed x, y, z;
    updateMatrix(xf);
    func_01ffa958(ds_host_to_va(result), ds_host_to_va(xf), ds_host_to_va(offset));
    if (xf->scale.x != FX_ONE || xf->scale.y != FX_ONE || xf->scale.z != FX_ONE) {
        x         = *(Fixed *) &xf->scale.x;
        result->x = multiplyFixed(result->x, &x);
        y         = *(Fixed *) &xf->scale.y;
        result->y = multiplyFixed(result->y, &y);
        z         = *(Fixed *) &xf->scale.z;
        result->z = multiplyFixed(result->z, &z);
    }
    result->x += xf->position.x;
    result->y += xf->position.y;
    result->z += xf->position.z;
    return result;
}

static inline void rotAdd3(Rot3 *r, const Rot3 *a, const Rot3 *pb) {
    Rot3 b;
    /* copied z, y, x: this order gives the target's register assignment */
    b.z    = pb->z;
    b.y    = pb->y;
    b.x    = pb->x;
    r->x.v = a->x.v + b.x.v;
    r->y.v = a->y.v + b.y.v;
    r->z.v = a->z.v + b.z.v;
}

static inline void angle_set(Angle *d, Angle v) {
    d->v = v.v;
}

void func_0205ca98(ds_ptr targets_va, ds_ptr req_va, ds_ptr xf_va) {
    ds_ptr *targets = (targets_va != 0u) ? DS_PTR(ds_ptr, targets_va) : NULL;
    Request *req = (req_va != 0u) ? DS_PTR(Request, req_va) : NULL;
    Transform *xf = (xf_va != 0u) ? DS_PTR(Transform, xf_va) : NULL;
    ds_ptr locals_mark = ds_stack_mark();
    u8 *base = DS_PTR(u8, ds_stack_alloc(0x44));
    Vec3 *pos1 = (Vec3 *) (base + 0x20);
    Vec3 *tmp = (Vec3 *) (base + 0x2c);
    Vec3 *pos0 = (Vec3 *) (base + 0x38);
    s32 idx = req->slot - FIRST_SLOT;
    Target *t = DS_PTR(Target, targets[idx]);
    Rot3 sum_rot;

    t->active = req->flag != 0;
    if (idx == 0) {
        scaledOffset(pos0, tmp, xf, &req->offset);
        vec_set(&t->position, pos0);
        ds_stack_restore(locals_mark);
        return;
    }
    {
        Vec3 *from = worldOffset(pos1, xf, &req->offset);
        vec_set(&t->position, from);
    }
    rotAdd3(&sum_rot, &req->rotation, &xf->rotation);
    angle_set(&t->rotation.x, sum_rot.x);
    angle_set(&t->rotation.y, sum_rot.y);
    angle_set(&t->rotation.z, sum_rot.z);
    ds_stack_restore(locals_mark);
}
