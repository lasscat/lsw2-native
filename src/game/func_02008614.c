/* Converted from lsw2-cpp (func_02008614) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    s32 x, y, z;
} Vec3;

typedef struct {
    s32 value;
} Fixed;

typedef struct {
    Fixed x, y, z;
} Scale;

typedef struct {
    u16 v;
} Angle;

typedef struct {
    Angle x, y, z;
} Rot;

typedef struct {
    s32 matrix[9];
    Vec3 position;
    Scale scale;
    Rot rotation;
    u16 pad42;
    u8 rotationDirty;
    u8 matrixDirty;
} Transform;

typedef struct {
    Vec3 pos;
    u8 flagC;
    u8 padD[2];
    u8 kindF;
    u8 pad10[0x1c - 0x10];
    Rot rot;
} Def;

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
    Angle yaw;
} Obj;

enum {
    FX_ONE       = 0x1000,
    FX_HALF      = 0x800,
    FX_FRAC_BITS = 12
};

static inline void vec_set(Vec3 *d, const Vec3 *s) {
    if (d != s) {
        d->x = s->x;
        d->y = s->y;
        d->z = s->z;
    }
}

static inline s32 multiplyFixed(s32 value, Fixed scale) {
    return (s32)(((s64)value * scale.value + FX_HALF) >> FX_FRAC_BITS);
}

static inline void worldOffset(ds_ptr result_va, ds_ptr xf_va, ds_ptr offset_va) {
    Transform *xf = DS_PTR(Transform, xf_va);
    Vec3 *result  = DS_PTR(Vec3, result_va);
    if (xf->rotationDirty != 0u) {
        xf->matrixDirty   = 1u;
        xf->rotationDirty = 0u;
        func_01ffa6f8(xf_va, xf_va + 0x3cu);
    }
    func_01ffa958(result_va, xf_va, offset_va);
    if (xf->scale.x.value != FX_ONE || xf->scale.y.value != FX_ONE || xf->scale.z.value != FX_ONE) {
        result->x = multiplyFixed(result->x, xf->scale.x);
        result->y = multiplyFixed(result->y, xf->scale.y);
        result->z = multiplyFixed(result->z, xf->scale.z);
    }
    result->x += xf->position.x;
    result->y += xf->position.y;
    result->z += xf->position.z;
}

ds_ptr func_02008614(ds_ptr arg0, s32 arg1, s8 arg2, ds_ptr def_va, ds_ptr xf_va, ...) {
    Def *def       = DS_PTR(Def, def_va);
    Transform *xf  = DS_PTR(Transform, xf_va);
    ds_ptr sp_mark = ds_stack_mark();
    ds_ptr p_va    = ds_stack_alloc((u32)sizeof(Vec3));
    ds_ptr v_va    = ds_stack_alloc((u32)sizeof(Vec3));
    ds_ptr obj_va  = 0u;
    Obj *obj;

    switch (arg1) {
        case 0:
            obj_va = func_020082a4((s32)arg0, arg1, (s32)def->kindF);
            obj    = DS_PTR(Obj, obj_va);
            worldOffset(p_va, xf_va, def_va);
            if (obj_va + 4u != p_va) {
                vec_set(&obj->pos, DS_PTR(Vec3, p_va));
            }
            {
                u16 az = (u16)(def->rot.z.v + xf->rotation.z.v);
                u16 ay = (u16)(def->rot.y.v + xf->rotation.y.v);
                u16 ax = (u16)(def->rot.x.v + xf->rotation.x.v);
                obj->rot.x.v = ax;
                obj->rot.y.v = ay;
                obj->rot.z.v = az;
            }
            DS_VCALL(obj_va, 0x10u, void (*)(ds_ptr, s32, ds_ptr, ds_ptr), obj_va, arg1, def_va, xf_va);
            break;
        case 5:
            obj_va = func_020082a4((s32)arg0, arg1, (s32)def->kindF);
            obj    = DS_PTR(Obj, obj_va);
            worldOffset(p_va, xf_va, def_va);
            if (obj_va + 4u != p_va) {
                vec_set(&obj->pos, DS_PTR(Vec3, p_va));
            }
            DS_VCALL(obj_va, 0x10u, void (*)(ds_ptr, s32, ds_ptr, ds_ptr), obj_va, arg1, def_va, xf_va);
            if (((xf->rotation.y.v - 0x2000u) & 0x4000u) == 0u) {
                Vec3 *v = DS_PTR(Vec3, v_va);
                v->x    = DS_FIELD_R(s32, obj_va, 0x30u);
                v->y    = DS_FIELD_R(s32, obj_va, 0x2cu);
                v->z    = DS_FIELD_R(s32, obj_va, 0x28u);
                func_0204c594(obj_va, v_va);
            }
            break;
        case 3:
            obj_va = func_020082a4((s32)arg0, arg1, (s32)def->kindF);
            obj    = DS_PTR(Obj, obj_va);
            worldOffset(p_va, xf_va, def_va);
            if (obj_va + 4u != p_va) {
                vec_set(&obj->pos, DS_PTR(Vec3, p_va));
            }
            DS_VCALL(obj_va, 0x10u, void (*)(ds_ptr, s32, ds_ptr, ds_ptr), obj_va, arg1, def_va, xf_va);
            break;
        case 11:
            obj_va = func_020082a4((s32)arg0, arg1, (s32)def->kindF);
            obj    = DS_PTR(Obj, obj_va);
            worldOffset(p_va, xf_va, def_va);
            if (obj_va + 4u != p_va) {
                vec_set(&obj->pos, DS_PTR(Vec3, p_va));
            }
            obj->yaw.v = (u16)(def->rot.x.v + xf->rotation.y.v);
            DS_VCALL(obj_va, 0x10u, void (*)(ds_ptr, s32, ds_ptr, ds_ptr), obj_va, arg1, def_va, xf_va);
            break;
        default:
            obj = NULL;
            break;
    }

    if (obj != NULL) {
        obj->b26 = (def->flagC != 0u) ? 1u : 0u;
        obj->b24 = arg2;
    }
    ds_stack_restore(sp_mark);
    return obj_va;
}
