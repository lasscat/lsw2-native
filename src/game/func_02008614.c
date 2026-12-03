/* Converted from lsw2-cpp (func_02008614) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    s32 x, y, z;} Vec3;
typedef struct {
    s32 value;} Fixed;
typedef struct {
    Fixed x, y, z;} Scale;
struct Angle {
    u16 v;
    Angle(u16 a) {
        v = a;
    }
    Angle operator+(Angle o) const {
        return Angle(v + o.v);
    }
    Angle &operator=(Angle o) {
        v = o.v;
        return *this;
    }
};
struct Rot {
    Angle x, y, z;
    Rot(const Angle &ax, const Angle &ay, const Angle &az) :
        x(ax),
        y(ay),
        z(az) {}
};
typedef struct {
    s32 matrix[9];
    Vec3 position;
    Scale scale;
    Rot rotation;
    u16 pad42;
    u8 rotationDirty;
    u8 matrixDirty;} Transform;

typedef struct {
    Vec3 pos;
    u8 flagC;
    u8 padD[2];
    u8 kindF;
    u8 pad10[0x1c - 0x10];
    Rot rot;} Def;

// Partial interface: declarations only; the vtable stays in ROM data.
typedef struct Obj {
    ds_ptr vtable;
    Vec3 pos;
    u8 pad10[0x24 - 0x10];
    s8 b24;
    u8 pad25;
    u8 b26;
    u8 pad27;
    Rot rot;
    u8 pad2e[0x34 - 0x2e];
    Angle yaw;} Obj;

typedef struct {
    s8 v;} Byte;

enum {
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

static inline s32 multiplyFixed(s32 value, Fixed scale) {
    return (s32) (((s64) value * scale.value + FX_HALF) >> FX_FRAC_BITS);
}

static inline Vec3 *worldOffset(Vec3 *result, Transform *xf, const Vec3 *offset) {
    if (xf->rotationDirty) {
        xf->matrixDirty   = 1;
        xf->rotationDirty = 0;
        func_01ffa6f8(xf->matrix, &xf->rotation);
    }
    func_01ffa958(result, xf->matrix, offset);
    if (xf->scale.x.value != FX_ONE || xf->scale.y.value != FX_ONE || xf->scale.z.value != FX_ONE) {
        result->x = multiplyFixed(result->x, xf->scale.x);
        result->y = multiplyFixed(result->y, xf->scale.y);
        result->z = multiplyFixed(result->z, xf->scale.z);
    }
    result->x += xf->position.x;
    result->y += xf->position.y;
    result->z += xf->position.z;
    return result;
}

ds_ptr func_02008614(ds_ptr arg0, s32 arg1, s8 arg2, ds_ptr def, ds_ptr xf, ...) {
    ds_ptr obj = 0;
    Vec3 v;
    Vec3 p0, p5, p3, p11;

    switch (arg1) {
        case 0:
            obj = func_020082a4(arg0, arg1, def->kindF);
            vec_set(&obj->pos, worldOffset(&p0, xf, &def->pos));
            {
            // Summed z, y, x: the operator+ argument copies take stack slots in this order.
                Angle az = def->rot.z + xf->rotation.z;
                Angle ay = def->rot.y + xf->rotation.y;
                Angle ax = def->rot.x + xf->rotation.x;
                Rot q(ax, ay, az);
                obj->rot.x = q.x;
                obj->rot.y = q.y;
                obj->rot.z = q.z;
            }
            DS_VCALL(obj, 0x10u, void (*)(ds_ptr, s32, ds_ptr, ds_ptr), obj, arg1, def, xf);
            break;
        case 5:
            obj = func_020082a4(arg0, arg1, def->kindF);
            vec_set(&obj->pos, worldOffset(&p5, xf, &def->pos));
            DS_VCALL(obj, 0x10u, void (*)(ds_ptr, s32, ds_ptr, ds_ptr), obj, arg1, def, xf);
            if (!((xf->rotation.y.v - 0x2000) & 0x4000)) {
                // FAKE: byte-offset pun: s32 word reads at +0x30/+0x2c/+0x28 overlap the declared Angle rot (+0x28..0x2d)
                // and pad fields; they only give the target's three ldr (field types here unknown, not a scheduling trick).
                v.x = DS_FIELD_R(s32, obj, 0x30);
                v.y = DS_FIELD_R(s32, obj, 0x2c);
                v.z = DS_FIELD_R(s32, obj, 0x28);
                func_0204c594(obj, &v);
            }
            break;
        case 3:
            obj = func_020082a4(arg0, arg1, def->kindF);
            vec_set(&obj->pos, worldOffset(&p3, xf, &def->pos));
            DS_VCALL(obj, 0x10u, void (*)(ds_ptr, s32, ds_ptr, ds_ptr), obj, arg1, def, xf);
            break;
        case 11:
            obj = func_020082a4(arg0, arg1, def->kindF);
            vec_set(&obj->pos, worldOffset(&p11, xf, &def->pos));
            obj->yaw = def->rot.x + xf->rotation.y;
            DS_VCALL(obj, 0x10u, void (*)(ds_ptr, s32, ds_ptr, ds_ptr), obj, arg1, def, xf);
            break;
    }
    obj->b26 = def->flagC != 0;
    obj->b24 = arg2.v;
    return obj;
}
