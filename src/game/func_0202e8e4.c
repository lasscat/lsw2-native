/* Converted from lsw2-cpp (func_0202e8e4) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Select and initialize an actor behavior. Names describe the observed layouts. */
typedef struct {
    s32 x, y, z;
} Vec3;
/* Small value wrappers are passed as aggregates by the observed callee ABI. */
typedef struct {
    s32 value;
} Fixed;
typedef struct {
    u16 value;
} Angle;
typedef struct {
    Fixed x, y, z;
} Scale;
typedef struct {
    u8 unknown00[8];
    u32 flags;
    u16 kind;
    u8 unknown0e[0x52];
    Vec3 velocity;
    u8 unknown6c[0x20];
    s32 matrix[9];
    Vec3 position;
    Scale scale;
    u16 rotation[4];
    u8 rotationDirty;
    u8 matrixDirty;
    u8 unknownd2[0x508];
    u8 direction;
    u8 unknown5db[0xd1];
    ds_ptr target;
    ds_ptr attachment;
    u8 unknown6b4[0xf];
    u8 variant;
} Actor;
typedef struct {
    u16 id;
    u16 unknown02;
    u8 mode;
    u8 direction;
    u16 unknown06;
    s32 value;
    u8 flag0c;
    u8 flag0d;
    u8 flag0e;
    u8 flag0f;
    u8 flag10;
    u8 unknown11[3];
    s32 value14;
} BehaviorParams;
typedef struct {
    u8 value;
    u8 unknown[0x23];
} ActorInfo;

static inline Vec3 *initializeVector(Vec3 *value, s32 x, s32 y, s32 z) {
    value->x = x;
    value->y = y;
    value->z = z;
    return value;
}

static inline void setVelocity(Actor *actor, s32 speed) {
    Vec3 value;
    Vec3 *from = initializeVector(&value, 0, speed, 0);
    if (&actor->velocity != from) {
        actor->velocity.x = from->x;
        actor->velocity.y = from->y;
        actor->velocity.z = from->z;
    }
}

static inline s32 multiplyFixed(s32 value, const Fixed *scale) {
    return (s32)(((s64)value * scale->value + 0x800) >> 12);
}

static inline void worldOffset(ds_ptr result_va, ds_ptr actor_va, ds_ptr offset_va) {
    Actor *actor = DS_PTR(Actor, actor_va);
    Vec3 *result = DS_PTR(Vec3, result_va);
    Fixed x, y, z;
    if (actor->rotationDirty) {
        actor->matrixDirty   = 1;
        actor->rotationDirty = 0;
        func_01ffa6f8(actor_va + 0x8cu, actor_va + 0xc8u);
    }
    func_01ffa958(result_va, actor_va + 0x8cu, offset_va);
    if (actor->scale.x.value != 0x1000 || actor->scale.y.value != 0x1000 || actor->scale.z.value != 0x1000) {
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

static inline ds_ptr initializeOffsetBehavior(ds_ptr memory, ds_ptr actor_va, const Vec3 *offset, const Fixed *radius) {
    ds_ptr mark = ds_stack_mark();
    ds_ptr pos_va = ds_stack_alloc((u32)sizeof(Vec3));
    ds_ptr off_va = ds_stack_alloc((u32)sizeof(Vec3));
    *DS_PTR(Vec3, off_va) = *offset;
    worldOffset(pos_va, actor_va, off_va);
    func_02033d68(memory, (s32)actor_va, pos_va, radius->value, 60);
    ds_stack_restore(mark);
    return memory;
}

ds_ptr func_0202e8e4(ds_ptr actor_va, u32 behavior) {
    Actor *actor = (actor_va != 0u) ? DS_PTR(Actor, actor_va) : NULL;
    const ActorInfo *info_table = DS_PTR(const ActorInfo, DS_ADDR(data_020f6bb0));
    ds_ptr result;
    if (behavior >= 0x42u) {
        result = func_0205e80c(0x10u, 1u, 4);
        if (result != 0u) {
            result = func_0202bdb4(result, (s32)actor_va, (s32)behavior);
        }
        return result;
    }
    switch (behavior) {
        case 1:
        case 2:
            return func_0202dc70((s32)actor_va, (s32)behavior, 1);
        case 3: {
            ds_ptr next = func_0202dc70((s32)actor_va, 2, 0);
            func_0202c118(actor_va + 0x5e0u, next, 0u, 0u);
            func_0202dbf4((s32)actor_va, (s32)next, func_0202cb44(actor_va + 0x5e0u));
            return 0u;
        }
        case 4:
            return func_0202dcfc(actor_va);
        case 5:
            result = func_0205e80c(0x18u, 1u, 4);
            if (result != 0u) {
                func_0203749c(result, (s32)actor_va, 0);
            }
            return result;
        case 6:
            result = func_0205e80c(0x18u, 1u, 4);
            if (result != 0u) {
                func_0203749c(result, (s32)actor_va, 1);
            }
            return result;
        case 7:
            result = func_0205e80c(0x10u, 1u, 4);
            if (result != 0u) {
                func_020382e8(result, (s32)actor_va);
            }
            return result;
        case 8:
        case 9: {
            result = func_0205e80c(0x18u, 1u, 4);
            if (result != 0u) {
                Angle angle;
                angle.value = 0xe38u;
                func_020324d4(result, (s32)actor_va, angle.value);
            }
            return result;
        }
        case 10:
            result = func_0205e80c(0x1cu, 1u, 4);
            if (result != 0u) {
                func_02045360(result, (s32)actor_va, (s8)info_table[actor->variant].value, 0u);
            }
            return result;
        case 11:
            result = func_0205e80c(0x24u, 1u, 4);
            if (result != 0u) {
                func_02046530(result, (s32)actor_va, 0, 1);
            }
            return result;
        case 12:
            result = func_0205e80c(0x24u, 1u, 4);
            if (result != 0u) {
                func_02046530(result, (s32)actor_va, 1, 1);
            }
            return result;
        case 13:
            result = func_0205e80c(0x24u, 1u, 4);
            if (result != 0u) {
                func_02046530(result, (s32)actor_va, 1, 0);
            }
            return result;
        case 14:
            result = func_0205e80c(0x10u, 1u, 4);
            if (result != 0u) {
                func_02047ba8(result, (s32)actor_va, 0);
            }
            return result;
        case 15:
            result = func_0205e80c(0x10u, 1u, 4);
            if (result != 0u) {
                func_02047ba8(result, (s32)actor_va, 1);
            }
            return result;
        case 16:
            result = func_0205e80c(0x10u, 1u, 4);
            if (result != 0u) {
                func_02047d54(result, (s32)actor_va, 0);
            }
            return result;
        case 17:
            result = func_0205e80c(0x10u, 1u, 4);
            if (result != 0u) {
                func_02047d54(result, (s32)actor_va, 1);
            }
            return result;
        case 18:
            result = func_0205e80c(0x28u, 1u, 4);
            if (result != 0u) {
                func_020481a0(result, (s32)actor_va);
            }
            return result;
        case 19:
            return func_0202e088(actor_va, 1);
        case 20:
            return func_0202e088(actor_va, 6);
        case 21:
            return func_0202e434(actor_va);
        case 22:
            return func_0202e6f8((s32)actor_va);
        case 23:
            return func_0202e794((s32)actor_va);
        case 24:
            return func_0202e838((s32)actor_va);
        case 28:
            return func_0202e644(actor_va);
        case 25:
            result = func_0205e80c(0x1cu, 1u, 4);
            if (result != 0u) {
                func_02045360(result, (s32)actor_va, (s8)info_table[actor->variant].value, 1u);
            }
            return result;
        case 26:
            result = func_0205e80c(0x1cu, 1u, 4);
            if (result != 0u) {
                func_02045360(result, (s32)actor_va, (s8)info_table[actor->variant].value, 2u);
            }
            return result;
        case 27:
            result = func_0205e80c(0x1cu, 1u, 4);
            if (result != 0u) {
                func_02045360(result, (s32)actor_va, (s8)info_table[actor->variant].value, 3u);
            }
            return result;
        case 29:
            result = func_0205e80c(0x10u, 1u, 4);
            if (result != 0u) {
                func_02036dfc(result, (s32)actor_va);
            }
            return result;
        case 30:
            result = func_0205e80c(0x14u, 1u, 4);
            if (result != 0u) {
                func_0204bf34(result, (s32)actor_va, (s32)actor->target);
            }
            return result;
        case 31:
            result = func_0205e80c(0x10u, 1u, 4);
            if (result != 0u) {
                func_02038444(result, (s32)actor_va, 0);
            }
            return result;
        case 32:
            result = func_0205e80c(0x10u, 1u, 4);
            if (result != 0u) {
                func_02038444(result, (s32)actor_va, 1);
            }
            return result;
        case 33:
            result = func_0205e80c(0xc0u, 1u, 4);
            if (result != 0u) {
                result = func_020338d4(result, actor_va);
            }
            return result;
        case 34: {
            Vec3 offset;
            Fixed radius;
            s32 distance = func_02062a7c(0, 10);
            offset.x     = 0;
            offset.y     = 0;
            offset.z     = (distance + 10) << 12;
            result       = func_0205e80c(0x34u, 1u, 4);
            if (result != 0u) {
                radius.value = 0x2000;
                result       = initializeOffsetBehavior(result, actor_va, &offset, &radius);
            }
            return result;
        }
        case 35:
            result = func_0205e80c(0x40u, 3u, 4);
            if (result != 0u) {
                Fixed limit, speed;
                ds_ptr pos_va = (actor->attachment != 0u) ? (actor->attachment + 4u) : (actor_va + 0xb0u);
                limit.value   = -0x1000;
                speed.value   = 0xa000;
                func_02032b44(result, (s32)actor_va, pos_va, speed.value, 0u, 30, 6, 0, limit.value);
            }
            return result;
        case 36:
            result = func_0205e80c(0x1cu, 1u, 4);
            if (result != 0u) {
                func_020385cc(result, actor_va, (s32)actor->target);
            }
            return result;
        case 37:
            result = func_0205e80c(0x20u, 1u, 4);
            if (result != 0u) {
                func_0203ab5c(result, (s32)actor_va, actor->target);
            }
            return result;
        case 38:
            result = func_0205e80c(0x34u, 1u, 4);
            if (result != 0u) {
                result = func_0203aff8(result, (s32)actor_va, actor->target);
            }
            return result;
        case 39:
            result = func_0205e80c(0x70u, 1u, 4);
            if (result != 0u) {
                result = func_02038af0(result, (s32)actor_va, (s32)actor->target, 0);
            }
            return result;
        case 40: {
            ds_ptr mark      = ds_stack_mark();
            ds_ptr params_va = ds_stack_alloc((u32)sizeof(BehaviorParams));
            BehaviorParams *params = DS_PTR(BehaviorParams, params_va);
            func_020370ec(params_va);
            params->id     = 0x66u;
            params->value  = 0x800;
            params->flag10 = 1u;
            if (actor->kind == 1u) {
                params->direction = actor->direction;
            }
            result = func_0205e80c(0x28u, 1u, 4);
            if (result != 0u) {
                func_02037128(result, (s32)actor_va, params_va);
            }
            ds_stack_restore(mark);
            return result;
        }
        case 41: {
            ds_ptr mark      = ds_stack_mark();
            ds_ptr params_va = ds_stack_alloc((u32)sizeof(BehaviorParams));
            ds_ptr speed_va  = ds_stack_alloc((u32)sizeof(Fixed));
            BehaviorParams *params = DS_PTR(BehaviorParams, params_va);
            actor->flags |= 0x800u;
            func_020370ec(params_va);
            params->id     = 4u;
            params->flag10 = 0u;
            func_02007f24(speed_va, -0.25);
            setVelocity(actor, DS_PTR(const Fixed, speed_va)->value);
            actor->flags &= ~0x20u;
            params->mode = 5u;
            result       = func_0205e80c(0x28u, 1u, 4);
            if (result != 0u) {
                func_02037128(result, (s32)actor_va, params_va);
            }
            ds_stack_restore(mark);
            return result;
        }
        case 42:
            result = func_0205e80c(0x50u, 1u, 4);
            if (result != 0u) {
                func_0204a8d8(result, (s32)actor_va);
            }
            return result;
        case 43:
            result = func_0205e80c(0x28u, 1u, 4);
            if (result != 0u) {
                func_02039ff8(result, actor_va, actor->target);
            }
            return result;
        case 44:
            result = func_0205e80c(0x18u, 1u, 4);
            if (result != 0u) {
                func_02042cfc(result, (s32)actor_va, (s32)actor->target);
            }
            return result;
        case 45:
            result = func_0205e80c(0x1cu, 1u, 4);
            if (result != 0u) {
                func_0203a554(result, (s32)actor_va, (s32)actor->target);
            }
            return result;
        case 46:
            result = func_0205e80c(0x28u, 1u, 4);
            if (result != 0u) {
                func_020476d4(result, (s32)actor_va, 0);
            }
            return result;
        case 47:
            result = func_0205e80c(0x18u, 1u, 4);
            if (result != 0u) {
                func_0203a780(result, (s32)actor_va, (s32)actor->target);
            }
            return result;
        case 48:
            result = func_0205e80c(0x20u, 1u, 4);
            if (result != 0u) {
                result = func_02033ad8(result, actor_va);
            }
            return result;
        case 49:
            result = func_0205e80c(0x10u, 1u, 4);
            if (result != 0u) {
                func_02036abc(result, (s32)actor_va);
            }
            return result;
        case 50: {
            ds_ptr mark      = ds_stack_mark();
            ds_ptr params_va = ds_stack_alloc((u32)sizeof(BehaviorParams));
            BehaviorParams *params = DS_PTR(BehaviorParams, params_va);
            func_020370ec(params_va);
            params->id   = 0x67u;
            params->mode = 6u;
            result       = func_0205e80c(0x28u, 1u, 4);
            if (result != 0u) {
                func_02037128(result, (s32)actor_va, params_va);
            }
            ds_stack_restore(mark);
            return result;
        }
        case 51: {
            ds_ptr mark      = ds_stack_mark();
            ds_ptr params_va = ds_stack_alloc((u32)sizeof(BehaviorParams));
            BehaviorParams *params = DS_PTR(BehaviorParams, params_va);
            func_020370ec(params_va);
            params->id   = 8u;
            params->mode = 0x34u;
            func_02007e00((s32)actor_va, 0x1f3);
            result = func_0205e80c(0x28u, 1u, 4);
            if (result != 0u) {
                func_02037128(result, (s32)actor_va, params_va);
            }
            ds_stack_restore(mark);
            return result;
        }
        case 59: {
            ds_ptr mark      = ds_stack_mark();
            ds_ptr params_va = ds_stack_alloc((u32)sizeof(BehaviorParams));
            BehaviorParams *params = DS_PTR(BehaviorParams, params_va);
            func_020370ec(params_va);
            params->id = 0x71u;
            result     = func_0205e80c(0x28u, 1u, 4);
            if (result != 0u) {
                func_02037128(result, (s32)actor_va, params_va);
            }
            ds_stack_restore(mark);
            return result;
        }
        case 60: {
            ds_ptr mark      = ds_stack_mark();
            ds_ptr params_va = ds_stack_alloc((u32)sizeof(BehaviorParams));
            BehaviorParams *params = DS_PTR(BehaviorParams, params_va);
            func_020370ec(params_va);
            params->id = 0x73u;
            result     = func_0205e80c(0x28u, 1u, 4);
            if (result != 0u) {
                func_02037128(result, (s32)actor_va, params_va);
            }
            ds_stack_restore(mark);
            return result;
        }
        case 61: {
            ds_ptr mark      = ds_stack_mark();
            ds_ptr params_va = ds_stack_alloc((u32)sizeof(BehaviorParams));
            BehaviorParams *params = DS_PTR(BehaviorParams, params_va);
            func_020370ec(params_va);
            if (func_02062b3c(0x32u)) {
                params->id = 0x70u;
            } else {
                params->id = 0xa8u;
            }
            params->flag0d = 1u;
            result         = func_0205e80c(0x28u, 1u, 4);
            if (result != 0u) {
                func_02037128(result, (s32)actor_va, params_va);
            }
            ds_stack_restore(mark);
            return result;
        }
        case 62: {
            ds_ptr mark      = ds_stack_mark();
            ds_ptr params_va = ds_stack_alloc((u32)sizeof(BehaviorParams));
            BehaviorParams *params = DS_PTR(BehaviorParams, params_va);
            func_020370ec(params_va);
            params->id = 0x59u;
            result     = func_0205e80c(0x28u, 1u, 4);
            if (result != 0u) {
                func_02037128(result, (s32)actor_va, params_va);
            }
            ds_stack_restore(mark);
            return result;
        }
        case 63: {
            ds_ptr mark      = ds_stack_mark();
            ds_ptr params_va = ds_stack_alloc((u32)sizeof(BehaviorParams));
            BehaviorParams *params = DS_PTR(BehaviorParams, params_va);
            func_020370ec(params_va);
            params->id = 0x56u;
            result     = func_0205e80c(0x28u, 1u, 4);
            if (result != 0u) {
                func_02037128(result, (s32)actor_va, params_va);
            }
            ds_stack_restore(mark);
            return result;
        }
        case 52: {
            ds_ptr mark      = ds_stack_mark();
            ds_ptr params_va = ds_stack_alloc((u32)sizeof(BehaviorParams));
            func_020370ec(params_va);
            func_02007e14(actor_va);
            ds_stack_restore(mark);
            return 0u;
        }
        case 53:
            result = func_0205e80c(0x14u, 1u, 4);
            if (result != 0u) {
                result = func_0203c014(result, actor_va);
            }
            return result;
        case 54:
            result = func_0205e80c(0x14u, 1u, 4);
            if (result != 0u) {
                result = func_020400a4(result, actor_va, 0);
            }
            return result;
        case 55:
            result = func_0205e80c(0x14u, 1u, 4);
            if (result != 0u) {
                result = func_020400a4(result, actor_va, 1);
            }
            return result;
        case 56:
            result = func_0205e80c(0x14u, 1u, 4);
            if (result != 0u) {
                result = func_02041dbc(result, actor_va);
            }
            return result;
        case 57:
            result = func_0205e80c(0x14u, 1u, 4);
            if (result != 0u) {
                result = func_020431a0(result, actor_va);
            }
            return result;
        default:
            return 0u;
    }
}
